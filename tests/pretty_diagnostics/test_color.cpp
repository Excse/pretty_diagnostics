#include <iostream>
#include <sstream>

#include "gtest/gtest.h"

#include "pretty_diagnostics/color.hpp"

using namespace pretty_diagnostics::color;

TEST(Color, StringStreamNotColorable) {
    const std::stringstream stream;
    EXPECT_FALSE(is_colorable(stream));
}

TEST(Color, StringStreamColorNotAutoTogglable) {
    std::stringstream stream;
    auto_enable_color(stream);
    EXPECT_FALSE(is_color_enabled(stream));
}

TEST(Color, DefaultNotColored) {
    std::stringstream stream;
    stream << style("Hello World!", { Code::FgRed });
    EXPECT_EQ(stream.str(), "Hello World!");
}

TEST(Color, BasicColoring) {
    std::stringstream stream;
    set_color_enabled(stream, true);
    stream << style("Hello World!", { Code::FgRed });
    EXPECT_EQ(stream.str(), "\033[31mHello World!\033[0m");
}

TEST(Color, DisabledColoring) {
    std::stringstream stream;
    set_color_enabled(stream, false);
    stream << style("Hello World!", { Code::FgRed });
    EXPECT_EQ(stream.str(), "Hello World!");
}

TEST(Color, MultipleStyles) {
    std::stringstream stream;
    set_color_enabled(stream, true);
    stream << style("Hello World!", { Code::Bold, Code::FgGreen });
    EXPECT_EQ(stream.str(), "\033[1m\033[32mHello World!\033[0m");
}

TEST(Color, BrightColors) {
    std::stringstream stream;
    set_color_enabled(stream, true);
    stream << style("Hello World!", { Code::FgBrightRed });
    EXPECT_EQ(stream.str(), "\033[91mHello World!\033[0m");
}

TEST(Color, BackgroundColors) {
    std::stringstream stream;
    set_color_enabled(stream, true);
    stream << style("Hello World!", { Code::BgBlue });
    EXPECT_EQ(stream.str(), "\033[44mHello World!\033[0m");
}

TEST(Color, ShouldUseColorOfAStringStream) {
    std::stringstream stream;
    EXPECT_FALSE(should_use_color(stream));

    set_color_enabled(stream, true);
    EXPECT_TRUE(should_use_color(stream));

    set_color_enabled(stream, false);
    EXPECT_FALSE(should_use_color(stream));
}

TEST(Color, ShouldUseColorOfATerminal) {
    if (!is_colorable(std::cerr)) {
        GTEST_SKIP() << "stderr is not a terminal, skipping color test";
    }

    auto& state = std::cerr.iword(color_enabled_index());
    const auto previous_state = state;

    state = 0;
    EXPECT_TRUE(should_use_color(std::cerr));

    set_color_enabled(std::cerr, false);
    EXPECT_FALSE(should_use_color(std::cerr));

    std::cerr.iword(color_enabled_index()) = previous_state;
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
