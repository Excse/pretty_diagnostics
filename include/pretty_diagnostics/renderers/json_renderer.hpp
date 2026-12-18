#pragma once

#include <cstddef>
#include <ostream>

#include "renderer.hpp"

namespace pretty_diagnostics {

/**
 * @brief Renders every `Report` as a JSON object, either on a single line or with an indentation
 *
 * The object always has the same fields, where `code` is null and the lists are empty if the report doesn't have them:
 *
 * @code{.json}
 * {
 *   "severity": "error",
 *   "code": "E1002",
 *   "message": "Unexpected character '2'",
 *   "labels": [
 *     {
 *       "text": "Expected a binary digit",
 *       "path": "example",
 *       "start": { "line": 0, "column": 13, "index": 13 },
 *       "end": { "line": 0, "column": 14, "index": 14 }
 *     }
 *   ],
 *   "notes": [],
 *   "helps": []
 * }
 * @endcode
 *
 * The positions are those of the `Location`, so all of them are 0-based and the end is exclusive. The column is
 * the visual one, while the index is the exact byte in the source. Labels are ordered by their path and their position.
 *
 * The severity is `bug`, `error`, `warning`, `info` or `unknown`. Bytes that aren't valid UTF-8 are replaced by U+FFFD.
 */
class JsonRenderer final : public IReportRenderer {
public:
    /**
     * @brief Creates a renderer, which can be used for any number of reports
     *
     * @param indent Number of spaces for every level, where 0 renders the entire report on a single line
     */
    explicit JsonRenderer(size_t indent = 0);

    /**
     * @brief Renders an entire report to the stream, followed by a newline
     *
     * @param report Report to be rendered
     * @param stream Output stream to write to
     */
    void render(const Report& report, std::ostream& stream) override;

private:
    size_t _indent;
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
