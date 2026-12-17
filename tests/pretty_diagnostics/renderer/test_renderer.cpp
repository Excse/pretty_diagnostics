#include "gtest/gtest.h"

#include <algorithm>
#include <filesystem>
#include <fstream>

#include "pretty_diagnostics/renderer.hpp"

#include "../../snapshot/snapshot.hpp"

using namespace pretty_diagnostics;

static const auto SNAPSHOTS_DIRECTORY = std::filesystem::path(TEST_PATH) / "pretty_diagnostics" / "renderer" / "snapshots";

static std::string render(const Report& report, const Config& config = {}, const bool colored = false) {
    auto stream = std::ostringstream();
    color::set_color_enabled(stream, colored);

    auto renderer = TextRenderer(report, config);
    report.render(renderer, stream);

    return stream.str();
}

TEST(Renderer, CorrectTextWrap) {
    const auto result = TextRenderer::wrap_text("Hello World!\nHow are you, today?", 10);
    ASSERT_EQ(result, std::vector<std::string>({ "Hello ", "World!", "How are ", "you, ", "today?" }));
}

TEST(Renderer, SingleCharWrap) {
    const auto result = TextRenderer::wrap_text("Hello!", 1);
    ASSERT_EQ(result, std::vector<std::string>({ "H", "e", "l", "l", "o", "!" }));
}

TEST(Renderer, LongHardSplit) {
    const auto result = TextRenderer::wrap_text("AAAAAAAAAA BBBBBBBBBB", 5);
    ASSERT_EQ(result, std::vector<std::string>({ "AAAAA", "AAAAA", " ", "BBBBB", "BBBBB" }));
}

TEST(Renderer, RealExample) {
    const auto result = TextRenderer::wrap_text(
            "This example showcases every little detail of the library, also with the capability of line wrapping.",
            69);
    ASSERT_EQ(result, std::vector<std::string>({
                  "This example showcases every little detail of the library, also with ",
                  "the capability of line wrapping."
                  }));
}

TEST(Renderer, SimpleTextRender) {
    const auto snapshot_path = SNAPSHOTS_DIRECTORY / "01-renderer.snapshot";
    const auto file_path = SNAPSHOTS_DIRECTORY / "01-renderer.c";

    const auto file_name = file_path.filename().stem().string();
    const auto file_source = std::make_shared<FileSource>(file_path, TEST_PATH);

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

    EXPECT_SNAPSHOT_EQ(file_name, snapshot_path, render(report));
}

TEST(Renderer, HardTextRender) {
    const auto snapshot_path = SNAPSHOTS_DIRECTORY / "02-renderer.snapshot";
    const auto file_path = SNAPSHOTS_DIRECTORY / "02-renderer.c";

    const auto file_name = file_path.filename().stem().string();
    const auto file_source = std::make_shared<FileSource>(file_path, TEST_PATH);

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

    EXPECT_SNAPSHOT_EQ(file_name, snapshot_path, render(report));
}

TEST(Renderer, UnicodeRender) {
    const auto snapshot_path = SNAPSHOTS_DIRECTORY / "03-unicode.snapshot";
    const auto file_path = SNAPSHOTS_DIRECTORY / "03-unicode.c";

    const auto file_name = file_path.filename().stem().string();
    const auto file_source = std::make_shared<FileSource>(file_path, TEST_PATH);

    const auto report = Report::Builder()
                        .severity(Severity::Error)
                        .message("Even unicode characters are allowed 👍!")
                        .code("E1337")
                        .label("Look at this awesome unicode rocket!", { file_source, 94, 95 })
                        .note("Takes some notes here 📝")
                        .help("Or feel free to provide any help to open questions 🤔")
                        .build();

    EXPECT_SNAPSHOT_EQ(file_name, snapshot_path, render(report));
}

