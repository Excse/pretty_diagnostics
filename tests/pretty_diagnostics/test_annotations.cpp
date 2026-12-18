#include "gtest/gtest.h"

#include <format>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

#include "pretty_diagnostics/pretty_diagnostics.hpp"

#include "../helpers.hpp"

using namespace pretty_diagnostics;

struct [[=error("E1002", "Unexpected character '{got}'")]] UnexpectedChar {
    char got;
    std::string expected;

    [[=label("Expected {expected}")]]
    Span span;
};

struct [[
    =warning("W0001", "The {kind} '{name}' is defined {count} times"),
    =note("Every {kind} needs its own name"),
    =help("Rename '{name}'")
]] AlreadyDefined {
    std::string_view kind, name;
    size_t count;

    [[=label("This is the first definition")]]
    Span first;
    [[=label("'{name}' is defined again")]]
    Span second;
};

struct [[=error("The file can't be read"), =note("The system says: {reason}")]] UnreadableFile {
    std::optional<std::string> reason;

    [[=label("It's included here")]]
    std::optional<Span> include;
};

struct [[
    =error("The number is wrong"),
    =note("The range is {range}"),
    =help("Use {suggestion} instead")
]] WrongNumber {
    [[=label("This is larger than {limit}")]]
    Span span;

    std::optional<std::string> range{ };
    std::optional<int> suggestion{ };
    std::optional<int> limit{ };
};

struct [[=error("The {kind} '{name}' was not found")]] MissingName {
    std::string_view kind;

    [[=label("There is no {kind} '{name}'")]]
    Spanned<std::string> name;

    [[=label("It's similar to '{similar}'")]]
    std::optional<Spanned<std::string>> similar{ };
};

struct [[=bug("This is a bug")]] SomeBug { };

struct [[=info("{{name}} is {name}, {{}} is empty")]] Braces {
    int name;
};

struct Version {
    int major, minor;
};

template <>
struct std::formatter<Version> : std::formatter<std::string> {
    auto format(const Version& version, auto& context) const {
        return std::formatter<std::string>::format(std::format("v{}.{}", version.major, version.minor), context);
    }
};

struct [[=info("Running {version}")]] CustomFormat {
    Version version;
};

struct [[=error("Byte {byte:#04x} is {ratio:.2f}"), =note("{version:>6}"), =help("Offset {offset:+}")]] FormatSpecs {
    int byte;
    double ratio;
    Version version;
    std::optional<int> offset;

    [[=label("[{name:>5}]")]]
    Spanned<std::string> name;
};

using Texts = std::vector<std::string>;

static std::vector<std::string> labels_of(const Report& report) {
    std::vector<std::string> labels;
    for (const auto& file_group : report.file_groups()) {
        for (const auto& [line, line_group] : file_group.line_groups()) {
            for (const auto& label : line_group.labels()) labels.push_back(label.text());
        }
    }

    return labels;
}

TEST(Annotations, DescribesAReport) {
    const auto report = create_report(UnexpectedChar{ '2', "a binary digit", { source_of("0b2"), 2, 3 } });

    EXPECT_EQ(render(report), R"(error[E1002]: Unexpected character '2'
   ╭╴test╶─
   ·
 1 │ 0b2
   ·   ╰─▶ Expected a binary digit
   · 
   ╯
)");
}

TEST(Annotations, SupportsSeveralLabelsWithNoteAndHelp) {
    const auto source = source_of("a = 1\na = 2");
    const auto report = create_report(AlreadyDefined{ "variable", "a", 2, { source, 0, 1 }, { source, 6, 7 } });

    EXPECT_EQ(report.severity(), Severity::Warning);
    EXPECT_EQ(report.code(), "W0001");
    EXPECT_EQ(report.message(), "The variable 'a' is defined 2 times");
    EXPECT_EQ(labels_of(report), std::vector<std::string>({ "This is the first definition", "'a' is defined again" }));
    EXPECT_EQ(report.notes(), Texts({ "Every variable needs its own name" }));
    EXPECT_EQ(report.helps(), Texts({ "Rename 'a'" }));
}

