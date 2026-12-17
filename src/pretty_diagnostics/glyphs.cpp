#include "pretty_diagnostics/glyphs.hpp"

using namespace pretty_diagnostics;

static const std::string& glyph_of(const uint8_t directions, const GlyphSet& glyphs) {
    static const std::string EMPTY = " ";

    switch (directions) {
        case GlyphRow::Direction::Up | GlyphRow::Direction::Down: {
            return glyphs.line_vertical;
        }
        case GlyphRow::Direction::Left | GlyphRow::Direction::Right: {
            return glyphs.line_horizontal;
        }
        case GlyphRow::Direction::Up | GlyphRow::Direction::Right: {
            return glyphs.corner_bottom_left;
        }
        case GlyphRow::Direction::Up | GlyphRow::Direction::Left | GlyphRow::Direction::Right: { 
            return glyphs.tee_up;
        }
        case GlyphRow::Direction::Down | GlyphRow::Direction::Right: {
            return glyphs.corner_top_left;
        }
        case GlyphRow::Direction::Up | GlyphRow::Direction::Left: {
            return glyphs.corner_bottom_right;
        }
        case GlyphRow::Direction::Up | GlyphRow::Direction::Down | GlyphRow::Direction::Right: {
            return glyphs.tee_right;
        }
        case GlyphRow::Direction::Up | GlyphRow::Direction::Down | GlyphRow::Direction::Left: {
            return glyphs.tee_left;
        }
        case GlyphRow::Direction::None: {
            return EMPTY;
        }        
        default: {
            return glyphs.cross;
        }
    }
}

GlyphRow::GlyphRow(const size_t width) 
    : _cells(width) {
}

void GlyphRow::add_directions(const size_t column, const uint8_t directions) {
    if (column >= _cells.size()) {
        _cells.resize(column + 1);
    }
    
    _cells[column] |= directions;
}

void GlyphRow::add_horizontal_line(const size_t first_column, const size_t last_column) {
    for (auto column = first_column; column < last_column; ++column) {
        add_directions(column, Right);
        add_directions(column + 1, Left);
    }
}

std::string GlyphRow::to_string(const GlyphSet& glyphs) const {
    std::string result;
    
    for (const auto directions : _cells) {
        result += glyph_of(directions, glyphs);
    }

    return result;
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