TEST(Renderer, UnicodeWrapRender) {
    const auto snapshot_path = SNAPSHOTS_DIRECTORY / "04-unicode-wrap.snapshot";
    const auto file_path = SNAPSHOTS_DIRECTORY / "04-unicode-wrap.txt";

    const auto file_name = file_path.filename().stem().string();
    const auto file_source = std::make_shared<FileSource>(file_path, TEST_PATH);

    const auto report = Report::Builder()
                        .severity(Severity::Error)
                        .message("A curious girl leaves home, survives a dangerous adventure, defeats a dragon, finds a treasure, and returns wiser and happy. 🐉✨")
                        .code("E1337")
                        .label("This is the hole she fell through!", { file_source, 0, 60, 0, 64 })
                        .build();

    EXPECT_SNAPSHOT_EQ(file_name, snapshot_path, render(report));
}

TEST(Renderer, OnlyMessageIsASingleLine) {
    const auto report = Report::Builder().severity(Severity::Info).message("Nothing else to tell").build();

    EXPECT_EQ(render(report), "info: Nothing else to tell\n");
}

TEST(Renderer, NoteWithoutLabelsIsClosed) {
    const auto report = Report::Builder().severity(Severity::Error).message("The file is missing").note("It was never there").build();

    EXPECT_EQ(render(report), "error: The file is missing\n   │ Note: It was never there\n   ╯\n");
}

// The wrapped lines start below the message, no matter what was written to the stream before.
TEST(Renderer, WrappedMessageIgnoresPreviousOutput) {
    const auto report = Report::Builder().severity(Severity::Info).message(std::string(74, 'A') + " B").build();
    const auto expected = "info: " + std::string(74, 'A') + "\n       B\n";

    auto stream = std::ostringstream();
    auto renderer = TextRenderer(report);
    report.render(renderer, stream);
    report.render(renderer, stream);

    EXPECT_EQ(stream.str(), expected + expected);
}

TEST(Renderer, WrappedMessageIgnoresColors) {
    const auto report = Report::Builder().severity(Severity::Info).message(std::string(74, 'A') + " B").build();

    EXPECT_EQ(render(report, {}, true), "\033[34minfo\033[0m: " + std::string(74, 'A') + "\n       B\n");
}

TEST(Renderer, BugSeverity) {
    const auto report = Report::Builder().severity(Severity::Bug).message("This should never happen").build();

    EXPECT_EQ(render(report), "bug: This should never happen\n");
    EXPECT_EQ(render(report, {}, true), "\033[35mbug\033[0m: This should never happen\n");
}

TEST(Renderer, CustomSeverityName) {
    Config config;
    config.names.bug = "internal compiler error";

    const auto report = Report::Builder().severity(Severity::Bug).code("E9000").message("This should never happen").build();

    EXPECT_EQ(render(report, config), "internal compiler error[E9000]: This should never happen\n");
}

TEST(Renderer, DisabledWrapping) {
    const auto command = "ld " + std::string(100, 'A') + " " + std::string(100, 'B');
    const auto report = Report::Builder().severity(Severity::Info).message(command).note(command).build();

    EXPECT_EQ(render(report, { .max_width = std::nullopt }), "info: " + command + "\n   │ Note: " + command + "\n   ╯\n");
}

TEST(Renderer, CustomMaxWidth) {
    const auto report = Report::Builder().severity(Severity::Info).message("The quick brown fox jumps").build();

    EXPECT_EQ(render(report, { .max_width = 20 }), "info: The quick \n      brown fox \n      jumps\n");
}

// Even if there is no space left, a few characters are printed per line.
TEST(Renderer, TooSmallMaxWidth) {
    const auto report = Report::Builder().severity(Severity::Info).message("The quick brown fox jumps").build();

    EXPECT_EQ(render(report, { .max_width = 1 }), "info: The quick \n      brown fox \n      jumps\n");
}

static std::shared_ptr<Source> source_of(const std::string& contents) {
    return std::make_shared<StringSource>(contents, "test");
}

// Renders only the source lines with their labels, so without the header and the closing lines.
static std::string render_labels(const std::vector<Label>& labels, const Config& config = {}) {
    auto builder = Report::Builder();
    builder.message("Message");
    for (const auto& label : labels) builder.label(label.text(), label.span());

    const auto output = render(builder.build(), config);

    const auto header = "error: Message\n   " + config.glyphs.corner_top_left + config.glyphs.cap_left + "test" + config.glyphs.cap_right
                        + "\n   " + config.glyphs.filler + "\n";
    const auto footer = "   " + config.glyphs.filler + " \n   " + config.glyphs.corner_bottom_right + "\n";
    EXPECT_TRUE(output.starts_with(header)) << output;
    EXPECT_TRUE(output.ends_with(footer)) << output;

    return "\n" + output.substr(header.size(), output.size() - header.size() - footer.size());
}

