#include "pretty_diagnostics/renderers/text_renderer.hpp"
#include "pretty_diagnostics/glyphs.hpp"
#include "pretty_diagnostics/sink.hpp"
#include "pretty_diagnostics/utils.hpp"

#include <algorithm>
#include <format>
#include <functional>
#include <limits>
#include <ranges>
#include <set>
#include <sstream>
#include <utility>
#include <vector>

using namespace pretty_diagnostics::color;
using namespace pretty_diagnostics;

constexpr size_t MIN_TEXT_WRAP = 10;
constexpr size_t LINE_PADDING = 1;

// Every lane is followed by a space, to separate it from the next one or the source code.
constexpr size_t LANE_WIDTH = 2;

// Width of "─▶ ", which is drawn between a label and its text. It can't be measured with `visual_width`, as that counts
// two columns for each of the glyphs.
constexpr size_t ARROW_WIDTH = 3;

// A span that ends at the start of a line only includes the newline in front of it, but nothing of the line itself.
// Thus it visibly ends on the previous line.
static Location visible_end(const Span& span) {
    const auto end = span.end();
    if (end.row() == span.start().row() || end.column() > 0) return end;

    const auto row = end.row() - 1;
    return span.source()->from_coords(row, visual_width(span.source()->line(row)));
}

// Writes a line of the source code, in which everything that is marked by a label has its style. If there are several
// labels, the shortest one is used, as the others are still visible around it.
static void render_source_line(const Source& source, const size_t line, const LabelLayout& layout,
                               std::ostream& stream) {
    const auto text = source.line(line);

    if (!is_color_enabled(stream)) {
        stream << text;
        return;
    }

    const auto line_start = source.from_coords(line, 0).index();
    const auto style_at = [&](const size_t index) -> const Style& {
        auto found_labels = layout.labels | std::views::filter([&](const PlacedLabel& placed) {
            return placed.label.span().contains(line_start + index);
        });

        const auto shortest = std::ranges::min_element(found_labels, {}, [](const PlacedLabel& placed) {
            return placed.label.span().width();
        });

        return shortest != found_labels.end() ? shortest->style : NO_STYLE;
    };

    for (size_t index = 0; index < text.size();) {
        const auto& style = style_at(index);
        const auto start = index;

        while (index < text.size() && style_at(index) == style) {
            const auto [_, byte_count] = get_visual_char(text, index);
            index += byte_count;
        }

        const auto target_text = std::string_view(text).substr(start, index - start);
        stream << color::style(target_text, style);
    }
}

std::set<size_t> LabelLayout::labeled_lines() const {
    std::set<size_t> lines;
    for (const auto& placed : labels) {
        lines.insert(placed.first_line);
        lines.insert(placed.last_line);
    }

    return lines;
}

TextRenderer::TextRenderer(Config config) : _config(std::move(config)) {
}

