#include "pretty_diagnostics/glyphs.hpp"

#include <ranges>
#include <sstream>

using namespace pretty_diagnostics;

static const std::string& glyph_of(const GlyphDirection directions, const GlyphSet& glyphs) {
    using enum GlyphDirection;

    switch (std::to_underlying(directions)) {
        case std::to_underlying(Up | Down): {
            return glyphs.line_vertical;
        }
        case std::to_underlying(Left | Right): {
            return glyphs.line_horizontal;
        }
        case std::to_underlying(Up | Right): {
            return glyphs.corner_bottom_left;
        }
        case std::to_underlying(Up | Left | Right): {
            return glyphs.tee_up;
        }
        case std::to_underlying(Down | Right): {
            return glyphs.corner_top_left;
        }
        case std::to_underlying(Up | Left): {
            return glyphs.corner_bottom_right;
        }
        case std::to_underlying(Up | Down | Right): {
            return glyphs.tee_right;
        }
        case std::to_underlying(Up | Down | Left): {
            return glyphs.tee_left;
        }
        case std::to_underlying(None): {
            return Glyphs::EMPTY;
        }
        default: {
            return glyphs.cross;
        }
    }
}

GlyphRow::GlyphRow(const size_t width)
    : _cells(width) {
}

void GlyphRow::add_directions(const size_t column, const GlyphDirection directions, const color::Style& style) {
    if (column >= _cells.size()) {
        _cells.resize(column + 1);
    }

    _cells[column].directions = _cells[column].directions | directions;
    _cells[column].style = style;
}

void GlyphRow::add_horizontal_line(const size_t first_column, const size_t last_column, const color::Style& style) {
    for (auto column = first_column; column < last_column; ++column) {
        add_directions(column, GlyphDirection::Right, style);
        add_directions(column + 1, GlyphDirection::Left, style);
    }
}

std::string GlyphRow::to_string(const GlyphSet& glyphs) const {
    std::ostringstream stream;
    color::set_color_enabled(stream, true);

    const auto has_same_style = [](const GlyphCell& lhs, const GlyphCell& rhs) {
        return lhs.style == rhs.style;
    };

    for (const auto cells : _cells | std::views::chunk_by(has_same_style)) {
        std::string text;

        for (const auto& cell : cells) {
            text += glyph_of(cell.directions, glyphs);
        }

        stream << color::style(text, cells.front().style);
    }

    return stream.str();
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