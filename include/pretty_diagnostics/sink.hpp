#pragma once

#include <cstddef>
#include <functional>
#include <iostream>
#include <map>
#include <optional>

#include "annotations.hpp"
#include "renderers/renderer.hpp"
#include "report.hpp"

namespace pretty_diagnostics {
/**
 * @brief Writes all reports of a program with the same renderer to the same stream and counts them
 *
 * Code that finds a problem only needs the sink, but doesn't have to know how or where the reports are written.
 *
 * Every report is written immediately and at once. Colors are used as described by `color::should_use_color`.
 */
class DiagnosticSink {
public:
    /// Returns the severity with which a report is written and counted, or `std::nullopt` to ignore the report
    using Filter = std::function<std::optional<Severity>(const Report&)>;

public:
    /**
     * @brief Creates a sink without any reports
     *
     * @param renderer Renderer for all reports, which has to outlive the sink
     * @param stream Output stream to write to, which has to outlive the sink (defaults to std::cerr)
     */
    explicit DiagnosticSink(IReporterRenderer& renderer, std::ostream& stream = std::cerr);

    DiagnosticSink(const DiagnosticSink&) = delete;

    DiagnosticSink& operator=(const DiagnosticSink&) = delete;

    /**
     * @brief Sets a filter that can ignore reports or change their severity, for example to treat warnings as errors
     *
     * It's used for all reports that follow and replaces the previous filter.
     *
     * @param filter Filter to use, where an empty one keeps every report as it is
     */
    void set_filter(Filter filter);

    /**
     * @brief Writes and counts a report, unless the filter ignores it
     *
     * @param report Report to write
     */
    void report(const Report& report);

    /**
     * @brief Writes and counts the report that is described by the annotations of a struct, unless the filter ignores it
     *
     * @tparam Type Type of the struct, which must have the annotation `bug`, `error`, `warning` or `info`
     * @param values Struct with the values that are used in the texts and the spans of the labels
     */
    template <AnnotatedReport Type>
    void report(const Type& values) {
        report(create_report(values));
    }

    /**
     * @brief Returns how many reports were written with the given severity
     *
     * @param severity Severity to look up
     *
     * @return Number of reports
     */
    [[nodiscard]] size_t count(Severity severity) const;

    /**
     * @brief Returns whether a report was written that usually prevents progress
     *
     * @return True if there was at least one `Severity::Error` or `Severity::Bug`
     */
    [[nodiscard]] bool has_errors() const;

private:
    void _write(const Report& report);

private:
    std::map<Severity, size_t> _counts;
    Filter _filter;
    IReporterRenderer& _renderer;
    std::ostream& _stream;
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