void TextRenderer::render(const Report& report, std::ostream& stream) {
    const auto& file_groups = report.file_groups();
    const auto max_width = report.is_wrapped() ? _config.max_width : std::nullopt;

    const auto line_number_width = widest_line_number(file_groups, LINE_PADDING) + 2;
    const auto whitespaces = std::string(line_number_width, ' ');

    stream << style(_name_of(report.severity()), _style_of(report.severity()));

    const auto code = report.code().has_value() ? "[" + report.code().value() + "]" : "";
    stream << code << ": ";

    // The width can't be taken from the position of the stream, as it also includes color codes and previous output.
    const auto message_wrapped_padding = visual_width(_name_of(report.severity()) + code + ": ");
    const auto message_wrapped_prefix = std::string(message_wrapped_padding, ' ');
    render_wrapped_text(report.message(), message_wrapped_prefix, _available_width(max_width, message_wrapped_padding), stream);

    // Without any further details there is nothing that has to be closed.
    if (file_groups.empty() && report.notes().empty() && report.helps().empty()) {
        return;
    }

    auto layouts = file_groups | std::views::transform(_create_layout) | std::ranges::to<std::vector>();

    // Without any styles, everything that is drawn for the labels doesn't contain color codes either.
    if (is_color_enabled(stream)) {
        _color_labels(layouts);
    }

    for (const auto& [index, file_group] : file_groups | std::views::enumerate) {
        if (index == 0) {
            stream << whitespaces << _config.glyphs.corner_top_left;
        } else {
            stream << whitespaces << _config.glyphs.tee_right;
        }

        stream << _config.glyphs.cap_left << file_group.source()->path() << _config.glyphs.cap_right << "\n";

        if (index == 0) {
            stream << whitespaces << _config.glyphs.filler << "\n";
        }

        _render_file_group(file_group, layouts[index], line_number_width, max_width, stream);
    }

    const auto render_section = [&](const std::string& title, const std::string& text) {
        const auto prefix = whitespaces + _config.glyphs.line_vertical + " ";
        const auto wrapped_prefix = prefix + std::string(title.size(), ' ');

        stream << prefix << title;
        render_wrapped_text(text, wrapped_prefix, _available_width(max_width, visual_width(wrapped_prefix)), stream);
    };

    for (const auto& note : report.notes()) {
        render_section("Note: ", note);
    }

    for (const auto& help : report.helps()) {
        render_section("Help: ", help);
    }

    stream << whitespaces << _config.glyphs.corner_bottom_right << "\n";
}

void TextRenderer::_render_file_group(const FileGroup& file_group, const LabelLayout& layout,
                                      const size_t line_number_width, const std::optional<size_t> max_width,
                                      std::ostream& stream) const {
    const auto whitespaces = std::string(line_number_width, ' ');
    const auto labeled_lines = layout.labeled_lines();

    // Returns the lanes of all labels that started above the line and haven't ended there yet.
    const auto lanes_at = [&](const size_t line) {
        auto row = GlyphRow(layout.lanes_width);

        for (const auto& placed : layout.labels) {
            if (placed.first_line >= line || placed.last_line < line) {
                continue;
            }

            row.add_directions(placed.lane_column, GlyphDirection::Up | GlyphDirection::Down, placed.style);
        }

        return row.to_string(_config.glyphs);
    };

    size_t previous_end_line = 0;
    for (const auto current_line : labeled_lines) {
        // If there is a gap between labeled lines there should be a gap inbetween
        const auto is_gap = current_line > (previous_end_line + LINE_PADDING);

        const auto start_line = is_gap ? current_line - LINE_PADDING : previous_end_line;
        const auto end_line = min(file_group.source()->line_count(), current_line + LINE_PADDING + 1);

        if (previous_end_line > 0 && is_gap) {
            stream << whitespaces
                   << _config.glyphs.filler
                   << " "
                   << lanes_at(start_line)
                   << "\n";
        }

        for (auto line = start_line; line < end_line; ++line) {
            stream << std::format("{:>{}} ", line + 1, line_number_width - 1)
                   << _config.glyphs.line_vertical
                   << " "
                   << lanes_at(line);
            render_source_line(*file_group.source(), line, layout, stream);
            stream << '\n';

            if (labeled_lines.contains(line)) {
                 _render_labels(layout, line, line_number_width, max_width, stream);
            }
        }

        previous_end_line = end_line;
    }

    stream << whitespaces << _config.glyphs.filler << " \n";
}

