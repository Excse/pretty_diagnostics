#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "color.hpp"

namespace pretty_diagnostics {
/**
 * @brief Collection of glyphs used for rendering text-based UI elements
 *
 * A GlyphSet defines all characters used to draw borders, connectors,
 * labels, and indicators in the TextRenderer. Different glyph sets
 * (e.g. Unicode or ASCII) allow the renderer to adapt to terminal
 * capabilities and user preferences
 */
struct GlyphSet {
    std::string corner_top_left;
    std::string corner_bottom_right;
    std::string tee_right;
    std::string tee_left;
    std::string cross;
    std::string cap_left;
    std::string cap_right;
    std::string line_vertical;
    std::string line_horizontal;
    std::string corner_bottom_left;
    std::string tee_up;
    std::string filler;
    std::string arrow_right;
};

namespace Glyphs {
    /**
     * @brief Glyph of a cell in which nothing is drawn, which is the same for every glyph set
     */
    inline constexpr std::string EMPTY = " ";

    /**
     * @brief Returns a Unicode glyph set for rich terminal rendering
     *
     * Uses box-drawing and symbolic Unicode characters. Recommended
     * for modern terminals with full Unicode support
     */
    GlyphSet Unicode();

    /**
     * @brief Returns an ASCII-only glyph set for maximum compatibility
     *
     * Uses simple ASCII characters to ensure correct rendering on
     * limited or legacy terminals
     */
    GlyphSet Ascii();
} // namespace Glyphs

/**
 * @brief Collection of color styles used for semantic highlighting
 *
 * A ColorSet groups together styles used to visually distinguish
 * different kinds of messages (errors, warnings, notes, etc.)
 * in the TextRenderer output.
 */
struct ColorSet {
    color::Style bug;
    color::Style error;
    color::Style warning;
    color::Style info;
    color::Style unknown;
    std::vector<color::Style> labels;
};

namespace Colors {
    /**
     * @brief Returns the default ANSI color set for rendering
     *
     * Provides a sensible set of ANSI color styles suitable for
     * most terminals. Intended as the default color configuration
     * for the TextRenderer.
     */
    ColorSet Default();
} // namespace Colors

/**
 * @brief Collection of names that are printed for the severities
 *
 * Every report starts with the name of its severity, so a program can use
 * its own wording (e.g. "internal compiler error" instead of "bug")
 */
struct NameSet {
    std::string bug;
    std::string error;
    std::string warning;
    std::string info;
    std::string unknown;
};

namespace Names {
    /**
     * @brief Returns the default lowercase names of the severities
     */
    NameSet Default();
} // namespace Names

/**
 * @brief Configuration options for the TextRenderer
 *
 * Controls visual aspects of the renderer, including which glyph
 * set is used to draw borders, connectors, and labels
 */
struct Config {
    /**
     * @brief Glyph set used for rendering.
     *
     * Defaults to the Unicode glyph set.
     */
    GlyphSet glyphs = Glyphs::Unicode();

    /**
     * @brief Color set used for rendering.
     *
     * Defaults to the standard ANSI color set.
     */
    ColorSet colors = Colors::Default();

    /**
     * @brief Names used for the severities.
     *
     * Defaults to the lowercase names of the severities.
     */
    NameSet names = Names::Default();

    /**
     * @brief Maximum width of a line, after which messages, labels, notes and helps are wrapped.
     *
     * Use std::nullopt to never wrap a line, e.g. to keep a printed command copyable. Source lines are never wrapped.
     */
    std::optional<size_t> max_width = 80;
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
