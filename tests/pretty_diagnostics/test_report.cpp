#include "gtest/gtest.h"

#include <filesystem>
#include <fstream>

#include "pretty_diagnostics/report.hpp"
#include "pretty_diagnostics/source.hpp"

using namespace pretty_diagnostics;

static const auto RESOURCES_DIRECTORY = std::filesystem::path(TEST_PATH) / "pretty_diagnostics" / "resources";

TEST(Report, BuilderCorrect) {
    const auto file_path = RESOURCES_DIRECTORY / "01-main.c";

    const auto file_source = std::make_shared<FileSource>(file_path, TEST_PATH);

    constexpr auto severity = Severity::Error;
    constexpr auto message = "Displaying a brief summary of what happened";
    constexpr auto code = "E1337";

    const auto report = Report::Builder()
                        .severity(severity)
                        .message(message)
                        .code(code)
                        .label("And this is the function that actually makes the magic happen", { file_source, 37, 43 })
                        .label("This is the string that is getting printed to the console", { file_source, 44, 60 })
                        .label("Relevant include to enable the usage of printf", { file_source, 10, 17 })
                        .label("This is a new line", { file_source, 1, 0, 1, 1 })
                        .note("This example showcases every little detail of the library, also with the capability of line wrapping.")
                        .note("Visit https://github.com/Excse/pretty_diagnostics for more help.")
                        .build();

    ASSERT_EQ(report.severity(), severity);
    ASSERT_EQ(report.message(), message);
    ASSERT_EQ(report.code(), code);
    ASSERT_EQ(report.notes().size(), 2);
    ASSERT_TRUE(report.helps().empty());

    ASSERT_EQ(report.file_groups().size(), 1);
    const auto& file_group = report.file_groups().front();
    ASSERT_EQ(file_group.source(), file_source);

    ASSERT_EQ(file_group.line_groups().size(), 3);
    const auto& line_1_group = file_group.line_groups().at(0);
    ASSERT_EQ(line_1_group.labels().size(), 1);
    const auto& line_2_group = file_group.line_groups().at(1);
    ASSERT_EQ(line_2_group.labels().size(), 1);
    const auto& line_4_group = file_group.line_groups().at(3);
    ASSERT_EQ(line_4_group.labels().size(), 2);
}

TEST(Report, KeepsTheOrderOfTheFiles) {
    std::vector<std::shared_ptr<Source>> sources;
    auto builder = Report::Builder();
    builder.message("Message");

    for (const auto* name : { "d", "a", "c", "b", "e" }) {
        sources.push_back(make_source("abc", name));
        builder.label("Label", { sources.back(), 0, 1 });
    }

    // Another label for a known file doesn't change the order.
    builder.label("Label", { sources.front(), 1, 2 });

    const auto report = builder.build();
    ASSERT_EQ(report.file_groups().size(), sources.size());
    for (size_t index = 0; index < sources.size(); ++index) {
        EXPECT_EQ(report.file_groups()[index].source(), sources[index]);
    }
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
