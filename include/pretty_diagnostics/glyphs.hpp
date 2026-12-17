#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "config.hpp"

namespace pretty_diagnostics {
/**
 * @brief A single row of cells, in which lines are connected to each other
 *
 * Every cell only knows the directions in which lines leave it. Thus lines can be added independently of each other,
 * and the ones that share a cell are combined into a single glyph (e.g. a corner or a crossing) once the row is drawn
 */
class GlyphRow {
public:
    /**
     * @brief Direction in which a line leaves a cell, where several ones can be combined with `|`
     */
    enum Direction : uint8_t {
        None  = 0 << 0,
        Up    = 1 << 0,
        Down  = 1 << 1,
        Left  = 1 << 2,
        Right = 1 << 3,
    };

public:
    /**
     * @brief Constructs a row of empty cells
     *
     * @param width Initial number of cells
     */
    explicit GlyphRow(size_t width = 0);

    /**
     * @brief Adds directions to a cell, where the row grows if it doesn't contain the cell yet
     *
     * @param column 0-based column of the cell
     * @param directions Combination of `Direction`s that are added to the existing ones
     */
    void add_directions(size_t column, uint8_t directions);

    /**
     * @brief Adds a horizontal line between two cells, where nothing is added if both are the same
     *
     * @param first_column 0-based column at which the line starts
     * @param last_column 0-based column at which the line ends (inclusive)
     */
    void add_horizontal_line(size_t first_column, size_t last_column);

    /**
     * @brief Returns the number of cells
     *
     * @return Width of the row in columns
     */
    [[nodiscard]] size_t width() const { return _cells.size(); }

    /**
     * @brief Converts all cells of the row into text
     *
     * @param glyphs Glyph set to take the glyphs from
     *
     * @return Glyphs of all cells, with a space for every empty one
     */
    [[nodiscard]] std::string to_string(const GlyphSet& glyphs) const;

private:
    std::vector<uint8_t> _cells;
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