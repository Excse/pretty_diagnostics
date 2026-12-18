#include "gtest/gtest.h"

#include <iomanip>
#include <sstream>
#include <string>

#include "pretty_diagnostics/renderers/json_renderer.hpp"

#include "../../helpers.hpp"

using namespace pretty_diagnostics;

static std::string render_json_message(const std::string& message) {
    const auto output = render_json(Report::Builder().message(message).build());

    const std::string prefix = R"({"severity":"error","code":null,"message":)", suffix = ",\"labels\":[],\"notes\":[],\"helps\":[]}\n";
    EXPECT_TRUE(output.starts_with(prefix)) << output;
    EXPECT_TRUE(output.ends_with(suffix)) << output;

    return output.substr(prefix.size(), output.size() - prefix.size() - suffix.size());
}

TEST(JsonRenderer, ContainsEverything) {
    const auto report = Report::Builder()
                       .severity(Severity::Warning)
                       .code("W1")
                       .message("Message")
                       .label("Label", { source_of("a\nbc"), 2, 4 })
                       .note("Note")
                       .note("Another \"note\"")
                       .help("Help")
                       .build();

    EXPECT_EQ(render_json(report),
              R"({"severity":"warning","code":"W1","message":"Message","labels":[{"text":"Label","path":"test",)"
              R"("start":{"line":1,"column":0,"index":2},"end":{"line":1,"column":2,"index":4}}],"notes":["Note","Another \"note\""],"helps":["Help"]})" "\n");
}

TEST(JsonRenderer, CanBeIndented) {
    const auto with_label = Report::Builder().message("Message").label("Label", { source_of("abc"), 0, 1 }).build();
    EXPECT_EQ(render_json(with_label, 4), R"({
    "severity": "error",
    "code": null,
    "message": "Message",
    "labels": [
        {
            "text": "Label",
            "path": "test",
            "start": { "line": 0, "column": 0, "index": 0 },
            "end": { "line": 0, "column": 1, "index": 1 }
        }
    ],
    "notes": [],
    "helps": []
}
)");

    const auto without_labels = Report::Builder().message("Message").build();
    EXPECT_EQ(render_json(without_labels, 2), R"({
  "severity": "error",
  "code": null,
  "message": "Message",
  "labels": [],
  "notes": [],
  "helps": []
}
)");
}

TEST(JsonRenderer, OrdersLabelsByPathAndPosition) {
    const auto first = make_source("abc", "a"), second = make_source("abc", "b");
    const auto report = Report::Builder()
                       .message("Message")
                       .label("4", { second, 1, 2 })
                       .label("2", { first, 2, 3 })
                       .label("3", { second, 0, 1 })
                       .label("1", { first, 0, 1 })
                       .build();

    const auto output = render_json(report);
    size_t previous = 0;
    for (const auto* text : { "\"1\"", "\"2\"", "\"3\"", "\"4\"" }) {
        const auto position = output.find(std::string("{\"text\":") + text);
        ASSERT_NE(position, std::string::npos) << output;
        EXPECT_GT(position, previous);
        previous = position;
    }
}

TEST(JsonRenderer, EscapesTexts) {
    EXPECT_EQ(render_json_message("\"a\" \\ \n\r\t"), R"("\"a\" \\ \n\r\t")");
    EXPECT_EQ(render_json_message(std::string("\0\x1f\x7f", 3)), "\"\\u0000\\u001f\x7f\"");
}

TEST(JsonRenderer, KeepsUnicode) {
    EXPECT_EQ(render_json_message("ä 中 😀"), "\"ä 中 😀\"");
}

TEST(JsonRenderer, ReplacesInvalidUnicode) {
    EXPECT_EQ(render_json_message("\xC3"), R"("\ufffd")");                     // Truncated
    EXPECT_EQ(render_json_message("\xC3" "a"), R"("\ufffda")");                // Missing continuation
    EXPECT_EQ(render_json_message("\x80"), R"("\ufffd")");                     // Only a continuation
    EXPECT_EQ(render_json_message("\xC0\xAF"), R"("\ufffd\ufffd")");           // Overlong
    EXPECT_EQ(render_json_message("\xED\xA0\x80"), R"("\ufffd\ufffd\ufffd")"); // Surrogate
}

TEST(JsonRenderer, IgnoresTheFormattingOfTheStream) {
    const auto report = Report::Builder().message("Message").build();

    auto stream = std::ostringstream();
    stream << std::setw(500) << std::hex;
    JsonRenderer().render(report, stream);

    EXPECT_EQ(stream.str(), render_json(report));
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