LabelLayout TextRenderer::_create_layout(const FileGroup& file_group) {
    LabelLayout layout;

    for (const auto& line_group : file_group.line_groups() | std::views::values) {
        for (const auto& label : line_group.labels()) {
            const auto& span = label.span();

            const auto start = span.start();
            const auto end = visible_end(span);

            // Even an empty label needs a single column to be visible.
            const auto min_column = (start.row() == end.row()) ? start.column() : 0;
            const auto last_column = std::max(end.column(), min_column + 1) - 1;

            layout.labels.push_back({ label, start.row(), end.row(), start.column(), last_column, 0 });
        }
    }

    std::ranges::stable_sort(layout.labels, [](const PlacedLabel& lhs, const PlacedLabel& rhs) {
        const auto lhs_start = lhs.label.span().start(), lhs_end = lhs.label.span().end();
        const auto rhs_start = rhs.label.span().start(), rhs_end = rhs.label.span().end();
        return (lhs_start != rhs_start) ? (lhs_start < rhs_start) : (lhs_end > rhs_end);
    });

    std::vector<size_t> lanes;
    for (auto& placed : layout.labels) {
        if (!placed.is_multi_line()) {
            continue;
        }

        size_t lane = 0;

        // Loop over all lanes available and check whether there is a lane that can be used as the multiline
        // label already stopped and thus the lane is not taken anymore
        while (lane < lanes.size() && lanes[lane] >= placed.first_line) {
            lane++;
        }

        // If no lane was found emplace a temporary 0
        if (lane == lanes.size()) {
            lanes.emplace_back(0);
        }

        lanes[lane] = placed.last_line;
        placed.lane_column = lane * LANE_WIDTH;
    }

    layout.lanes_width = lanes.size() * LANE_WIDTH;

    // Adjust the first columns by the lane amount calculated
    for (auto& placed : layout.labels) {
        placed.first_column += layout.lanes_width;
        placed.last_column += layout.lanes_width;
    }

    return layout;
}

void TextRenderer::_color_labels(std::vector<LabelLayout>& layouts) const {
    const auto& styles = _config.colors.labels;
    if (styles.empty()) {
        return;
    }

    size_t index = 0;
    for (auto& placed : layouts | std::views::transform(&LabelLayout::labels) | std::views::join) {
        placed.style = styles[index++ % styles.size()];
    }
}

/*
 * Every label is drawn in its own row, while the rows above contain the vertical lines that lead to it:
 *
 *      1 │   foo(bar(1),
 *        · ╭─╯   │    │
 *        · │     ╰────┴─▶ This label starts and ends on the same line
 *      2 │ │     2)
 *        · ╰──────┴─▶ This one started above, so its line comes from a lane in front of the source code
 *
 * Such a line leaves a cell upwards if it comes from the row above, and downwards if it is still needed by a label
 * below. Together with the horizontal line of the label, this results in all the corners and crossings.
 */