TEST(Annotations, SkipsEmptyOptionals) {
    const auto report = create_report(UnreadableFile{ });

    EXPECT_EQ(report.message(), "The file can't be read");
    EXPECT_EQ(report.notes(), Texts());
    EXPECT_TRUE(report.file_groups().empty());
}

TEST(Annotations, UsesTheValueOfOptionals) {
    const auto report = create_report(UnreadableFile{ "No permission", Span(source_of("include a"), 8, 9) });

    EXPECT_EQ(report.notes(), Texts({ "The system says: No permission" }));
    EXPECT_EQ(labels_of(report), std::vector<std::string>({ "It's included here" }));
}

TEST(Annotations, SkipsTextsThatUseEmptyOptionals) {
    const auto span = Span(source_of("256"), 0, 3);

    const auto empty = create_report(WrongNumber{ .span = span });
    EXPECT_EQ(empty.message(), "The number is wrong");
    EXPECT_EQ(empty.notes(), Texts());
    EXPECT_EQ(empty.helps(), Texts());
    EXPECT_TRUE(labels_of(empty).empty());

    const auto partial = create_report(WrongNumber{ .span = span, .range = "0 to 255" });
    EXPECT_EQ(partial.notes(), Texts({ "The range is 0 to 255" }));
    EXPECT_EQ(partial.helps(), Texts());

    const auto full = create_report(WrongNumber{ span, "0 to 255", 255, 200 });
    EXPECT_EQ(full.notes(), Texts({ "The range is 0 to 255" }));
    EXPECT_EQ(full.helps(), Texts({ "Use 255 instead" }));
    EXPECT_EQ(labels_of(full), std::vector<std::string>({ "This is larger than 200" }));
}

TEST(Annotations, SpannedIsAValueAndAPlace) {
    const auto source = source_of("foo = fooo");

    const auto report = create_report(MissingName{ .kind = "variable", .name = { "fooo", { source, 6, 10 } } });
    EXPECT_EQ(report.message(), "The variable 'fooo' was not found");
    EXPECT_EQ(labels_of(report), std::vector<std::string>({ "There is no variable 'fooo'" }));

    const auto with_similar = create_report(MissingName{
        .kind = "variable",
        .name = { "fooo", { source, 6, 10 } },
        .similar = Spanned<std::string>{ "foo", { source, 0, 3 } },
    });

    const auto& line_group = with_similar.file_groups().front().line_groups().begin()->second;
    ASSERT_EQ(line_group.labels().size(), 2);
    for (const auto& label : line_group.labels()) {
        const auto is_similar = label.text() == "It's similar to 'foo'";
        EXPECT_EQ(label.span().substr(), is_similar ? "foo" : "fooo");
    }
}

TEST(Annotations, SupportsEverySeverityWithoutCode) {
    const auto report = create_report(SomeBug{ });

    EXPECT_EQ(report.severity(), Severity::Bug);
    EXPECT_EQ(report.code(), std::nullopt);
    EXPECT_EQ(create_report(UnreadableFile{ }).severity(), Severity::Error);
    EXPECT_EQ(create_report(Braces{ }).severity(), Severity::Info);
}

struct [[=info("{stage}", "{path}")]] Progress {
    std::optional<std::string_view> stage;
    std::string_view path;
};

TEST(Annotations, CodeCanUseMembers) {
    const auto report = create_report(Progress{ "parsing", "main.ark" });
    EXPECT_EQ(report.code(), "parsing");
    EXPECT_EQ(render(report), "info[parsing]: main.ark\n");

    EXPECT_EQ(create_report(Progress{ std::nullopt, "main.ark" }).code(), std::nullopt);
}

TEST(Annotations, DoubledBracesAreLiteral) {
    EXPECT_EQ(create_report(Braces{ 5 }).message(), "{name} is 5, {} is empty");
}