TEST(Renderer, EmptyLabelInEmptySource) {
    const auto source = source_of("");

    EXPECT_EQ(render_labels({ { "Here", { source, 0, 0 } } }), R"(
 1 │ 
   · ╰─▶ Here
)");
}

// An empty label is drawn like one for the character at its position.
TEST(Renderer, EmptyLabel) {
    const auto source = source_of("foo");

    EXPECT_EQ(render_labels({ { "Here", { source, 0, 0 } } }), R"(
 1 │ foo
   · ╰─▶ Here
)");
    EXPECT_EQ(render_labels({ { "Here", { source, 2, 2 } } }), R"(
 1 │ foo
   ·   ╰─▶ Here
)");
    EXPECT_EQ(render_labels({ { "Here", { source, 3, 3 } } }), R"(
 1 │ foo
   ·    ╰─▶ Here
)");
}

TEST(Renderer, NestedLabels) {
    const auto source = source_of("return foo(1.5)");

    EXPECT_EQ(render_labels({ { "Call", { source, 7, 15 } }, { "Argument", { source, 11, 14 } } }), R"(
 1 │ return foo(1.5)
   ·        ╰───┼─┼┴─▶ Call
   ·            ╰─┴─▶ Argument
)");
}

TEST(Renderer, NestedLabelsWithSameStart) {
    const auto source = source_of("return foo(1.5)");

    EXPECT_EQ(render_labels({ { "Call", { source, 7, 15 } }, { "Name", { source, 7, 10 } } }), R"(
 1 │ return foo(1.5)
   ·        ├─┼────┴─▶ Call
   ·        ╰─┴─▶ Name
)");
}

TEST(Renderer, NestedLabelsWithSameEnd) {
    const auto source = source_of("return foo(1.5)");

    EXPECT_EQ(render_labels({ { "Statement", { source, 0, 15 } }, { "Call", { source, 7, 15 } } }), R"(
 1 │ return foo(1.5)
   · │      ╰──────┼─▶ Call
   · ╰─────────────┴─▶ Statement
)");
}

TEST(Renderer, PartlyOverlappingLabels) {
    const auto source = source_of("abcdefgh");

    EXPECT_EQ(render_labels({ { "First", { source, 0, 5 } }, { "Second", { source, 3, 8 } } }), R"(
 1 │ abcdefgh
   · │  ╰┼──┴─▶ Second
   · ╰───┴─▶ First
)");
}

TEST(Renderer, LabelsWithSameSpan) {
    const auto source = source_of("foo");

    EXPECT_EQ(render_labels({ { "First", { source, 0, 3 } }, { "Second", { source, 0, 3 } } }), R"(
 1 │ foo
   · ├─┼─▶ First
   · ╰─┴─▶ Second
)");
}

// The order in which labels are added must not matter, also if one starts where the other one ends.
TEST(Renderer, AdjacentLabelsInAnyOrder) {
    const auto source = source_of("foobar");
    const auto first = Label("First", { source, 0, 3 });
    const auto second = Label("Second", { source, 3, 6 });

    EXPECT_EQ(render_labels({ first, second }), render_labels({ second, first }));
}

TEST(Renderer, NestedLabelsWrapTheirText) {
    const auto source = source_of("foo(1)");

    EXPECT_EQ(render_labels({ { "The outer label", { source, 0, 6 } }, { "Inner", { source, 4, 5 } } }, { .max_width = 24 }), R"(
 1 │ foo(1)
   · ╰───┼┴─▶ The outer 
   ·     │    label
   ·     ╰─▶ Inner
)");
}

TEST(Renderer, MultiLineLabel) {
    const auto source = source_of("a = foo(1,\n    2,\n    3)\nreturn a");

    EXPECT_EQ(render_labels({ { "The whole call", { source, 0, 4, 2, 6 } } }), R"(
 1 │   a = foo(1,
   · ╭─────╯
 2 │ │     2,
 3 │ │     3)
   · ╰──────┴─▶ The whole call
 4 │   return a
)");
}