void TextRenderer::_render_labels(const LabelLayout& layout, const size_t line, const size_t line_number_width,
                                  const std::optional<size_t> max_width, std::ostream& stream) const {
    std::vector<PlacedLabel> labels;

    GlyphRow passing_lanes;
    for (const auto& placed : layout.labels) {
        if (placed.first_line == line || placed.last_line == line) {
            labels.push_back(placed);
        } else if (placed.first_line < line && placed.last_line > line) {
            passing_lanes.add_directions(placed.lane_column, GlyphDirection::Up | GlyphDirection::Down, placed.style);
        }
    }

    const auto starts_here = [&](const PlacedLabel& placed) { return placed.first_line == line; };
    const auto ends_here = [&](const PlacedLabel& placed) { return placed.last_line == line; };

    const auto ending_labels = std::ranges::stable_partition(labels, std::not_fn(ends_here));
    std::ranges::stable_sort(ending_labels, [](const PlacedLabel& lhs, const PlacedLabel& rhs) {
        if (lhs.last_column != rhs.last_column) return lhs.last_column > rhs.last_column;
        return lhs.connector_column() > rhs.connector_column();
    });

    // Adds the vertical lines that exist after the given number of labels is drawn.
    const auto add_vertical_lines = [&](GlyphRow& row, const size_t drawn_labels, const GlyphDirection directions) {
        for (size_t index = 0; index < labels.size(); ++index) {
            const auto& placed = labels[index];
            const auto is_drawn = index < drawn_labels;

            if (!ends_here(placed)) {
                row.add_directions(is_drawn ? placed.lane_column : placed.first_column, directions, placed.style);
            } else if (!is_drawn) {
                row.add_directions(placed.connector_column(), directions, placed.style);
                row.add_directions(placed.last_column, directions, placed.style);
            }
        }
    };

    const auto row_prefix = std::string(line_number_width, ' ') + _config.glyphs.filler + " ";
    const auto arrow = _config.glyphs.line_horizontal + _config.glyphs.arrow_right;

    for (size_t index = 0; index < labels.size(); ++index) {
        const auto& placed = labels[index];

        auto row = passing_lanes;
        add_vertical_lines(row, index, GlyphDirection::Up);
        add_vertical_lines(row, index + 1, GlyphDirection::Down);

        if (ends_here(placed)) {
            row.add_horizontal_line(placed.connector_column(), placed.last_column, placed.style);
            row.add_directions(placed.last_column, GlyphDirection::Right, placed.style);

            // Below the first row, only the lines that lead to the remaining labels are left. None of them is further right
            // than the current label, so the row is never wider and only has to be padded up to the text.
            auto wrapped_row = passing_lanes;
            add_vertical_lines(wrapped_row, index + 1, GlyphDirection::Up | GlyphDirection::Down);

            const auto wrapped_padding = row.width() - wrapped_row.width() + ARROW_WIDTH;
            const auto wrapped_prefix = row_prefix + wrapped_row.to_string(_config.glyphs) + std::string(wrapped_padding, ' ');
            const auto used_width = (line_number_width + 2) + row.width() + ARROW_WIDTH;

            stream << row_prefix << row.to_string(_config.glyphs) << style(arrow, placed.style) << " ";
            render_wrapped_text(placed.label.text(), wrapped_prefix, _available_width(max_width, used_width), stream, placed.style);
        } else if (starts_here(placed)) {
            row.add_horizontal_line(placed.lane_column, placed.first_column, placed.style);

            stream << row_prefix << row.to_string(_config.glyphs) << "\n";
        }
    }
}

const std::string& TextRenderer::_name_of(const Severity& severity) const {
    switch (severity) {
        case Severity::Bug: return _config.names.bug;
        case Severity::Error: return _config.names.error;
        case Severity::Warning: return _config.names.warning;
        case Severity::Info: return _config.names.info;
        case Severity::Unknown:
        default: return _config.names.unknown;
    }
}

const Style& TextRenderer::_style_of(const Severity& severity) const {
    switch (severity) {
        case Severity::Bug: return _config.colors.bug;
        case Severity::Error: return _config.colors.error;
        case Severity::Warning: return _config.colors.warning;
        case Severity::Info: return _config.colors.info;
        case Severity::Unknown:
        default: return _config.colors.unknown;
    }
}

size_t TextRenderer::_available_width(const std::optional<size_t> max_width, const size_t used_width) {
    if (!max_width.has_value()) return std::numeric_limits<size_t>::max();

    return (*max_width > used_width + MIN_TEXT_WRAP) ? *max_width - used_width : MIN_TEXT_WRAP;
}

size_t TextRenderer::widest_line_number(const Report::FileGroups& groups, const size_t padding) {
    size_t max_line = 0;

    for (const auto& group : groups) {
        for (const auto& line_group : group.line_groups() | std::views::values) {
            for (const auto& label : line_group.labels()) {
                max_line = std::max(max_line, visible_end(label.span()).row());
            }
        }
    }

    // Convert to the 1-based display line number and apply padding
    const size_t display_line = max_line + 1 + padding;

    return visual_width(std::to_string(display_line));
}

