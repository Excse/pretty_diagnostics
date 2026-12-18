#include "pretty_diagnostics/config.hpp"

using namespace pretty_diagnostics::color;
using namespace pretty_diagnostics;

GlyphSet Glyphs::Unicode() {
    return {
        .corner_top_left = "╭",
        .corner_bottom_right = "╯",
        .tee_right = "├",
        .tee_left = "┤",
        .cross = "┼",
        .cap_left = "╴",
        .cap_right = "╶─",
        .line_vertical = "│",
        .line_horizontal = "─",
        .corner_bottom_left = "╰",
        .tee_up = "┴",
        .filler = "·",
        .arrow_right = "▶",
    };
}

GlyphSet Glyphs::Ascii() {
    return {
        .corner_top_left = "+",
        .corner_bottom_right = "+",
        .tee_right = "+",
        .tee_left = "+",
        .cross = "+",
        .cap_left = "-",
        .cap_right = "--",
        .line_vertical = "|",
        .line_horizontal = "~",
        .corner_bottom_left = "^",
        .tee_up = "^",
        .filler = ".",
        .arrow_right = ">",
    };
}

ColorSet Colors::Default() {
    return {
        .bug = { Code::FgMagenta },
        .error = { Code::FgRed },
        .warning = { Code::FgYellow },
        .info = { Code::FgBlue },
        .unknown = { Code::FgWhite },
        .labels = {
            { Code::FgGreen },
            { Code::FgMagenta },
            { Code::FgBlue },
            { Code::FgYellow },
            { Code::FgRed },
        },
    };
}

NameSet Names::Default() {
    return {
        .bug = "bug",
        .error = "error",
        .warning = "warning",
        .info = "info",
        .unknown = "unknown",
    };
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