TEST(Renderer, MultiLineLabelHidesLinesBetween) {
    const auto source = source_of("foo(\n1,\n2,\n3,\n4,\n5\n)");

    EXPECT_EQ(render_labels({ { "The whole call", { source, 0, 0, 6, 1 } } }), R"(
 1 │   foo(
   · ╭─╯
 2 │ │ 1,
   · │ 
 6 │ │ 5
 7 │ │ )
   · ╰─┴─▶ The whole call
)");
}

TEST(Renderer, MultiLineLabelWithOtherLabels) {
    const auto source = source_of("foo(1,\n    2,\n    3)");

    EXPECT_EQ(render_labels({
                  { "Call", { source, 0, 0, 2, 6 } },
                  { "First", { source, 0, 4, 0, 5 } },
                  { "Second", { source, 1, 4, 1, 5 } },
                  { "Third", { source, 2, 4, 2, 5 } },
              }), R"(
 1 │   foo(1,
   · ╭─╯   │
   · │     ╰─▶ First
 2 │ │     2,
   · │     ╰─▶ Second
 3 │ │     3)
   · ╰─────┼┴─▶ Call
   ·       ╰─▶ Third
)");
}

TEST(Renderer, NestedMultiLineLabels) {
    const auto source = source_of("a(b(\n1\n),\n2)");

    EXPECT_EQ(render_labels({ { "Outer", { source, 0, 0, 3, 2 } }, { "Inner", { source, 0, 2, 2, 1 } } }), R"(
 1 │     a(b(
   · ╭───╯ │
   · │ ╭───╯
 2 │ │ │ 1
 3 │ │ │ ),
   · │ ╰─┴─▶ Inner
 4 │ │   2)
   · ╰────┴─▶ Outer
)");
}

TEST(Renderer, CrossingMultiLineLabels) {
    const auto source = source_of("ab\ncd\nef\ngh");

    EXPECT_EQ(render_labels({ { "First", { source, 0, 0, 2, 1 } }, { "Second", { source, 1, 0, 3, 1 } } }), R"(
 1 │     ab
   · ╭───╯
 2 │ │   cd
   · │ ╭─╯
 3 │ │ │ ef
   · ╰─┼─┴─▶ First
 4 │   │ gh
   ·   ╰─┴─▶ Second
)");
}

// A label that includes the newline doesn't continue on the next line.
TEST(Renderer, LabelWithNewline) {
    const auto source = source_of("foo\nbar\nbaz");

    EXPECT_EQ(render_labels({ { "Here", { source, 0, 4 } } }), R"(
 1 │ foo
   · ╰─┴─▶ Here
 2 │ bar
)");
    EXPECT_EQ(render_labels({ { "Here", { source, 3, 4 } } }), R"(
 1 │ foo
   ·    ╰─▶ Here
 2 │ bar
)");
}

// The end of the label is on a line with a wider number than its start.
TEST(Renderer, MultiLineLabelUsesTheWidestLineNumber) {
    const auto report = Report::Builder().message("Message")
                        .label("Here", { source_of("\n\n\n\n\n\n\na(\n1,\n2)"), 7, 0, 9, 2 })
                        .build();

    EXPECT_EQ(render(report), "error: Message\n" R"(    ╭╴test╶─
    ·
  7 │   
  8 │   a(
    · ╭─╯
  9 │ │ 1,
 10 │ │ 2)
    · ╰──┴─▶ Here
    · 
    ╯
)");
}

TEST(Renderer, AsciiGlyphs) {
    const auto source = source_of("foo(1,\n2)");
    const auto output = render_labels({ { "Call", { source, 0, 0, 1, 2 } }, { "Name", { source, 0, 0, 0, 3 } } }, { .glyphs = Glyphs::Ascii() });

    EXPECT_EQ(output, R"(
 1 |   foo(1,
   . +~+ |
   . | ^~^~> Name
 2 | | 2)
   . ^~~^~> Call
)");
    EXPECT_TRUE(std::ranges::all_of(output, [](const char input) { return static_cast<unsigned char>(input) <= 0x7F; }));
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
