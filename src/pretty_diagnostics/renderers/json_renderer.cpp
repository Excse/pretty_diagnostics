#include "pretty_diagnostics/renderers/json_renderer.hpp"
#include "pretty_diagnostics/utils.hpp"

#include <algorithm>
#include <format>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

using namespace pretty_diagnostics;

static std::string to_json(const std::string& text) {
    std::string result = "\"";

    for (size_t index = 0; index < text.size();) {
        const auto current = text[index];
        const auto size = utf8_size(text, index);

        if (size == 0) {
            result += "\\ufffd";
        } else if (current == '"' || current == '\\') {
            result += '\\';
            result += current;
        } else if (current == '\n') {
            result += "\\n";
        } else if (current == '\r') {
            result += "\\r";
        } else if (current == '\t') {
            result += "\\t";
        } else if (size == 1 && current < 0x20) {
            result += std::format("\\u{:04x}", static_cast<int>(current));
        } else {
            result.append(text, index, size);
        }

        index += std::max<size_t>(size, 1);
    }

    result += '"';
    return result;
}

static std::string to_json(const std::optional<std::string>& text) {
    return text.has_value() ? to_json(*text) : "null";
}

static std::string to_json(const Severity severity) {
    switch (severity) {
        case Severity::Bug: return "\"bug\"";
        case Severity::Error: return "\"error\"";
        case Severity::Warning: return "\"warning\"";
        case Severity::Info: return "\"info\"";
        case Severity::Unknown:
        default: return "\"unknown\"";
    }
}

static std::string field(const std::string_view name, const std::string_view value, const size_t indent) {
    return std::format("\"{}\":{}{}", name, indent > 0 ? " " : "", value);
}

static std::string enclose(const char open, const std::vector<std::string>& elements, const char close, const size_t indent, const size_t depth) {
    const auto add_line = [&](std::string& result, const size_t line_depth) {
        if (indent <= 0) {
            return;
        }

        result += '\n' + std::string(indent * line_depth, ' ');
    };

    std::string result(1, open);
    for (size_t index = 0; index < elements.size(); ++index) {
        if (index > 0) {
            result += ',';
        }

        add_line(result, depth + 1);
        result += elements[index];
    }

    if (!elements.empty()) {
        add_line(result, depth);
    }

    result += close;
    return result;
}

static std::string to_json(const std::vector<std::string>& texts, const size_t indent, const size_t depth) {
    std::vector<std::string> elements;
    for (const auto& text : texts) {
        elements.push_back(to_json(text));
    }

    return enclose('[', elements, ']', indent, depth);
}

static std::string to_json(const Location& location, const size_t indent) {
    return std::format(
        R"({{{3}"line":{3}{0},{3}"column":{3}{1},{3}"index":{3}{2}{3}}})",
        location.row(),
        location.column(),
        location.index(),
        indent > 0 ? " " : ""
    );
}

static std::string to_json(const Label& label, const size_t indent, const size_t depth) {
    const auto& span = label.span();
    return enclose('{', {
                       field("text", to_json(label.text()), indent),
                       field("path", to_json(span.source()->path()), indent),
                       field("start", to_json(span.start(), indent), indent),
                       field("end", to_json(span.end(), indent), indent),
                   }, '}', indent, depth);
}

JsonRenderer::JsonRenderer(const size_t indent) : _indent(indent) {
}

void JsonRenderer::render(const Report& report, std::ostream& stream) {
    std::vector<const FileGroup*> file_groups;
    for (const auto& file_group : report.file_groups()) {
        file_groups.push_back(&file_group);
    }

    std::ranges::sort(file_groups, {}, [](const FileGroup* file_group) {
        return file_group->source()->path();
    });

    std::vector<std::string> labels;
    for (const auto* file_group : file_groups) {
        for (const auto& line_group : file_group->line_groups() | std::views::values) {
            for (const auto& label : line_group.labels()) {
                labels.push_back(to_json(label, _indent, 2));
            }
        }
    }

    const auto json = enclose('{', {
        field("severity", to_json(report.severity()), _indent),
        field("code", to_json(report.code()), _indent),
        field("message", to_json(report.message()), _indent),
        field("labels", enclose('[', labels, ']', _indent, 1), _indent),
        field("notes", to_json(report.notes(), _indent, 1), _indent),
        field("helps", to_json(report.helps(), _indent, 1), _indent),
    }, '}', _indent, 0);

    // A width that is set for the stream must not change the output.
    stream.write(json.data(), static_cast<std::streamsize>(json.size())).put('\n');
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
