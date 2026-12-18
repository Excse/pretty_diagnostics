#include "gtest/gtest.h"

#include <filesystem>
#include <memory>
#include <string>

#include "../../helpers.hpp"
#include "../../snapshot/snapshot.hpp"

using namespace pretty_diagnostics;

static const auto SNAPSHOTS_DIRECTORY = std::filesystem::path(TEST_PATH) / "pretty_diagnostics" / "renderers" / "snapshots";

static std::shared_ptr<Source> load_snapshot_source(const std::string& file_name) {
    return load_source(SNAPSHOTS_DIRECTORY / file_name, TEST_PATH);
}

// Compares the output of every renderer with its own snapshot.
static void expect_snapshots(const std::string& name, const Report& report) {
    EXPECT_SNAPSHOT_EQ(name + " (text)", SNAPSHOTS_DIRECTORY / (name + ".text.snapshot"), render(report));
    EXPECT_SNAPSHOT_EQ(name + " (color)", SNAPSHOTS_DIRECTORY / (name + ".color.snapshot"), render(report, {}, true));
    EXPECT_SNAPSHOT_EQ(name + " (JSON)", SNAPSHOTS_DIRECTORY / (name + ".json.snapshot"), render_json(report, 2));
}

TEST(Snapshots, Simple) {
    const auto file_source = load_snapshot_source("01-renderer.c");

    const auto report = Report::Builder()
                        .severity(Severity::Error)
                        .message("Displaying a brief summary of what happened")
                        .code("E1337")
                        .label("And this is the function that actually makes the magic happen", { file_source, 37, 43 })
                        .label("This is the string that is getting printed to the console", { file_source, 44, 60 })
                        .label("Relevant include to enable the usage of printf", { file_source, 10, 17 })
                        .label("This is a new line", { file_source, 1, 0, 1, 1 })
                        .note("This example showcases every little detail of the library, also with the capability of line wrapping.")
                        .help("Visit https://github.com/Excse/pretty_diagnostics for more help.")
                        .build();

    expect_snapshots("01-renderer", report);
}

TEST(Snapshots, ManyLabels) {
    const auto file_source = load_snapshot_source("02-renderer.c");

    static constexpr auto LOREM = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Suspendisse semper hendrerit iaculis. Integer suscipit "
            "facilisis libero sed consectetur. Fusce turpis risus, elementum nec fermentum quis, ultricies a libero. Aliquam "
            "et nisi quis elit pulvinar vestibulum sit amet id est. Integer.";

    const auto report = Report::Builder()
                        .severity(Severity::Error)
                        .message("Displaying a brief summary of what happened")
                        .code("E1337")
                        .label(LOREM, { file_source, 37, 40 })
                        .label(LOREM, { file_source, 40, 41 })
                        .label(LOREM, { file_source, 41, 43 })
                        .label(LOREM, { file_source, 44, 51 })
                        .label(LOREM, { file_source, 51, 52 })
                        .label(LOREM, { file_source, 52, 60 })
                        .label(LOREM, { file_source, 10, 13 })
                        .label(LOREM, { file_source, 13, 14 })
                        .label(LOREM, { file_source, 14, 17 })
                        .note(LOREM)
                        .help(LOREM)
                        .build();

    expect_snapshots("02-renderer", report);
}

TEST(Snapshots, Unicode) {
    const auto file_source = load_snapshot_source("03-unicode.c");

    const auto report = Report::Builder()
                        .severity(Severity::Error)
                        .message("Even unicode characters are allowed 👍!")
                        .code("E1337")
                        .label("Look at this awesome unicode rocket!", { file_source, 94, 98 })
                        .note("Takes some notes here 📝")
                        .help("Or feel free to provide any help to open questions 🤔")
                        .build();

    expect_snapshots("03-unicode", report);
}

TEST(Snapshots, UnicodeWrap) {
    const auto file_source = load_snapshot_source("04-unicode-wrap.txt");

    const auto report = Report::Builder()
                        .severity(Severity::Error)
                        .message("A curious girl leaves home, survives a dangerous adventure, defeats a dragon, finds a treasure, and returns wiser and happy. 🐉✨")
                        .code("E1337")
                        .label("This is the hole she fell through!", { file_source, 0, 60, 0, 62 })
                        .build();

    expect_snapshots("04-unicode-wrap", report);
}

TEST(Snapshots, MultiLine) {
    const auto file_source = load_snapshot_source("05-multi-line.c");

    const auto report = Report::Builder()
                        .severity(Severity::Warning)
                        .message("This function can be simplified")
                        .label("The entire function only returns a constant", { file_source, 0, 0, 6, 1 })
                        .label("Both branches are the same", { file_source, 1, 4, 5, 5 })
                        .label("This condition has no effect", { file_source, 1, 8, 1, 13 })
                        .help("Replace the body with \"return 1;\"")
                        .build();

    expect_snapshots("05-multi-line", report);
}

// The text keeps the order in which the files were added, while the JSON is ordered by path.
TEST(Snapshots, SeveralFiles) {
    const auto function_source = load_snapshot_source("05-multi-line.c");
    const auto main_source = load_snapshot_source("01-renderer.c");

    const auto report = Report::Builder()
                        .severity(Severity::Error)
                        .message("The function is never called")
                        .label("This function isn't used", { function_source, 4, 13 })
                        .label("It could be called here", { main_source, 37, 43 })
                        .build();

    expect_snapshots("06-several-files", report);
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
