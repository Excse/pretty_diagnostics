#pragma once

#include <cstddef>
#include <set>
#include <string>
#include <vector>

#include "color.hpp"
#include "config.hpp"
#include "report.hpp"

namespace pretty_diagnostics {

/**
 * @brief A label together with the position at which it is drawn
 *
 * Columns are counted from the left edge of the snippet, so they include the space for the lanes.
 * A lane is a column in front of the source code, in which the line of a label over several lines runs down.
 *
 * In contrast to the span of the label, this is the position on the screen and not in the source. Thus the last line
 * and column are inclusive, and a newline at the end of the span doesn't count as another line.
 */
struct PlacedLabel {
    Label label;
    size_t first_line, last_line;
    size_t first_column, last_column;
    size_t lane_column;

    /**
     * @brief Returns whether the label starts and ends on different lines
     *
     * @return True if the label needs a lane
     */
    [[nodiscard]] bool is_multi_line() const { return first_line != last_line; }

    /**
     * @brief Returns the column at which the connector begins, the horizontal line that leads to the text
     *
     * @return Column of the lane for a label over several lines, otherwise its first column
     */
    [[nodiscard]] size_t connector_column() const { return is_multi_line() ? lane_column : first_column; }
};

/**
 * @brief All placed labels of a file group and the width of the lanes in front of its source code
 */
struct LabelLayout {
    std::vector<PlacedLabel> labels;
    size_t lanes_width = 0;

    /**
     * @brief Returns all lines on which at least one label starts or ends
     *
     * @return Ordered 0-based line numbers
     */
    [[nodiscard]] std::set<size_t> labeled_lines() const;
};

/**
 * @brief A plain-text renderer for diagnostic `Report`s
 *
 * Produces a clean, human-friendly multi-line output similar to compilers
 */
class TextRenderer final : public IReporterRenderer {
public:
    /**
     * @brief Initializes the renderer with a reference layout taken from a `Report`
     *
     * @param report Report instance used to derive initial layout parameters
     * @param config Optional configuration for the renderer
     */
    explicit TextRenderer(const Report& report, Config config = {});

    /**
     * @brief Renders just the severity label to the stream
     *
     * @param severity Severity to render (e.g., error, warning)
     * @param stream Output stream to write to
     */
    void render(const Severity& severity, std::ostream& stream) override;

    /**
     * @brief Renders an entire report to the stream
     *
     * @param report Report to be rendered
     * @param stream Output stream to write to
     */
    void render(const Report& report, std::ostream& stream) override;

    /**
     * @brief Renders a single file group to the stream
     *
     * @param file_group File group to render
     * @param stream Output stream to write to
     */
    void render(const FileGroup& file_group, std::ostream& stream) override;

    /**
     * @brief Prints the wrapped text into lines no longer than `max_width` characters and adds a prefix to
     *        wrapped lines
     *
     * @param text Text to wrap
     * @param wrapped_prefix The prefix for wrapped lines
     * @param max_width Maximum line width
     * @param stream  Output stream to write to
     */
    static void render_wrapped_text(const std::string& text, const std::string& wrapped_prefix, size_t max_width, std::ostream& stream);

    /**
     * @brief Computes the width of the widest line number across groups, plus padding
     *
     * @param groups Mapped file groups used for rendering
     * @param padding Extra characters to add to the computed width
     *
     * @return Total width for the line-number column
     */
    [[nodiscard]] static size_t widest_line_number(const Report::MappedFileGroups& groups, size_t padding);

    /**
     * @brief Wraps the given text to lines no longer than `max_width` characters
     *
     * @param text Text to wrap
     * @param max_width Maximum line width
     *
     * @return Wrapped text as a vector of lines
     */
    [[nodiscard]] static std::vector<std::string> wrap_text(const std::string& text, size_t max_width);

private:
    /**
     * @brief Creates the layout, which defines at which lines and columns the labels are drawn
     *
     * @param file_group File group with the labels
     *
     * @return Layout with all labels and the width of their lanes
     */
    [[nodiscard]] static LabelLayout _create_layout(const FileGroup& file_group);

    /**
     * @brief Renders all labels that start or end on the given line
     *
     * @param layout Layout of the labels
     * @param line 0-based line number
     * @param stream Output stream to write to
     */
    void _render_labels(const LabelLayout& layout, size_t line, std::ostream& stream) const;

    /**
     * @brief Returns the name of the severity
     *
     * @param severity Severity to look up
     *
     * @return Configured name of the severity
     */
    [[nodiscard]] const std::string& _name_of(const Severity& severity) const;

    /**
     * @brief Returns the colors of the severity
     *
     * @param severity Severity to look up
     *
     * @return Configured colors of the severity
     */
    [[nodiscard]] const std::vector<color::Code>& _colors_of(const Severity& severity) const;

    /**
     * @brief Computes how much width is left for a text, which is always enough for a few characters
     *
     * @param used_width Width that is already used in front of the text
     *
     * @return Maximum width of the text
     */
    [[nodiscard]] size_t _available_width(size_t used_width) const;

private:
    size_t _line_number_width;
    std::string _whitespaces;
    Config _config;
};
} // namespace pretty_diagnostics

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