std::vector<std::string> TextRenderer::wrap_text(const std::string& text, const size_t max_width) {
    std::vector<std::string> lines;
    if (text.empty()) return lines;

    std::istringstream line_stream(text);
    std::string current_paragraph;

    // Always read an entire paragraph at once to ensure \n still works.
    while (std::getline(line_stream, current_paragraph, '\n')) {
        // If the pattern \n\n occured, just add an empty line.
        if (current_paragraph.empty()) {
            lines.emplace_back("");
            continue;
        }

        size_t visual_position = 0;
        size_t byte_position = 0;
        std::string current_line;

        const auto add_chunk = [&](std::string chunk) {
            if (chunk.empty()) return;

            const size_t chunk_width = visual_width(chunk);

            // If the word itself doesn't fit into the max width, hard-break it.
            if (chunk_width > (max_width - visual_position)) {
                // If the current line is non-empty add it to the lines.
                if (!current_line.empty()) {
                    lines.push_back(current_line);
                    current_line.clear();
                    visual_position = 0;
                }

                // If the one single word is larger than the entire max width, hard-split it until it fits.
                while (true) {
                    const auto visua = visual_width(chunk);
                    if (visua <= max_width) break;

                    // Extract exactly one line worth out of the current word.
                    const auto byte_index = from_visual_column(chunk, max_width);
                    if (byte_index == 0) break;

                    const auto& substring = chunk.substr(0, byte_index);
                    lines.push_back(substring);

                    // Remove the added substring part from the current word.
                    chunk = chunk.substr(byte_index);
                }

                current_line = chunk;
                visual_position = visual_width(chunk);
            } else {
                current_line += chunk;
                visual_position += chunk_width;
            }
        };

        while (byte_position < current_paragraph.size()) {
            const auto word_start = byte_position;
            while (byte_position < current_paragraph.size()) {
                const auto current_char = current_paragraph[byte_position];
                if (std::isspace(current_char)) break;

                const auto [_, byte_count] = get_visual_char(current_paragraph, byte_position);
                byte_position += byte_count;
            }

            const auto word = current_paragraph.substr(word_start, byte_position - word_start);
            add_chunk(word);

            const auto space_start = byte_position;
            while (byte_position < current_paragraph.size()) {
                const auto current_char = current_paragraph[byte_position];
                if (!std::isspace(current_char)) break;

                const auto [_, byte_count] = get_visual_char(current_paragraph, byte_position);
                byte_position += byte_count;
            }

            const auto space = current_paragraph.substr(space_start, byte_position - space_start);
            if (visual_position + visual_width(space) <= max_width) {
                current_line += space;
                visual_position += visual_width(space);
            } else if (!current_line.empty()) {
                // The line break replaces the space, otherwise the next line would start with it.
                lines.push_back(current_line);
                current_line.clear();
                visual_position = 0;
            }
        }

        // Add the remaining line to the vector.
        if (!current_line.empty()) lines.push_back(current_line);
    }

    return lines;
}

void TextRenderer::render_wrapped_text(const std::string& text, const std::string& wrapped_prefix, const size_t max_width, std::ostream& stream,
                                       const Style& style) {
    const auto lines = wrap_text(text, max_width);
    if (lines.empty()) {
        stream << "\n";
        return;
    }

    stream << color::style(lines.front(), style) << "\n";

    for (const auto& line : lines | std::views::drop(1)) {
        stream << wrapped_prefix << color::style(line, style) << "\n";
    }
}

void pretty_diagnostics::print(const Report& report, Config config, std::ostream& stream) {
    auto renderer = TextRenderer(std::move(config));
    DiagnosticSink(renderer, stream).report(report);
}

// BSD 3-Clause License
//
// Copyright (c) 2025, Timo Behrend
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
//
// 1. Redistributions of source code must retain the above copyright notice, this
//    list of conditions and the following disclaimer.
//
// 2. Redistributions in binary form must reproduce the above copyright notice,
//    this list of conditions and the following disclaimer in the documentation
//    and/or other materials provided with the distribution.
//
// 3. Neither the name of the copyright holder nor the names of its
//    contributors may be used to endorse or promote products derived from
//    this software without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
// AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
// IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
// DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
// FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
// DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
// SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
// CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
// OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
