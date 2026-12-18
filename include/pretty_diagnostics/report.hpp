#pragma once

#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "label.hpp"

namespace pretty_diagnostics {
/**
 * @brief Indicates the importance of a diagnostic
 */
enum class Severity {
    Bug,     ///< Problem in the program that creates the report, not in its input
    Error,   ///< Serious problem that usually prevents progress
    Warning, ///< Suspicious or suboptimal situation
    Info,    ///< Informational message
    Unknown, ///< Unspecified or not set
};

/**
 * @brief A set of labels that start on the same 0-based line number
 */
class LineGroup {
public:
    /**
     * @brief Constructs a group for a single line and its labels
     *
     * @param line_number 0-based line number
     * @param labels Labels associated with this line
     */
    LineGroup(size_t line_number, std::set<Label> labels);

    /**
     * @brief Returns the 0-based line number
     *
     * @return 0-based line number of this group
     */
    [[nodiscard]] size_t line_number() const { return _line_number; }

    /**
     * @brief Returns the set of labels for this line
     *
     * @return Const reference to labels
     */
    [[nodiscard]] const std::set<Label>& labels() const { return _labels; }

    /**
     * @brief Returns the set of labels for this line
     *
     * @return Reference to labels
     */
    [[nodiscard]] std::set<Label>& labels() { return _labels; }

private:
    std::set<Label> _labels;
    size_t _line_number;
};

/**
 * @brief Groups `LineGroup`s belonging to the same `Source`
 */
class FileGroup {
public:
    using MappedLineGroups = std::map<size_t, LineGroup>;

public:
    /**
     * @brief Constructs a group for a source file with its line groups
     *
     * @param source Backing source for the group
     * @param line_groups Mapping from line number to line groups
     */
    FileGroup(const std::shared_ptr<Source>& source, MappedLineGroups line_groups);

    /**
     * @brief Returns the map of line groups
     *
     * @return Reference to mapped line groups
     */
    [[nodiscard]] const MappedLineGroups& line_groups() const { return _line_groups; }

    /**
     * @brief Returns the map of line groups
     *
     * @return Reference to mapped line groups
     */
    [[nodiscard]] MappedLineGroups& line_groups() { return _line_groups; }

    /**
     * @brief Returns the source this file group refers to
     *
     * @return Shared pointer to the backing source
     */
    [[nodiscard]] const std::shared_ptr<Source>& source() const { return _source; }

private:
    std::shared_ptr<Source> _source;
    MappedLineGroups _line_groups;
};

/**
 * @brief Represents a fully constructed diagnostic report to be rendered
 */
class Report {
public:
    using FileGroups = std::vector<FileGroup>;
    class Builder;

public:
    /**
     * @brief Constructs a report
     *
     * @param message Primary diagnostic message
     * @param code Optional error code or identifier
     * @param severity Diagnostic severity
     * @param file_groups File groups in the order in which they are shown, with one for each source
     * @param notes Notes with additional context
     * @param helps Help texts with suggestions
     * @param is_wrapped Whether long lines can be wrapped
     */
    Report(std::string message, std::optional<std::string> code, Severity severity, FileGroups file_groups,
           std::vector<std::string> notes, std::vector<std::string> helps, bool is_wrapped);

    /**
     * @brief Returns the file groups, in the order in which their first labels were added
     *
     * @return Reference to the file groups
     */
    [[nodiscard]] const FileGroups& file_groups() const { return _file_groups; }

    /**
     * @brief Returns the file groups, in the order in which their first labels were added
     *
     * @return Reference to the file groups
     */
    [[nodiscard]] FileGroups& file_groups() { return _file_groups; }

    /**
     * @brief Returns the severity of this report
     *
     * @return Report severity
     */
    [[nodiscard]] Severity severity() const { return _severity; }

    /**
     * @brief Returns the primary diagnostic message
     *
     * @return Message string
     */
    [[nodiscard]] const std::string& message() const { return _message; }

    /**
     * @brief Returns the notes with additional context, in the order in which they were added
     *
     * @return Reference to the notes
     */
    [[nodiscard]] const std::vector<std::string>& notes() const { return _notes; }

    /**
     * @brief Returns the help texts with suggestions, in the order in which they were added
     *
     * @return Reference to the help texts
     */
    [[nodiscard]] const std::vector<std::string>& helps() const { return _helps; }

    /**
     * @brief Returns an optional error code or identifier
     *
     * @return Optional code string
     */
    [[nodiscard]] const std::optional<std::string>& code() const { return _code; }

    /**
     * @brief Returns whether long lines can be wrapped, which is only used by the `TextRenderer`
     *
     * @return False if every text has to stay on its line, no matter how long it is
     */
    [[nodiscard]] bool is_wrapped() const { return _is_wrapped; }

private:
    std::vector<std::string> _notes, _helps;
    std::optional<std::string> _code;
    FileGroups _file_groups;
    std::string _message;
    Severity _severity;
    bool _is_wrapped;
};

/**
 * @brief Fluent builder for constructing `Report` instances
 */
class Report::Builder {
public:
    /**
     * @brief Sets report severity
     *
     * @param severity Severity to set
     *
     * @return Reference to this builder
     */
    Builder& severity(Severity severity);

    /**
     * @brief Sets the main diagnostic message
     *
     * @param message Diagnostic message text
     *
     * @return Reference to this builder
     */
    Builder& message(std::string message);

    /**
     * @brief Sets an optional error code or identifier
     *
     * @param code Error code or identifier
     *
     * @return Reference to this builder
     */
    Builder& code(std::string code);

    /**
     * @brief Adds a label to the report
     *
     * Labels can overlap each other, continue over several lines or be empty to only mark a position
     *
     * The files are shown in the order in which their first labels were added
     *
     * @param text Label message
     * @param span Source span the label refers to
     *
     * @return Reference to this builder
     */
    Builder& label(std::string text, Span span);

    /**
     * @brief Adds a note, where a report can have several of them
     *
     * @param note Note text
     *
     * @return Reference to this builder
     */
    Builder& note(std::string note);

    /**
     * @brief Adds a help text, where a report can have several of them
     *
     * @param help Help text
     *
     * @return Reference to this builder
     */
    Builder& help(std::string help);

    /**
     * @brief Keeps every text of the report on its line, no matter how long it is
     *
     * This is meant for texts that are copied, like a command, as the `TextRenderer` would otherwise break them apart
     *
     * @return Reference to this builder
     */
    Builder& no_wrap();

    /**
     * @brief Builds a complete `Report`
     *
     * @return The constructed report
     * @throws std::exception If required fields are missing
     */
    [[nodiscard]] Report build() const;

private:
    std::optional<std::string> _message, _code;
    std::vector<std::string> _notes, _helps;
    std::optional<Severity> _severity;
    FileGroups _file_groups;
    bool _is_wrapped = true;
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