TEST(Annotations, UsesCustomFormatters) {
    EXPECT_EQ(create_report(CustomFormat{ { 1, 2 } }).message(), "Running v1.2");
}

TEST(Annotations, SupportsFormatSpecs) {
    const auto name = Spanned<std::string>{ "ab", { source_of("ab"), 0, 2 } };

    const auto report = create_report(FormatSpecs{ 10, 3.14159, { 1, 2 }, 5, name });
    EXPECT_EQ(report.message(), "Byte 0x0a is 3.14");
    EXPECT_EQ(report.notes(), Texts({ "  v1.2" }));
    EXPECT_EQ(report.helps(), Texts({ "Offset +5" }));
    EXPECT_EQ(labels_of(report), std::vector<std::string>({ "[   ab]" }));

    EXPECT_EQ(create_report(FormatSpecs{ 10, 3.14159, { 1, 2 }, std::nullopt, name }).helps(), Texts());
}

struct [[=error("Message"), =note("First {a}"), =help("Help {a}"), =note("Second {b}"), =note("Third {a}"), =help("Help {b}")]] SeveralNotes {
    int a;
    std::optional<int> b;
};

TEST(Annotations, SupportsSeveralNotesAndHelps) {
    const auto full = create_report(SeveralNotes{ 1, 2 });
    EXPECT_EQ(full.notes(), Texts({ "First 1", "Second 2", "Third 1" }));
    EXPECT_EQ(full.helps(), Texts({ "Help 1", "Help 2" }));

    const auto partial = create_report(SeveralNotes{ 1, std::nullopt });
    EXPECT_EQ(partial.notes(), Texts({ "First 1", "Third 1" }));
    EXPECT_EQ(partial.helps(), Texts({ "Help 1" }));
}

struct [[=info("Running {command}"), =no_wrap()]] Running {
    std::string command;
};

TEST(Annotations, CanDisableWrapping) {
    const auto command = "ld " + std::string(100, 'A');
    const auto report = create_report(Running{ command });

    EXPECT_FALSE(report.is_wrapped());
    EXPECT_EQ(render(report), "info: Running " + command + "\n");
    EXPECT_TRUE(create_report(Braces{ 5 }).is_wrapped());
}

TEST(Annotations, CanBePrinted) {
    auto stream = std::ostringstream();
    print(Braces{ 5 }, {}, stream);

    EXPECT_EQ(stream.str(), render(create_report(Braces{ 5 })));
}

// Everything below is checked by the compiler, as a wrong annotation must not compile.

static_assert(AnnotatedReport<UnexpectedChar>);
static_assert(!AnnotatedReport<Version>);
static_assert(!AnnotatedReport<int>);

// Returns why the type can't be used for a report, or an empty text if there is nothing wrong with it.
static consteval std::string_view mistake_in(const std::meta::info type) {
    try {
        check_annotations(type);
        return "";
    } catch (const std::meta::exception& exception) {
        return std::define_static_string(std::string_view(exception.what()));
    }
}

