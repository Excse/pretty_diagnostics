#include "gtest/gtest.h"

#include <optional>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

#include "pretty_diagnostics/pretty_diagnostics.hpp"

#include "../helpers.hpp"

using namespace pretty_diagnostics;

struct [[=warning("W1", "Unused variable '{name}'")]] UnusedVariable {
    std::string name;
};

static Report report_of(const Severity severity, const std::string& message = "Message") {
    return Report::Builder().severity(severity).message(message).build();
}

TEST(DiagnosticSink, WritesEveryReportImmediately) {
    const auto first = report_of(Severity::Error, "First"), second = report_of(Severity::Info, "Second");

    auto stream = std::ostringstream();
    auto renderer = TextRenderer();
    auto sink = DiagnosticSink(renderer, stream);

    sink.report(first);
    EXPECT_EQ(stream.str(), render(first));

    sink.report(second);
    EXPECT_EQ(stream.str(), render(first) + render(second));
}

TEST(DiagnosticSink, SupportsEveryRenderer) {
    const auto report = report_of(Severity::Error);

    auto stream = std::ostringstream();
    auto renderer = JsonRenderer();
    DiagnosticSink(renderer, stream).report(report);

    EXPECT_EQ(stream.str(), render_json(report));
}

TEST(DiagnosticSink, SupportsAnnotations) {
    auto stream = std::ostringstream();
    auto renderer = TextRenderer();
    auto sink = DiagnosticSink(renderer, stream);
    sink.report(UnusedVariable{ "foo" });

    EXPECT_EQ(stream.str(), "warning[W1]: Unused variable 'foo'\n");
    EXPECT_EQ(sink.count(Severity::Warning), 1);
}

TEST(DiagnosticSink, CountsTheSeverities) {
    auto stream = std::ostringstream();
    auto renderer = TextRenderer();
    auto sink = DiagnosticSink(renderer, stream);
    EXPECT_EQ(sink.count(Severity::Warning), 0);

    for (const auto severity : { Severity::Warning, Severity::Error, Severity::Warning }) sink.report(report_of(severity));

    EXPECT_EQ(sink.count(Severity::Warning), 2);
    EXPECT_EQ(sink.count(Severity::Error), 1);
    EXPECT_EQ(sink.count(Severity::Info), 0);
}

TEST(DiagnosticSink, OnlyErrorsAndBugsAreErrors) {
    const auto has_errors = [](const std::vector<Severity>& severities) {
        auto stream = std::ostringstream();
        auto renderer = TextRenderer();
        auto sink = DiagnosticSink(renderer, stream);
        for (const auto severity : severities) sink.report(report_of(severity));
        return sink.has_errors();
    };

    EXPECT_FALSE(has_errors({}));
    EXPECT_FALSE(has_errors({ Severity::Warning, Severity::Info, Severity::Unknown }));
    EXPECT_TRUE(has_errors({ Severity::Error, Severity::Info }));
    EXPECT_TRUE(has_errors({ Severity::Bug }));
}

TEST(DiagnosticSink, FilterIgnoresReports) {
    auto stream = std::ostringstream();
    auto renderer = TextRenderer();
    auto sink = DiagnosticSink(renderer, stream);
    sink.set_filter([](const Report& report) -> std::optional<Severity> {
        if (report.code() == "W1") return std::nullopt;
        return report.severity();
    });

    sink.report(UnusedVariable{ "foo" });
    EXPECT_EQ(stream.str(), "");
    EXPECT_EQ(sink.count(Severity::Warning), 0);

    const auto other = report_of(Severity::Warning);
    sink.report(other);
    EXPECT_EQ(stream.str(), render(other));
    EXPECT_EQ(sink.count(Severity::Warning), 1);
}

TEST(DiagnosticSink, FilterChangesOnlyTheSeverity) {
    const auto source = source_of("foo");
    const auto build = [&](const Severity severity) {
        return Report::Builder().severity(severity).code("W2").message("Message").label("Label", { source, 0, 3 }).note("Note").help("Help").build();
    };

    auto stream = std::ostringstream();
    auto renderer = TextRenderer();
    auto sink = DiagnosticSink(renderer, stream);
    sink.set_filter([](const Report&) { return Severity::Error; });
    sink.report(build(Severity::Warning));

    EXPECT_EQ(stream.str(), render(build(Severity::Error)));
    EXPECT_EQ(sink.count(Severity::Warning), 0);
    EXPECT_TRUE(sink.has_errors());
}

TEST(DiagnosticSink, FilterKeepsTheWrapping) {
    const auto command = "ld " + std::string(100, 'A');

    auto stream = std::ostringstream();
    auto renderer = TextRenderer();
    auto sink = DiagnosticSink(renderer, stream);
    sink.set_filter([](const Report&) { return Severity::Warning; });
    sink.report(Report::Builder().severity(Severity::Info).message(command).no_wrap().build());

    EXPECT_EQ(stream.str(), "warning: " + command + "\n");
}

TEST(DiagnosticSink, FilterCanBeRemoved) {
    auto stream = std::ostringstream();
    auto renderer = TextRenderer();
    auto sink = DiagnosticSink(renderer, stream);
    sink.set_filter([](const Report&) { return std::nullopt; });
    sink.set_filter({});
    sink.report(report_of(Severity::Error));

    EXPECT_EQ(sink.count(Severity::Error), 1);
}

TEST(DiagnosticSink, KeepsTheColorsOfTheStream) {
    const auto report = report_of(Severity::Error);

    auto stream = std::ostringstream();
    color::set_color_enabled(stream, true);
    auto renderer = TextRenderer();
    DiagnosticSink(renderer, stream).report(report);

    EXPECT_EQ(stream.str(), render(report, {}, true));
    EXPECT_TRUE(color::is_color_enabled(stream));
}

static_assert(!std::is_copy_constructible_v<DiagnosticSink>);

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
