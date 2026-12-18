#include "gtest/gtest.h"

#include "pretty_diagnostics/glyphs.hpp"

using namespace pretty_diagnostics;

TEST(GlyphRow, EmptyCellsAreSpaces) {
    EXPECT_EQ(GlyphRow().to_string(Glyphs::Unicode()), "");
    EXPECT_EQ(GlyphRow(3).to_string(Glyphs::Unicode()), "   ");
}

TEST(GlyphRow, GrowsToTheConnectedCell) {
    GlyphRow row;
    row.add_directions(2, GlyphDirection::Up | GlyphDirection::Down);

    EXPECT_EQ(row.width(), 3);
    EXPECT_EQ(row.to_string(Glyphs::Unicode()), "  │");
}

TEST(GlyphRow, HorizontalLineIncludesBothEnds) {
    GlyphRow row;
    row.add_directions(0, GlyphDirection::Down);
    row.add_horizontal_line(0, 3);
    row.add_directions(3, GlyphDirection::Up);

    EXPECT_EQ(row.to_string(Glyphs::Unicode()), "╭──╯");
}

TEST(GlyphRow, HorizontalLineWithinACellIsEmpty) {
    GlyphRow row(1);
    row.add_horizontal_line(0, 0);

    EXPECT_EQ(row.to_string(Glyphs::Unicode()), " ");
}

TEST(GlyphRow, UsesTheColorsOfTheLastLine) {
    const color::Style red = { color::Code::FgRed }, green = { color::Code::FgGreen };

    GlyphRow row;
    row.add_directions(1, GlyphDirection::Up | GlyphDirection::Down, red);
    row.add_directions(4, GlyphDirection::Up | GlyphDirection::Down, red);
    row.add_horizontal_line(0, 2, green);

    EXPECT_EQ(row.to_string(Glyphs::Unicode()), "\033[32m┼┼┼\033[0m \033[31m│\033[0m");
}

// The glyph only depends on the directions, but not on the order in which the lines are added.
TEST(GlyphRow, CombinesLinesInAnyOrder) {
    GlyphRow first;
    first.add_horizontal_line(0, 2);
    first.add_directions(1, GlyphDirection::Up | GlyphDirection::Down);

    GlyphRow second;
    second.add_directions(1, GlyphDirection::Down);
    second.add_horizontal_line(0, 2);
    second.add_directions(1, GlyphDirection::Up);

    EXPECT_EQ(first.to_string(Glyphs::Ascii()), second.to_string(Glyphs::Ascii()));
    EXPECT_EQ(first.to_string(Glyphs::Unicode()).substr(3, 3), "┼");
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