struct [[=error("Unknown {nam}")]] WrongName { int name; };
struct [[=error("{cod}", "Message")]] WrongNameInCode { int code; };
struct [[=error("Not closed {name")]] NotClosed { int name; };
struct [[=error("Not opened name}")]] NotOpened { int name; };
struct [[=error("The {span}")]] NotFormattable { Span span; };
struct [[=error("The {name}")]] NotFormattableSpanned { Spanned<Span> name; };
struct [[=error("Maybe {name}")]] MaybeEmpty { std::optional<int> name; };
struct [[=error("First"), =error("Second")]] TwoMessages { };
struct [[=error("The {name:d}")]] WrongFormat { std::string name; };
struct [[=error("The {name:{width}}")]] NestedFormat { int name, width; };
struct [[=error("The {nam:d}")]] WrongNameWithFormat { int name; };
struct [[=error("Message")]] WrongLabel { [[=label("Label")]] int name; };
struct [[=error("Message")]] WrongNameInLabel { [[=label("Label {nam}")]] Span span; };
struct [[=error("Message"), =label("Label")]] LabelWithoutSpan { };
struct [[=error("Message")]] TwoLabels { [[=label("First"), =label("Second")]] Span span; };
struct [[=error("Message"), =note("{name}"), =note("{nam}")]] WrongSecondNote { int name; };
struct [[=error("Message"), =help("{name}"), =help("{nam}")]] WrongSecondHelp { int name; };
struct [[=error("Message")]] HeaderOfMember { [[=warning("Warning")]] int name; };
struct [[=error("Message")]] NoteOfMember { [[=note("Note")]] int name; };
struct [[=error("Message")]] HelpOfMember { [[=help("Help")]] int name; };
struct [[=error("Message")]] NoWrapOfMember { [[=no_wrap()]] int name; };
struct [[=error("Message"), =no_wrap(), =no_wrap()]] TwoNoWraps { };

static_assert(mistake_in(^^UnexpectedChar) == "");
static_assert(mistake_in(^^AlreadyDefined) == "");
static_assert(mistake_in(^^UnreadableFile) == "");
static_assert(mistake_in(^^WrongNumber) == "");
static_assert(mistake_in(^^MissingName) == "");
static_assert(mistake_in(^^Progress) == "");
static_assert(mistake_in(^^Running) == "");
static_assert(mistake_in(^^WrongName) == "'{nam}' is used, but there is no member with this name");
static_assert(mistake_in(^^WrongNameInCode) == "'{cod}' is used, but there is no member with this name");
static_assert(mistake_in(^^NotClosed) == "A '{' is never closed, use '{{' to print a brace");
static_assert(mistake_in(^^NotOpened) == "A '}' is never opened, use '}}' to print a brace");
static_assert(mistake_in(^^NotFormattable) == "The member 'span' can't be used in a text, as its type has no std::formatter");
static_assert(mistake_in(^^NotFormattableSpanned) == "The member 'name' can't be used in a text, as its type has no std::formatter");
static_assert(mistake_in(^^MaybeEmpty) == "The member 'name' can be empty, so it can't be used in the message");
static_assert(mistake_in(^^WrongFormat) == "The format of '{name:d}' is wrong for the type of this member");
static_assert(mistake_in(^^NestedFormat) == "The format of '{name:{width}' is wrong for the type of this member");
static_assert(mistake_in(^^WrongNameWithFormat) == "'{nam}' is used, but there is no member with this name");
static_assert(mistake_in(^^TwoMessages) == "There can only be one ReportHeader for 'TwoMessages'");
static_assert(mistake_in(^^WrongLabel) == "The label of 'name' needs a Span, a Spanned or a std::optional of them");
static_assert(mistake_in(^^WrongNameInLabel) == "'{nam}' is used, but there is no member with this name");
static_assert(mistake_in(^^LabelWithoutSpan) == "A label belongs to a member, as it needs a Span");
static_assert(mistake_in(^^TwoLabels) == "There can only be one LabelText for 'span'");
static_assert(mistake_in(^^WrongSecondNote) == "'{nam}' is used, but there is no member with this name");
static_assert(mistake_in(^^WrongSecondHelp) == "'{nam}' is used, but there is no member with this name");
static_assert(mistake_in(^^HeaderOfMember) == "Only a label belongs to a member, the other annotations belong to the struct");
static_assert(mistake_in(^^NoteOfMember) == "Only a label belongs to a member, the other annotations belong to the struct");
static_assert(mistake_in(^^HelpOfMember) == "Only a label belongs to a member, the other annotations belong to the struct");
static_assert(mistake_in(^^NoWrapOfMember) == "Only a label belongs to a member, the other annotations belong to the struct");
static_assert(mistake_in(^^TwoNoWraps) == "There can only be one NoWrap for 'TwoNoWraps'");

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