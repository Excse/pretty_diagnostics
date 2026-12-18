#include "gtest/gtest.h"

#include <algorithm>

#include "pretty_diagnostics/renderers/text_renderer.hpp"

#include "../../helpers.hpp"

using namespace pretty_diagnostics;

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
    ASSERT_EQ(result, std::vector<std::string>({ "AAAAA", "AAAAA", "BBBBB", "BBBBB" }));
}

// A space that doesn't fit anymore is replaced by the line break.
TEST(Renderer, WrappedLinesDontStartWithASpace) {
    using Lines = std::vector<std::string>;
    EXPECT_EQ(TextRenderer::wrap_text("Hello World", 5), Lines({ "Hello", "World" }));
    EXPECT_EQ(TextRenderer::wrap_text("Hello   a", 6), Lines({ "Hello", "a" }));
    EXPECT_EQ(TextRenderer::wrap_text("Hello ", 5), Lines({ "Hello" }));

    // Everything else is kept, like an indentation.
    EXPECT_EQ(TextRenderer::wrap_text("Hello World", 6), Lines({ "Hello ", "World" }));
    EXPECT_EQ(TextRenderer::wrap_text("a\n  b  c", 10), Lines({ "a", "  b  c" }));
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

TEST(Renderer, OnlyMessageIsASingleLine) {
    const auto report = Report::Builder().severity(Severity::Info).message("Nothing else to tell").build();

    EXPECT_EQ(render(report), "info: Nothing else to tell\n");
}

TEST(Renderer, NoteWithoutLabelsIsClosed) {
    const auto report = Report::Builder().severity(Severity::Error).message("The file is missing").note("It was never there").build();

    EXPECT_EQ(render(report), "error: The file is missing\n   │ Note: It was never there\n   ╯\n");
}

TEST(Renderer, SeveralNotesAndHelps) {
    const auto report = Report::Builder().message("Message").help("First help").note("First note").note("Second note").help("Second help").build();

    EXPECT_EQ(render(report), "error: Message\n"
                              "   │ Note: First note\n"
                              "   │ Note: Second note\n"
                              "   │ Help: First help\n"
                              "   │ Help: Second help\n"
                              "   ╯\n");
}

// The wrapped lines start below the message, no matter what was written to the stream before.
TEST(Renderer, WrappedMessageIgnoresPreviousOutput) {
    const auto report = Report::Builder().severity(Severity::Info).message(std::string(74, 'A') + " B").build();
    const auto expected = "info: " + std::string(74, 'A') + "\n      B\n";

    auto stream = std::ostringstream();
    auto renderer = TextRenderer();
    renderer.render(report, stream);
    renderer.render(report, stream);

    EXPECT_EQ(stream.str(), expected + expected);
}

TEST(Renderer, WrappedMessageIgnoresColors) {
    const auto report = Report::Builder().severity(Severity::Info).message(std::string(74, 'A') + " B").build();

    EXPECT_EQ(render(report, {}, true), "\033[34minfo\033[0m: " + std::string(74, 'A') + "\n      B\n");
}

// Returns the code in front of every label text, where the text has to be at the end of a line.
static std::vector<std::string> colors_of(const std::string& output, const std::vector<std::string>& texts) {
    std::vector<std::string> colors;
    for (const auto& text : texts) {
        const auto end = output.find(text + "\033[0m\n");
        const auto start = output.rfind("\033[", end);
        colors.push_back(end == std::string::npos ? "" : output.substr(start + 2, end - start - 2));
    }

    return colors;
}

TEST(Renderer, LabelsHaveDifferentColors) {
    const auto first = make_source("a b c", "first"), second = make_source("a b c", "second");
    const auto report = Report::Builder()
                       .severity(Severity::Error)
                       .message("Message")
                       .label("Two", { first, 2, 3 })
                       .label("One", { first, 0, 1 })
                       .label("Three", { first, 4, 5 })
                       .label("Four", { second, 0, 1 })
                       .build();

    const std::vector<std::string> texts = { "One", "Two", "Three", "Four" };
    EXPECT_EQ(colors_of(render(report, {}, true), texts), std::vector<std::string>({ "32m", "35m", "34m", "33m" }));

    // With fewer colors than labels, they are used again.
    Config config;
    config.colors.labels = { { color::Code::FgRed }, { color::Code::FgBlue } };
    EXPECT_EQ(colors_of(render(report, config, true), texts), std::vector<std::string>({ "31m", "34m", "31m", "34m" }));

    config.colors.labels = {};
    const auto output = render(report, config, true);
    EXPECT_NE(output.find("╰─▶ One\n"), std::string::npos) << output;
}

TEST(Renderer, SourceHasTheColorsOfItsLabels) {
    const auto source = make_source("a(你, b)\nc d");
    const auto render_labels = [&](const std::vector<Span>& spans) {
        auto builder = Report::Builder();
        builder.message("Message");
        for (const auto& span : spans) builder.label("Label", span);
        return render(builder.build(), {}, true);
    };

    const auto single = render_labels({ { source, 0, 2, 0, 4 } });
    EXPECT_NE(single.find("│ a(\033[32m你\033[0m, b)\n"), std::string::npos) << single;

    // The shortest label is used if there are several, so the outer one continues after it.
    const auto nested = render_labels({ { source, 0, 0, 0, 8 }, { source, 0, 2, 0, 4 } });
    EXPECT_NE(nested.find("│ \033[32ma(\033[0m\033[35m你\033[0m\033[32m, b)\033[0m\n"), std::string::npos) << nested;

    const auto multi_line = render_labels({ { source, 0, 6, 1, 1 } });
    EXPECT_NE(multi_line.find("a(你, \033[32mb)\033[0m\n"), std::string::npos) << multi_line;
    EXPECT_NE(multi_line.find(" \033[32mc\033[0m d\n"), std::string::npos) << multi_line;

    // An empty label points to a place between two characters, so it doesn't mark any of them.
    const auto empty = render_labels({ { source, 0, 2, 0, 2 } });
    EXPECT_NE(empty.find("│ a(你, b)\n"), std::string::npos) << empty;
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

// A single report can keep its lines, while the same renderer still wraps the others.
TEST(Renderer, ReportsCanDisableWrapping) {
    const auto text = "ld " + std::string(100, 'A') + " " + std::string(100, 'B');
    const auto builder = Report::Builder().severity(Severity::Info).message(text).note(text).label(text, { source_of("a"), 0, 1 });

    const auto unwrapped = Report::Builder(builder).no_wrap().build();
    EXPECT_FALSE(unwrapped.is_wrapped());
    EXPECT_EQ(render(unwrapped), render(builder.build(), { .max_width = std::nullopt }));

    EXPECT_TRUE(builder.build().is_wrapped());
    EXPECT_NE(render(builder.build()), render(unwrapped));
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

TEST(Renderer, CanBeUsedForSeveralReports) {
    const auto source = source_of(std::string(99, '\n') + "a");
    const auto narrow = Report::Builder().message("Message").label("Label", { source, 0, 0 }).build();
    const auto wide = Report::Builder().message("Message").label("Label", { source, 99, 100 }).build();

    auto stream = std::ostringstream();
    auto renderer = TextRenderer();
    renderer.render(wide, stream);
    renderer.render(narrow, stream);

    EXPECT_EQ(stream.str(), render(wide) + render(narrow));
}

TEST(Print, IsAShortcutForTheTextRenderer) {
    const auto report = Report::Builder().severity(Severity::Info).message("The quick brown fox jumps").build();

    auto stream = std::ostringstream();
    print(report, { .max_width = 20 }, stream);

    EXPECT_EQ(stream.str(), render(report, { .max_width = 20 }));
    EXPECT_FALSE(color::is_color_enabled(stream));
}

TEST(Print, KeepsEnabledColors) {
    const auto report = Report::Builder().message("Message").build();

    auto stream = std::ostringstream();
    color::set_color_enabled(stream, true);
    print(report, {}, stream);

    EXPECT_EQ(stream.str(), render(report, {}, true));
    EXPECT_TRUE(color::is_color_enabled(stream));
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
