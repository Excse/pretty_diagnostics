#include "pretty_diagnostics/sink.hpp"
#include "pretty_diagnostics/color.hpp"

#include <sstream>
#include <utility>

using namespace pretty_diagnostics;

DiagnosticSink::DiagnosticSink(IReportRenderer& renderer, std::ostream& stream) 
    : _renderer(renderer), _stream(stream) {
}

void DiagnosticSink::set_filter(Filter filter) {
    _filter = std::move(filter);
}

void DiagnosticSink::report(const Report& report) {
    const auto severity = _filter ? _filter(report) : report.severity();
    if (!severity.has_value()) {
        return;
    }

    _counts[severity.value()]++;

    if (severity.value() == report.severity()) {
        _write(report);
    } else {
        _write(Report(report.message(), report.code(), severity.value(), report.file_groups(), report.notes(), report.helps(),
                      report.is_wrapped()));
    }
}

void DiagnosticSink::_write(const Report& report) {
    std::ostringstream buffer;
    color::set_color_enabled(buffer, color::should_use_color(_stream));

    _renderer.render(report, buffer);

    const auto text = buffer.view();
    _stream.write(text.data(), static_cast<std::streamsize>(text.size()));
}

size_t DiagnosticSink::count(const Severity severity) const {
    const auto it = _counts.find(severity);
    return it != _counts.end() ? it->second : 0;
}

bool DiagnosticSink::has_errors() const {
    return count(Severity::Error) > 0 || count(Severity::Bug) > 0;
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
