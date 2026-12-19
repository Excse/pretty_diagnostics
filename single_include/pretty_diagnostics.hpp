#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <format>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include <cstddef>
#include <iostream>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include <ostream>
#include <vector>

namespace pretty_diagnostics::color {

/**
 * @brief ANSI escape codes for text styling and coloring
 */
enum class Code {
    Reset = 0,
    Bold = 1,
    Dim = 2,
    Italic = 3,
    Underline = 4,
    Blink = 5,
    Reverse = 7,
    Hidden = 8,
    Strikethrough = 9,

    FgBlack = 30,
    FgRed = 31,
    FgGreen = 32,
    FgYellow = 33,
    FgBlue = 34,
    FgMagenta = 35,
    FgCyan = 36,
    FgWhite = 37,
    FgDefault = 39,

    BgBlack = 40,
    BgRed = 41,
    BgGreen = 42,
    BgYellow = 43,
    BgBlue = 44,
    BgMagenta = 45,
    BgCyan = 46,
    BgWhite = 47,
    BgDefault = 49,

    FgBrightBlack = 90,
    FgBrightRed = 91,
    FgBrightGreen = 92,
    FgBrightYellow = 93,
    FgBrightBlue = 94,
    FgBrightMagenta = 95,
    FgBrightCyan = 96,
    FgBrightWhite = 97,

    BgBrightBlack = 100,
    BgBrightRed = 101,
    BgBrightGreen = 102,
    BgBrightYellow = 103,
    BgBrightBlue = 104,
    BgBrightMagenta = 105,
    BgBrightCyan = 106,
    BgBrightWhite = 107,
};

/**
 * @brief Codes that are applied together, for example `{ Code::Bold, Code::FgRed }`
 */
using Style = std::vector<Code>;

/**
 * @brief Style without any codes, with which a text is written as it is
 */
inline constexpr Style NO_STYLE = {};

/**
 * @brief Outputs a single ANSI escape code to the given stream
 *
 * If color output is disabled for the stream, this operation produces no output
 *
 * @param os Target output stream
 * @param code ANSI style or color code to emit
 * @return Reference to the given stream
 */
std::ostream& operator<<(std::ostream& os, Code code);

/**
 * @brief Holds a piece of text together with one or more ANSI style codes
 *
 * This is a lightweight proxy type used to apply multiple styles to a text
 * segment and automatically reset formatting after output
 */
struct StyledText {
    Style style;
    std::string_view text;
};

/**
 * @brief Outputs styled text to the given stream
 *
 * All style codes are emitted in order, followed by the text and a final
 * reset code to restore default formatting. Without any style codes, only
 * the text is written
 *
 * @param os Target output stream
 * @param text Styled text to be written
 * @return Reference to the given stream
 */
std::ostream& operator<<(std::ostream& os, const StyledText& text);

/**
 * @brief Creates a styled text object from a text and a set of ANSI codes
 *
 * This helper enables concise and expressive syntax for applying multiple
 * styles to a single text segment
 *
 * @param text Text to be styled
 * @param codes ANSI style and color codes to apply
 * @return A `StyledText` instance containing the provided styles and text
 */
[[nodiscard]] StyledText style(std::string_view text, const Style& codes);

/**
 * @brief Returns a unique `std::ios_base::xalloc` index used to store
 *        per-stream color enable state
 *
 * @return Index used for accessing the stream-local color flag
 */
int color_enabled_index();

/**
 * @brief Enables or disables color output for a specific output stream
 *
 * When disabled, no ANSI escape codes will be emitted for that stream
 *
 * @param os Output stream to modify
 * @param enabled Whether color output should be enabled
 */
void set_color_enabled(std::ostream& os, bool enabled);

/**
 * @brief Checks whether color output is enabled for the given stream
 *
 * @param os Output stream to query
 * @return True if color output is enabled, false otherwise
 */
bool is_color_enabled(std::ostream& os);

/**
 * @brief Checks whether something that is written to the given stream should be colored
 *
 * This is the choice that was made with `set_color_enabled`. Without one, it depends on `is_colorable`.
 *
 * @param os Output stream to query
 * @return True if colors should be used, false otherwise
 */
bool should_use_color(std::ostream& os);

/**
 * @brief Checks whether the given output stream supports colored output.
 *
 * Performs a platform-specific best-effort check to determine whether the
 * stream is connected to a terminal capable of displaying ANSI escape codes.
 *
 * @param os Output stream to check
 * @return True if the stream likely supports color output
 */
bool is_colorable(const std::ostream& os);

/**
 * @brief Enables or disables color output for a stream based on its capability.
 *
 * Calls `is_colorable(os)` and enables color output if supported, otherwise
 * disables it.
 *
 * @param os Output stream to initialize
 */
void auto_enable_color(std::ostream& os);

} // namespace pretty_diagnostics::color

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

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace pretty_diagnostics {
/**
 * @brief Collection of glyphs used for rendering text-based UI elements
 *
 * A GlyphSet defines all characters used to draw borders, connectors,
 * labels, and indicators in the TextRenderer. Different glyph sets
 * (e.g. Unicode or ASCII) allow the renderer to adapt to terminal
 * capabilities and user preferences
 */
struct GlyphSet {
    std::string corner_top_left;
    std::string corner_bottom_right;
    std::string tee_right;
    std::string tee_left;
    std::string cross;
    std::string cap_left;
    std::string cap_right;
    std::string line_vertical;
    std::string line_horizontal;
    std::string corner_bottom_left;
    std::string tee_up;
    std::string filler;
    std::string arrow_right;
};

namespace Glyphs {
    /**
     * @brief Glyph of a cell in which nothing is drawn, which is the same for every glyph set
     */
    inline constexpr std::string EMPTY = " ";

    /**
     * @brief Returns a Unicode glyph set for rich terminal rendering
     *
     * Uses box-drawing and symbolic Unicode characters. Recommended
     * for modern terminals with full Unicode support
     */
    GlyphSet Unicode();

    /**
     * @brief Returns an ASCII-only glyph set for maximum compatibility
     *
     * Uses simple ASCII characters to ensure correct rendering on
     * limited or legacy terminals
     */
    GlyphSet Ascii();
} // namespace Glyphs

/**
 * @brief Collection of color styles used for semantic highlighting
 *
 * A ColorSet groups together styles used to visually distinguish
 * different kinds of messages (errors, warnings, notes, etc.)
 * in the TextRenderer output.
 */
struct ColorSet {
    color::Style bug;
    color::Style error;
    color::Style warning;
    color::Style info;
    color::Style unknown;
    std::vector<color::Style> labels;
};

namespace Colors {
    /**
     * @brief Returns the default ANSI color set for rendering
     *
     * Provides a sensible set of ANSI color styles suitable for
     * most terminals. Intended as the default color configuration
     * for the TextRenderer.
     */
    ColorSet Default();
} // namespace Colors

/**
 * @brief Collection of names that are printed for the severities
 *
 * Every report starts with the name of its severity, so a program can use
 * its own wording (e.g. "internal compiler error" instead of "bug")
 */
struct NameSet {
    std::string bug;
    std::string error;
    std::string warning;
    std::string info;
    std::string unknown;
};

namespace Names {
    /**
     * @brief Returns the default lowercase names of the severities
     */
    NameSet Default();
} // namespace Names

/**
 * @brief Configuration options for the TextRenderer
 *
 * Controls visual aspects of the renderer, including which glyph
 * set is used to draw borders, connectors, and labels
 */
struct Config {
    /**
     * @brief Glyph set used for rendering.
     *
     * Defaults to the Unicode glyph set.
     */
    GlyphSet glyphs = Glyphs::Unicode();

    /**
     * @brief Color set used for rendering.
     *
     * Defaults to the standard ANSI color set.
     */
    ColorSet colors = Colors::Default();

    /**
     * @brief Names used for the severities.
     *
     * Defaults to the lowercase names of the severities.
     */
    NameSet names = Names::Default();

    /**
     * @brief Maximum width of a line, after which messages, labels, notes and helps are wrapped.
     *
     * Use std::nullopt to never wrap a line, e.g. to keep a printed command copyable. Source lines are never wrapped.
     */
    std::optional<size_t> max_width = 80;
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

#include <ostream>

#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include <format>

#include <filesystem>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace pretty_diagnostics {
/**
 * @brief A position inside a `Source`, expressed as (row, column, index)
 *
 * The `index` is a 0-based absolute character offset into the source contents.
 * `row` and `column` represent human-readable coordinates, the `index` defines ordering
 */
class Location {
public:
    /**
     * @brief Constructs a location with the given coordinates and absolute index
     *
     * @param row 0-based line number
     * @param column 0-based column number
     * @param index 0-based absolute character index
     */
    Location(size_t row, size_t column, size_t index);

    /**
     * @brief Constructs a default-initialized location (all -1).
     */
    Location() = delete;

    /**
     * @brief Orders locations by their absolute index
     *
     * @param lhs Left-hand location
     * @param rhs Right-hand location
     *
     * @return True if @p lhs precedes @p rhs by absolute index
     */
    friend bool operator<(const Location& lhs, const Location& rhs) { return lhs._index < rhs._index; }

    /**
     * @brief Less-than-or-equal comparison derived from `>=`
     *
     * @param lhs Left-hand location
     * @param rhs Right-hand location
     *
     * @return True if @p lhs is not greater than @p rhs
     */
    friend bool operator<=(const Location& lhs, const Location& rhs) { return rhs >= lhs; }

    /**
     * @brief Greater-than comparison derived from `<`
     *
     * @param lhs Left-hand location
     * @param rhs Right-hand location
     *
     * @return True if @p lhs succeeds @p rhs by absolute index
     */
    friend bool operator>(const Location& lhs, const Location& rhs) { return rhs < lhs; }

    /**
     * @brief Greater-than-or-equal comparison derived from `<`
     *
     * @param lhs Left-hand location
     * @param rhs Right-hand location
     *
     * @return True if @p lhs is not less than @p rhs
     */
    friend bool operator>=(const Location& lhs, const Location& rhs) { return !(lhs < rhs); }

    /**
     * @brief Equality compares row, column and index
     *
     * @param lhs Left-hand location
     * @param rhs Right-hand location
     *
     * @return True if all coordinates and index are equal
     */
    friend bool operator==(const Location& lhs, const Location& rhs) {
        return lhs._row == rhs._row && lhs._column == rhs._column && lhs._index == rhs._index;
    }

    /**
     * @brief Inequality based on `operator==`
     *
     * @param lhs Left-hand location
     * @param rhs Right-hand location
     *
     * @return True if the locations differ
     */
    friend bool operator!=(const Location& lhs, const Location& rhs) { return !(lhs == rhs); }

    /**
     * @brief Returns the 0-based column number
     *
     * @return 0-based column number
     */
    [[nodiscard]] auto column() const { return _column; }

    /**
     * @brief Returns the 0-based absolute character index
     *
     * @return 0-based absolute index
     */
    [[nodiscard]] auto index() const { return _index; }

    /**
     * @brief Returns the 0-based row (line) number
     *
     * @return 0-based row number
     */
    [[nodiscard]] auto row() const { return _row; }

private:
    size_t _row, _column;
    size_t _index;
};

/**
 * @brief Abstract interface for reading and mapping source text
 */
class Source {
public:
    virtual ~Source() = default;

    /**
     * @brief Returns a location corresponding to the given row and column
     *
     * @param row 0-based line number
     * @param column 0-based column number
     *
     * @return Mapped location.
     */
    [[nodiscard]] virtual Location from_coords(size_t row, size_t column) const = 0;

    /**
     * @brief Returns a location for the given absolute character index
     *
     * @param index 0-based absolute character index
     *
     * @return Mapped location
     */
    [[nodiscard]] virtual Location from_index(size_t index) const = 0;

    /**
     * @brief Returns the substring between two locations
     *
     * @param start Inclusive start location
     * @param end Exclusive end location
     *
     * @return Substring between @p start and @p end
     */
    [[nodiscard]] virtual std::string substr(const Location& start, const Location& end) const = 0;

    /**
     * @brief Returns the full line at the given location
     *
     * @param location A location within the desired line
     *
     * @return The entire line contents without a trailing newline
     */
    [[nodiscard]] virtual std::string line(const Location& location) const = 0;

    /**
     * @brief Returns the contents of the specified line number
     *
     * @param line_number 0-based line number
     *
     * @return The entire line contents without a trailing newline
     */
    [[nodiscard]] virtual std::string line(size_t line_number) const = 0;

    /**
     * @brief Returns the total number of lines in the source
     *
     * @return Line count
     */
    [[nodiscard]] virtual size_t line_count() const = 0;

    /**
     * @brief Returns the entire contents of the source
     *
     * @return Full source contents
     */
    [[nodiscard]] virtual const std::string& contents() const = 0;

    /**
     * @brief Returns a displayable path or identifier of the source
     *
     * @return Display path or identifier
     */
    [[nodiscard]] virtual std::string path() const = 0;

    /**
     * @brief Returns the total size (in characters) of the source
     *
     * @return Size of the source in characters
     */
    [[nodiscard]] virtual size_t size() const = 0;
};

/**
 * @brief A `Source` implementation that reads from an in-memory string
 */
class StringSource : public Source {
public:
    /**
     * @brief Creates a string source with an optional display path
     *
     * @param contents Source contents held in memory
     * @param display_path Optional display identifier for diagnostics output
     */
    explicit StringSource(std::string contents, std::string display_path = "<memory>");

    /**
     * @brief Maps (row, column) to a `Location` within the string
     *
     * @param row 0-based line number
     * @param column 0-based column number
     *
     * @return Location corresponding to the given coordinates
     */
    [[nodiscard]] Location from_coords(size_t row, size_t column) const override;

    /**
     * @brief Maps an absolute index to a `Location` within the string
     *
     * @param index 0-based absolute character index
     *
     * @return Location corresponding to the given index
     */
    [[nodiscard]] Location from_index(size_t index) const override;

    /**
     * @brief Extracts a substring delimited by two locations
     *
     * @param start Inclusive start location
     * @param end Exclusive end location
     *
     * @return Substring between @p start and @p end
     */
    [[nodiscard]] std::string substr(const Location& start, const Location& end) const override;

    /**
     * @brief Returns the contents of the line containing the given location
     *
     * @param location A location within the desired line
     *
     * @return The entire line contents without a trailing newline
     */
    [[nodiscard]] std::string line(const Location& location) const override;

    /**
     * @brief Returns the contents of the specified line number
     *
     * @param line_number 0-based line number
     *
     * @return The entire line contents without a trailing newline
     */
    [[nodiscard]] std::string line(size_t line_number) const override;

    /**
     * @brief Returns the total number of lines in the string
     *
     * @return Line count
     */
    [[nodiscard]] size_t line_count() const override;

    /**
     * @brief Returns the entire contents of the source
     *
     * @return Full source contents
     */
    [[nodiscard]] const std::string& contents() const override;

    /**
     * @brief Returns a displayable path or identifier of the source
     *
     * @return Display path or identifier
     */
    [[nodiscard]] std::string path() const override;

    /**
     * @brief Returns the total size (in characters) of the source
     *
     * @return Size in characters
     */
    [[nodiscard]] size_t size() const override;

private:
    std::vector<size_t> _line_starts;
    std::string _display_path;
    std::string _contents;
};

/**
 * @brief A `Source` implementation that reads from a file on disk
 */
class FileSource final : public StringSource {
public:
    /**
     * @brief Creates a file source from a filesystem path
     *
     * @param path Path to the file on disk (absolute or relative)
     * @param working_path Optional path to make the path relative
     */
    explicit FileSource(const std::filesystem::path& path, const std::filesystem::path& working_path = std::filesystem::current_path());

    /**
     * @brief Equality compares path
     *
     * @param lhs Left-hand file source
     * @param rhs Right-hand file source
     *
     * @return True if paths are equal
     */
    friend bool operator==(const FileSource& lhs, const FileSource& rhs) { return lhs.path() == rhs.path(); }

    /**
     * @brief Inequality based on `operator==`
     *
     * @param lhs Left-hand file source
     * @param rhs Right-hand file source
     *
     * @return True if the paths differ
     */
    friend bool operator!=(const FileSource& lhs, const FileSource& rhs) { return !(lhs == rhs); }

private:
    [[nodiscard]] static std::string _read_contents(const std::filesystem::path& path);
};

/**
 * @brief Creates a source from an in-memory string, which is a shortcut for a shared `StringSource`
 *
 * @param contents Source contents held in memory
 * @param display_path Optional display identifier for diagnostics output
 *
 * @return Shared pointer to the source, which can be used for a `Span`
 */
[[nodiscard]] std::shared_ptr<Source> make_source(std::string contents, std::string display_path = "<memory>");

/**
 * @brief Reads a source from a file on disk, which is a shortcut for a shared `FileSource`
 *
 * @param path Path to the file on disk (absolute or relative)
 * @param working_path Optional path to make the path relative
 *
 * @return Shared pointer to the source, which can be used for a `Span`
 * @throws std::exception If the file can't be read
 */
[[nodiscard]] std::shared_ptr<Source> load_source(
    const std::filesystem::path& path,
    const std::filesystem::path& working_path = std::filesystem::current_path());
} // namespace pretty_diagnostics

/**
 * @brief Streams a readable description of a `Location`
 *
 * @param os Output stream to write to
 * @param location Location to format
 *
 * @return Reference to @p os
 */
std::ostream& operator<<(std::ostream& os, const pretty_diagnostics::Location& location);

/**
 * @brief Streams a readable description of a `StringSource`
 *
 * @param os Output stream to write to
 * @param source Source to describe
 *
 * @return Reference to @p os.
 */
std::ostream& operator<<(std::ostream& os, const pretty_diagnostics::StringSource& source);

/**
 * @brief Streams a readable description of a `FileSource`
 *
 * @param os Output stream to write to
 * @param source Source to describe
 *
 * @return Reference to @p os.
 */
std::ostream& operator<<(std::ostream& os, const pretty_diagnostics::FileSource& source);

/**
 * @brief Streams a readable description of a `Source`
 *
 * @param os Output stream to write to
 * @param source Source to describe
 *
 * @return Reference to @p os
 */
std::ostream& operator<<(std::ostream& os, const pretty_diagnostics::Source& source);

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

namespace pretty_diagnostics {
/**
 * @brief Represents a contiguous region within a `Source`
 *
 * A span is defined by start and end `Location`s and can be constructed from
 * coordinates or linear indices. Spans are comparable by their start location
 */
class Span {
public:
    /**
     * @brief Constructs a span from explicit start and end locations within the same source
     *
     * @param source Backing source shared pointer
     * @param start Start location (inclusive)
     * @param end End location (exclusive)
     */
    Span(const std::shared_ptr<Source>& source, const Location& start, const Location& end);

    /**
     * @brief Constructs a span from row/column coordinates
     *
     * @param source Backing source shared pointer
     * @param start_row 0-based start line number
     * @param start_column 0-based start column number
     * @param end_row 0-based end line number
     * @param end_column 0-based end column number
     */
    Span(const std::shared_ptr<Source>& source, size_t start_row, size_t start_column, size_t end_row, size_t end_column);

    /**
     * @brief Constructs a span from 0-based character indices into the source content
     *
     * @param source Backing source shared pointer
     * @param start_index 0-based start index (inclusive)
     * @param end_index 0-based end index (exclusive)
     */
    Span(const std::shared_ptr<Source>& source, size_t start_index, size_t end_index);

    /**
     * @brief Orders spans by their start location
     *
     * @param lhs Left-hand span
     * @param rhs Right-hand span
     *
     * @return True if @p lhs starts before @p rhs
     */
    friend bool operator<(const Span& lhs, const Span& rhs) { return lhs._start < rhs._start; }

    /**
     * @brief Less-than-or-equal comparison derived from `>=`
     *
     * @param lhs Left-hand span
     * @param rhs Right-hand span
     *
     * @return True if @p lhs is not greater than @p rhs
     */
    friend bool operator<=(const Span& lhs, const Span& rhs) { return rhs >= lhs; }

    /**
     * @brief Greater-than comparison derived from `<`
     *
     * @param lhs Left-hand span
     * @param rhs Right-hand span
     *
     * @return True if @p lhs starts after @p rhs
     */
    friend bool operator>(const Span& lhs, const Span& rhs) { return rhs < lhs; }

    /**
     * @brief Greater-than-or-equal comparison derived from `<`
     *
     * @param lhs Left-hand span
     * @param rhs Right-hand span
     *
     * @return True if @p lhs is not less than @p rhs
     */
    friend bool operator>=(const Span& lhs, const Span& rhs) { return !(lhs < rhs); }

    /**
     * @brief Equality compares source, start and end
     *
     * @param lhs Left-hand span
     * @param rhs Right-hand span
     *
     * @return True if both spans refer to the same source and coordinates
     */
    friend bool operator==(const Span& lhs, const Span& rhs) {
        return lhs._source == rhs._source && lhs._start == rhs._start && lhs._end == rhs._end;
    }

    /**
     * @brief Inequality based on `==`
     *
     * @param lhs Left-hand span
     * @param rhs Right-hand span
     *
     * @return True if the spans differ
     */
    friend bool operator!=(const Span& lhs, const Span& rhs) { return !(lhs == rhs); }

    /**
     * @brief Combines this span with another span into a single continuous span
     *
     * The resulting span starts at the earliest start location of the two
     * spans and ends at the latest end location of the two spans.
     *
     * @param other The span to combine with
     *
     * @return A new span that encompasses both spans
     * @throws std::exception If the spans belong to different sources
     */
    [[nodiscard]] Span join(const Span& other) const;

    /**
     * @brief Returns true if this span intersects the other span
     *
     * Spans that only touch each other or belong to different sources don't intersect. An empty span only intersects a
     * span that continues on both sides of it.
     *
     * @param other Other span to test against
     *
     * @return True if the spans overlap; otherwise false
     */
    [[nodiscard]] bool intersects(const Span& other) const;

    /**
     * @brief Returns whether the character at the given index is covered by this span
     *
     * @param index 0-based index into the source content
     *
     * @return True if the index is inside the span, which is never the case for an empty one
     */
    [[nodiscard]] bool contains(size_t index) const;

    /**
     * @brief Extracts the substring of the source covered by this span
     *
     * @return The substring of the backing source covered by this span
     */
    [[nodiscard]] std::string substr() const;

    /**
     * @brief Returns the number of characters covered by this span
     *
     * @return Span width in characters
     */
    [[nodiscard]] size_t width() const;

    /**
     * @brief Returns the 0-based line number of the span's start
     *
     * @return 0-based start line number
     */
    [[nodiscard]] size_t line() const;

    /**
     * @brief Returns the backing source of this span
     *
     * @return Shared pointer to the backing source
     */
    [[nodiscard]] const std::shared_ptr<Source>& source() const { return _source; }

    /**
     * @brief Returns the starting location of the span
     *
     * @return Start location (inclusive)
     */
    [[nodiscard]] Location start() const { return _start; }

    /**
     * @brief Returns the end location of the span
     *
     * @return End location (exclusive)
     */
    [[nodiscard]] Location end() const { return _end; }

private:
    std::shared_ptr<Source> _source;
    Location _start, _end;
};

/**
 * @brief Value that belongs to a place in the source, like a name and where it's used
 *
 * It's formatted like the value itself.
 *
 * @tparam Type Type of the value
 */
template <typename Type>
struct Spanned {
    Type value;
    Span span;
};
} // namespace pretty_diagnostics

template <std::formattable<char> Type>
struct std::formatter<pretty_diagnostics::Spanned<Type>> : std::formatter<Type> {
    auto format(const pretty_diagnostics::Spanned<Type>& spanned, auto& context) const {
        return std::formatter<Type>::format(spanned.value, context);
    }
};

/**
 * @brief Streams a human-readable representation of a span for debugging
 *
 * @param os Output stream to write to
 * @param span Span to format
 *
 * @return Reference to @p os
 */
std::ostream& operator<<(std::ostream& os, const pretty_diagnostics::Span& span);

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

namespace pretty_diagnostics {
/**
 * @brief Represents a short textual annotation attached to a `Span` in a source
 *
 * Labels are ordered by their underlying `Span` to support stable grouping
 * and rendering of diagnostics
 */
class Label {
public:
    /**
     * @brief Constructs a label with a human-readable message and the span it refers to
     *
     * @param text Short message to display next to the span in the rendered output
     * @param span Source span this label highlights
     */
    Label(std::string text, Span span);

    /**
     * @brief Orders labels by the start, then the end of their span and finally by their text
     *
     * Only labels that are equal in all of them are equivalent, so a set can contain several labels that
     * start at the same location
     *
     * @param lhs Left-hand label
     * @param rhs Right-hand label
     *
     * @return True if @p lhs is ordered before @p rhs
     */
    friend bool operator<(const Label& lhs, const Label& rhs) {
        if (lhs._span.start() != rhs._span.start()) {
            return lhs._span.start() < rhs._span.start();
        }

        if (lhs._span.end() != rhs._span.end()) {
            return lhs._span.end() < rhs._span.end();
        }

        return lhs._text < rhs._text;
    }

    /**
     * @brief Less-than-or-equal comparison derived from `>=`
     *
     * @param lhs Left-hand label
     * @param rhs Right-hand label
     *
     * @return True if @p lhs is not greater than @p rhs
     */
    friend bool operator<=(const Label& lhs, const Label& rhs) { return rhs >= lhs; }

    /**
     * @brief Greater-than comparison derived from `<`
     *
     * @param lhs Left-hand label
     * @param rhs Right-hand label
     *
     * @return True if @p lhs is ordered after @p rhs
     */
    friend bool operator>(const Label& lhs, const Label& rhs) { return rhs < lhs; }

    /**
     * @brief Greater-than-or-equal comparison derived from `<`
     *
     * @param lhs Left-hand label
     * @param rhs Right-hand label
     *
     * @return True if @p lhs is not less than @p rhs
     */
    friend bool operator>=(const Label& lhs, const Label& rhs) { return !(lhs < rhs); }

    /**
     * @brief Returns the label text
     *
     * @return Human-readable message associated with this label
     */
    [[nodiscard]] const std::string& text() const { return _text; }

    /**
     * @brief Returns the span associated with this label
     *
     * @return Span this label highlights
     */
    [[nodiscard]] const Span& span() const { return _span; }

private:
    std::string _text;
    Span _span;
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

namespace pretty_diagnostics {
/**
 * @brief Interface implemented by renderers that turn reports into output (e.g., text)
 *
 * A renderer isn't bound to a report, so it can be used for any number of them
 */
class IReportRenderer {
public:
    virtual ~IReportRenderer() = default;

    /**
     * @brief Renders an entire report
     *
     * @param report Report to be rendered
     * @param stream Output stream to write to
     */
    virtual void render(const Report& report, std::ostream& stream) = 0;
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

namespace pretty_diagnostics {

/**
 * @brief A label together with the position at which it is drawn
 *
 * Columns are counted from the left edge of the snippet, so they include the space for the lanes.
 * A lane is a column in front of the source code, in which the line of a label over several lines runs down.
 *
 * In contrast to the span of the label, this is the position on the screen and not in the source. Thus the last line
 * and column are inclusive, and a newline at the end of the span doesn't count as another line.
 */
struct PlacedLabel {
    Label label;
    size_t first_line, last_line;
    size_t first_column, last_column;
    size_t lane_column;
    color::Style style = {};

    /**
     * @brief Returns whether the label starts and ends on different lines
     *
     * @return True if the label needs a lane
     */
    [[nodiscard]] bool is_multi_line() const { return first_line != last_line; }

    /**
     * @brief Returns the column at which the connector begins, the horizontal line that leads to the text
     *
     * @return Column of the lane for a label over several lines, otherwise its first column
     */
    [[nodiscard]] size_t connector_column() const { return is_multi_line() ? lane_column : first_column; }
};

/**
 * @brief All placed labels of a file group and the width of the lanes in front of its source code
 */
struct LabelLayout {
    std::vector<PlacedLabel> labels;
    size_t lanes_width = 0;

    /**
     * @brief Returns all lines on which at least one label starts or ends
     *
     * @return Ordered 0-based line numbers
     */
    [[nodiscard]] std::set<size_t> labeled_lines() const;
};

/**
 * @brief A plain-text renderer for diagnostic `Report`s
 *
 * Produces a clean, human-friendly multi-line output similar to compilers, where the left side names the parts:
 *
 * @code{.unparsed}
 * header     ╶─┤ error[E1337]: Displaying a brief summary of what happened
 * file group ╶─┤    ╭╴resources/example╶─
 * spacer     ╶─┤    ·
 * line group ╶┬┤  1 │ #include <stdio.h>
 * w. labels   ╰┤    ·           ╰─────┴─▶ Relevant include to enable the usage of printf
 * context    ╶┬┤  2 │
 *             ╰┤  3 │ int main() {
 * line group ╶┬┤  4 │     printf("Hello World!\n");
 * w. labels   ││    ·     │    │ ╰──────────────┴─▶ This is the string that is getting printed to
 *             ││    ·     │    │                    the console
 *             ╰┤    ·     ╰────┴─▶ And this is the function that actually makes the magic happen
 * context    ╶─┤  5 │     return 0;
 * spacer     ╶─┤    ·
 * note       ╶┬┤    │ Note: This example showcases every little detail of the library, also with
 *             ╰┤    │       the capability of line wrapping.
 * help       ╶─┤    │ Help: Visit https://github.com/Excse/pretty_diagnostics for more help.
 * bottom     ╶─┤    ╯
 * @endcode
 *
 * A report can have several notes and helps. Without any of them and without labels, it's only the header.
 */
class TextRenderer final : public IReportRenderer {
public:
    /**
     * @brief Creates a renderer, which can be used for any number of reports
     *
     * @param config Optional configuration for the renderer
     */
    explicit TextRenderer(Config config = {});

    /**
     * @brief Renders an entire report to the stream
     *
     * @param report Report to be rendered
     * @param stream Output stream to write to
     */
    void render(const Report& report, std::ostream& stream) override;

    /**
     * @brief Prints the wrapped text into lines no longer than `max_width` characters and adds a prefix to
     *        wrapped lines
     *
     * @param text Text to wrap
     * @param wrapped_prefix The prefix for wrapped lines
     * @param max_width Maximum line width
     * @param stream  Output stream to write to
     * @param style Style of the text, but not of the prefix
     */
    static void render_wrapped_text(const std::string& text, const std::string& wrapped_prefix, size_t max_width, std::ostream& stream,
                                    const color::Style& style = color::NO_STYLE);

    /**
     * @brief Computes the width of the widest line number across groups, plus padding
     *
     * @param groups File groups used for rendering
     * @param padding Extra characters to add to the computed width
     *
     * @return Total width for the line-number column
     */
    [[nodiscard]] static size_t widest_line_number(const Report::FileGroups& groups, size_t padding);

    /**
     * @brief Wraps the given text to lines no longer than `max_width` characters
     *
     * Spaces stay at the end of a line, but they are dropped if they don't fit there anymore.
     *
     * @param text Text to wrap
     * @param max_width Maximum line width
     *
     * @return Wrapped text as a vector of lines
     */
    [[nodiscard]] static std::vector<std::string> wrap_text(const std::string& text, size_t max_width);

private:
    /**
     * @brief Renders a single file group
     *
     * @param file_group File group to render
     * @param layout Layout of the labels in this file group
     * @param line_number_width Width of the column with the line numbers
     * @param max_width Maximum width of a line, or std::nullopt to never wrap
     * @param stream Output stream to write to
     */
    void _render_file_group(const FileGroup& file_group, const LabelLayout& layout, size_t line_number_width,
                            std::optional<size_t> max_width, std::ostream& stream) const;

    /**
     * @brief Creates the layout, which defines at which lines and columns the labels are drawn
     *
     * @param file_group File group with the labels
     *
     * @return Layout with all labels and the width of their lanes
     */
    [[nodiscard]] static LabelLayout _create_layout(const FileGroup& file_group);

    /**
     * @brief Colors the labels of all files in turn, so that they can be told apart
     *
     * @param layouts Layouts of all file groups
     */
    void _color_labels(std::vector<LabelLayout>& layouts) const;

    /**
     * @brief Renders all labels that start or end on the given line
     *
     * @param layout Layout of the labels
     * @param line 0-based line number
     * @param line_number_width Width of the column with the line numbers
     * @param max_width Maximum width of a line, or std::nullopt to never wrap
     * @param stream Output stream to write to
     */
    void _render_labels(const LabelLayout& layout, size_t line, size_t line_number_width,
                        std::optional<size_t> max_width, std::ostream& stream) const;

    /**
     * @brief Returns the name of the severity
     *
     * @param severity Severity to look up
     *
     * @return Configured name of the severity
     */
    [[nodiscard]] const std::string& _name_of(const Severity& severity) const;

    /**
     * @brief Returns the style of the severity
     *
     * @param severity Severity to look up
     *
     * @return Configured style of the severity
     */
    [[nodiscard]] const color::Style& _style_of(const Severity& severity) const;

    /**
     * @brief Computes how much width is left for a text, which is always enough for a few characters
     *
     * @param max_width Maximum width of a line, or std::nullopt to never wrap
     * @param used_width Width that is already used in front of the text
     *
     * @return Maximum width of the text
     */
    [[nodiscard]] static size_t _available_width(std::optional<size_t> max_width, size_t used_width);

private:
    Config _config;
};

/**
 * @brief Prints a report as text, which is a shortcut for the `TextRenderer`
 *
 * Colors are used if the stream is a terminal that supports them, unless `color::set_color_enabled` was used to enable or
 * disable them for the stream.
 *
 * @param report Report to print
 * @param config Optional configuration for the renderer
 * @param stream Output stream to write to (defaults to std::cerr)
 */
void print(const Report& report, Config config = {}, std::ostream& stream = std::cerr);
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

#ifdef __cpp_impl_reflection

#include <meta>

namespace pretty_diagnostics {

/**
 * @brief Severity, code and message of a report, which is created by `bug`, `error`, `warning` and `info`
 */
struct ReportHeader {
    Severity severity;
    const char* code; ///< Error code or identifier, which is empty without one
    const char* message;
};

/**
 * @brief Text of a label, which is created by `label`
 */
struct LabelText {
    const char* text;
};

/**
 * @brief Text of a note, which is created by `note`
 */
struct NoteText {
    const char* text;
};

/**
 * @brief Text of a help, which is created by `help`
 */
struct HelpText {
    const char* text;
};

/**
 * @brief Keeps every text of a report on its line, which is created by `no_wrap`
 */
struct NoWrap { };

/**
 * @brief Describes a bug in the program that creates the report
 *
 * @param code Error code or identifier
 * @param message Message of the report
 *
 * @return Annotation for a struct
 */
consteval ReportHeader bug(const std::string_view code, const std::string_view message) {
    return { Severity::Bug, std::define_static_string(code), std::define_static_string(message) };
}

/**
 * @brief Describes a bug in the program that creates the report, without an error code
 *
 * @param message Message of the report
 *
 * @return Annotation for a struct
 */
consteval ReportHeader bug(const std::string_view message) { 
    return bug("", message); 
}

/**
 * @brief Describes an error
 *
 * @param code Error code or identifier
 * @param message Message of the report
 *
 * @return Annotation for a struct
 */
consteval ReportHeader error(const std::string_view code, const std::string_view message) {
    return { Severity::Error, std::define_static_string(code), std::define_static_string(message) };
}

/**
 * @brief Describes an error, without an error code
 *
 * @param message Message of the report
 *
 * @return Annotation for a struct
 */
consteval ReportHeader error(const std::string_view message) {
    return error("", message);
}

/**
 * @brief Describes a warning
 *
 * @param code Error code or identifier
 * @param message Message of the report
 *
 * @return Annotation for a struct
 */
consteval ReportHeader warning(const std::string_view code, const std::string_view message) {
    return { Severity::Warning, std::define_static_string(code), std::define_static_string(message) };
}

/**
 * @brief Describes a warning, without an error code
 *
 * @param message Message of the report
 *
 * @return Annotation for a struct
 */
consteval ReportHeader warning(const std::string_view message) {
    return warning("", message);
}

/**
 * @brief Describes an informational message
 *
 * @param code Error code or identifier
 * @param message Message of the report
 *
 * @return Annotation for a struct
 */
consteval ReportHeader info(const std::string_view code, const std::string_view message) {
    return { Severity::Info, std::define_static_string(code), std::define_static_string(message) };
}

/**
 * @brief Describes an informational message, without an error code
 *
 * @param message Message of the report
 *
 * @return Annotation for a struct
 */
consteval ReportHeader info(const std::string_view message) {
    return info("", message);
}

/**
 * @brief Adds a label at the annotated member, which must be a `Span`, a `Spanned` or a `std::optional` of them
 *
 * @param text Label message
 *
 * @return Annotation for a member
 */
consteval LabelText label(const std::string_view text) {
    return { std::define_static_string(text) };
}

/**
 * @brief Adds a note, where a report can have several of them
 *
 * @param text Note text
 *
 * @return Annotation for a struct
 */
consteval NoteText note(const std::string_view text) {
    return { std::define_static_string(text) };
}

/**
 * @brief Adds a help, where a report can have several of them
 *
 * @param text Help text
 *
 * @return Annotation for a struct
 */
consteval HelpText help(const std::string_view text) {
    return { std::define_static_string(text) };
}

/**
 * @brief Keeps every text of the report on its line, no matter how long it is
 *
 * This is meant for texts that are copied, like a command, as the `TextRenderer` would otherwise break them apart.
 *
 * @return Annotation for a struct
 */
consteval NoWrap no_wrap() {
    return { };
}

/**
 * @brief Returns a pointer to the value of a member, which always exists for a type that isn't a `std::optional`
 *
 * @tparam Type Type of the member
 * @param value Value of the member
 *
 * @return Pointer to @p value, which is never null
 */
template <typename Type>
const Type* value_of(const Type& value) {
    return &value;
}

/**
 * @brief Returns a pointer to the value inside of a `std::optional`
 *
 * @tparam Type Type of the value inside of the `std::optional`
 * @param value Value of the member
 *
 * @return Pointer to the contained value, or null if @p value is empty
 */
template <typename Type>
const Type* value_of(const std::optional<Type>& value) {
    return value.has_value() ? &*value : nullptr;
}

/**
 * @brief Returns the span itself, so that a label can treat a `Span` and a `Spanned` the same way
 *
 * @param span The span
 *
 * @return Reference to @p span
 */
inline const Span& span_of(const Span& span) {
    return span;
}

/**
 * @brief Returns the span of a `Spanned`
 *
 * @tparam Type Type of the value that belongs to the span
 * @param spanned Value together with its span
 *
 * @return Reference to the span of @p spanned
 */
template <typename Type>
const Span& span_of(const Spanned<Type>& spanned) {
    return spanned.span;
}

/**
 * @brief Type of the value of a member, which is the contained type for a `std::optional`
 *
 * @tparam Type Type of the member
 */
template <typename Type>
using ValueType = std::remove_cvref_t<decltype(*value_of(std::declval<const Type&>()))>;

/**
 * @brief True if the value of a member can be used in a text, as its type has a `std::formatter`
 *
 * @tparam Type Type of the member
 */
template <typename Type>
constexpr bool IS_FORMATTABLE = std::formattable<ValueType<Type>, char>;

/**
 * @brief True if a member can have a label, as it's a `Span`, a `Spanned` or a `std::optional` of them
 *
 * @tparam Type Type of the member
 */
template <typename Type>
constexpr bool HAS_SPAN = requires(const ValueType<Type>& value) { span_of(value); };

/**
 * @brief True if a member may not have a value, as it's a `std::optional`
 *
 * @tparam Type Type of the member
 */
template <typename Type>
constexpr bool CAN_BE_EMPTY = !std::is_same_v<ValueType<Type>, std::remove_cvref_t<Type>>;

/**
 * @brief Part of a text, which is a literal that is followed by the value of a member
 */
struct TextPart {
    const char* literal;
    const char* format;
    std::meta::info member;
};

/**
 * @brief Checks a trait for the type of a member
 *
 * @param member Reflection of the member
 * @param trait Reflection of the trait, which is `IS_FORMATTABLE`, `HAS_SPAN` or `CAN_BE_EMPTY`
 *
 * @return Value of the trait for the type of @p member
 */
consteval bool has_trait(const std::meta::info member, const std::meta::info trait) {
    return extract<bool>(substitute(trait, { type_of(member) }));
}

/**
 * @brief Returns the non-static data members of a struct, including private ones but not those of its base classes
 *
 * @param type Reflection of the struct
 *
 * @return Reflections of the members in the order of their declaration
 */
consteval std::vector<std::meta::info> members_of(const std::meta::info type) {
    return nonstatic_data_members_of(type, std::meta::access_context::unchecked());
}

/**
 * @brief Returns the annotation of a struct or a member that has the given type
 *
 * @tparam Annotation Type of the annotation, like `ReportHeader` or `LabelText`
 * @param item Reflection of the struct or the member
 *
 * @return The annotation, or `std::nullopt` if there is none
 *
 * @throws std::meta::exception If there are several annotations of this type
 */
template <typename Annotation>
consteval std::optional<Annotation> annotation_of(const std::meta::info item) {
    const auto annotations = annotations_of_with_type(item, ^^Annotation);
    if (annotations.empty()) { 
        return std::nullopt;
    }

    if (annotations.size() > 1) {
        throw std::meta::exception("There can only be one " + std::string(identifier_of(^^Annotation)) + " for '" + std::string(identifier_of(item)) + "'", item);
    }

    return std::meta::extract<Annotation>(annotations.front());
}

/**
 * @brief Finds the member that is used in a text by its name
 *
 * @param name Name of the member, which is the part between the braces
 * @param type Reflection of the struct
 *
 * @return Reflection of the member
 *
 * @throws std::meta::exception If there is no member with this name, or if its type has no `std::formatter`
 */
consteval std::meta::info find_member(const std::string& name, const std::meta::info type) {
    for (const auto member : members_of(type)) {
        if (!has_identifier(member) || identifier_of(member) != name) { 
            continue;
        }

        if (!has_trait(member, ^^IS_FORMATTABLE)) {
            throw std::meta::exception("The member '" + name + "' can't be used in a text, as its type has no std::formatter", member);
        }

        return member;
    }

    throw std::meta::exception("'{" + name + "}' is used, but there is no member with this name", type);
}

/**
 * @brief Checks a format for the value of a member, which only compiles if the format is correct
 *
 * The format is copied for the same reason as the text in `parse_text`.
 *
 * @tparam Type Type of the member
 * @param format Format of the value, like `{:#04x}`
 *
 * @return Always true
 */
template <typename Type>
consteval bool check_format(const char* format) {
    const std::string copy(std::from_range, std::string_view(format));
    [[maybe_unused]] const std::format_string<const ValueType<Type>&> checked(copy);
    return true;
}

/**
 * @brief True if the value of a member can be formatted with the format
 *
 * @tparam Type Type of the member
 * @tparam Format Format of the value, like `{:#04x}`
 */
template <typename Type, const char* Format>
constexpr bool IS_VALID_FORMAT = requires { typename std::bool_constant<check_format<Type>(Format)>; };

/**
 * @brief Splits a text into its literals and the members that are used between them
 *
 * A member is used with `{name}`, or with `{name:spec}` to format its value like `std::format` does with `{:spec}`. `{{`
 * and `}}` are a single brace in the literal.
 *
 * The text is copied into a `std::string` first, as GCC can't evaluate most functions of a `std::string_view` at compile
 * time if the undefined behavior sanitizer is used.
 *
 * @param text Text of the annotation
 * @param type Reflection of the struct whose members are used
 *
 * @return Parts of the text, where only the last one has no member
 *
 * @throws std::meta::exception If a brace has no counterpart, or if a member or its format can't be used
 */
consteval std::vector<TextPart> parse_text(const std::string_view text, const std::meta::info type) {
    std::vector<TextPart> parts;
    std::string literal;

    const std::string copy(std::from_range, text);

    size_t index = 0;
    while (index < copy.size()) {
        const auto current = copy[index];
        const auto is_brace = current == '{' || current == '}';
        const auto is_doubled = index + 1 < copy.size() && copy[index + 1] == current;

        if (!is_brace || is_doubled) {
            literal += current;
            index += is_brace ? 2 : 1;
            continue;
        }

        if (current == '}') {
            throw std::meta::exception("A '}' is never opened, use '}}' to print a brace", type);
        }

        const auto end = copy.find('}', index);
        if (end == std::string::npos) {
            throw std::meta::exception("A '{' is never closed, use '{{' to print a brace", type);
        }

        const auto field = copy.substr(index + 1, end - index - 1);
        const auto name_size = std::min(field.find(':'), field.size());
        const auto member = find_member(field.substr(0, name_size), type);

        const auto* format = std::define_static_string("{" + field.substr(name_size) + "}");
        if (!extract<bool>(substitute(^^IS_VALID_FORMAT, { type_of(member), std::meta::reflect_constant(format) }))) {
            throw std::meta::exception("The format of '{" + field + "}' is wrong for the type of this member", member);
        }

        parts.push_back({ std::define_static_string(literal), format, member });
        literal.clear();

        index = end + 1;
    }

    parts.push_back({ std::define_static_string(literal), nullptr, std::meta::info() });
    return parts;
}

/**
 * @brief Checks that a report can be created from the annotations of a struct
 *
 * The exception isn't caught by `create_report`, so the compiler prints its message, which names the mistake.
 *
 * @param type Reflection of the struct, which must have a `ReportHeader`
 *
 * @throws std::meta::exception If there are several headers or labels, if an annotation is at the wrong place, or if its text is wrong
 */
consteval void check_annotations(const std::meta::info type) {
    const auto header = *annotation_of<ReportHeader>(type);
    parse_text(header.code, type);

    for (const auto& part : parse_text(header.message, type)) {
        if (part.member != std::meta::info() && has_trait(part.member, ^^CAN_BE_EMPTY)) {
            const auto name = std::string(identifier_of(part.member));
            throw std::meta::exception("The member '" + name + "' can be empty, so it can't be used in the message", type);
        }
    }

    for (const auto note : annotations_of_with_type(type, ^^NoteText)) {
        parse_text(std::meta::extract<NoteText>(note).text, type);
    }

    for (const auto help : annotations_of_with_type(type, ^^HelpText)) {
        parse_text(std::meta::extract<HelpText>(help).text, type);
    }

    // Only checks that there is at most one
    annotation_of<NoWrap>(type);

    if (annotation_of<LabelText>(type)) {
        throw std::meta::exception("A label belongs to a member, as it needs a Span", type);
    }

    for (const auto member : members_of(type)) {
        const auto has_annotation = [&](const std::meta::info annotation) {
            return !annotations_of_with_type(member, annotation).empty();
        };

        if (has_annotation(^^ReportHeader) || has_annotation(^^NoteText) || has_annotation(^^HelpText) || has_annotation(^^NoWrap)) {
            throw std::meta::exception("Only a label belongs to a member, the other annotations belong to the struct", member);
        }

        const auto label = annotation_of<LabelText>(member);
        if (!label) { 
            continue;
        }

        if (!has_trait(member, ^^HAS_SPAN)) {
            throw std::meta::exception("The label of '" + std::string(identifier_of(member)) + "' needs a Span, a Spanned or a std::optional of them", member);
        }

        parse_text(label->text, type);
    }
}

/**
 * @brief Parts of a text as an array that `fill_text` can iterate over at compile time
 *
 * This isn't a `std::define_static_array`, as GCC fails to compile it for more than one text.
 *
 * @tparam Text Text of the annotation
 * @tparam Type Reflection of the struct whose members are used
 */
template <const char* Text, std::meta::info Type>
constexpr auto TEXT_PARTS = [] consteval {
    std::array<TextPart, parse_text(Text, Type).size()> parts;
    std::ranges::copy(parse_text(Text, Type), parts.begin());
    return parts;
}();

/**
 * @brief Replaces every `{name}` and `{name:spec}` in a text with the formatted value of the member
 *
 * The formats are already checked by `parse_text`, so `std::vformat` can't throw because of a wrong one.
 *
 * @tparam Text Text of the annotation
 * @tparam Type Type of the struct
 * @param values Struct with the values of the members
 *
 * @return The filled text, or `std::nullopt` if it uses a member that is empty
 */
template <const char* Text, typename Type>
std::optional<std::string> fill_text(const Type& values) {
    std::string result;

    template for (constexpr auto part : TEXT_PARTS<Text, ^^Type>) {
        constexpr auto literal = part.literal;
        result += literal;

        if constexpr (part.member != std::meta::info()) {
            const auto* value = value_of(values.[:part.member:]);
            if (!value) { 
                return std::nullopt;
            }

            constexpr auto format = part.format;
            result += std::vformat(format, std::make_format_args(*value));
        }
    }

    return result;
}

/**
 * @brief Returns the filled texts of all notes or helps
 *
 * @tparam Annotation Type of the annotation, which is `NoteText` or `HelpText`
 * @tparam Type Type of the struct
 * @param values Struct with the values of the members
 *
 * @return The filled texts in the order of the annotations, without those that use a member that is empty
 */
template <typename Annotation, typename Type>
std::vector<std::string> annotation_texts(const Type& values) {
    std::vector<std::string> texts;

    template for (constexpr auto item : std::define_static_array(annotations_of_with_type(^^Type, ^^Annotation))) {
        constexpr auto annotation = std::meta::extract<Annotation>(item);

        if (auto text = fill_text<annotation.text>(values)) {
            texts.push_back(std::move(*text));
        }
    }

    return texts;
}

/**
 * @brief Type that describes a report with the annotation `bug`, `error`, `warning` or `info`
 *
 * @tparam Type Type to check
 */
template <typename Type>
concept AnnotatedReport = std::is_class_v<Type> && !annotations_of_with_type(^^Type, ^^ReportHeader).empty();

/**
 * @brief Creates the report that is described by the annotations of a struct
 *
 * A code, a label, a note or a help is left out if its text uses a `std::optional` that is empty. The same applies to the
 * label of such a member.
 *
 * A mistake in the annotations, like the name of a member that doesn't exist, is reported by the compiler.
 *
 * @tparam Type Type of the struct, which must have the annotation `bug`, `error`, `warning` or `info`
 * @param values Struct with the values that are used in the texts and the spans of the labels
 *
 * @return The constructed report
 */
template <AnnotatedReport Type>
[[nodiscard]] Report create_report(const Type& values) {
    consteval { check_annotations(^^Type); }

    constexpr auto header = *annotation_of<ReportHeader>(^^Type);

    Report::Builder builder;
    builder
        .severity(header.severity)
        .message(*fill_text<header.message>(values));

    if constexpr (*header.code != '\0') {
        if (auto code = fill_text<header.code>(values)) {
            builder.code(std::move(*code));
        }
    }

    if constexpr (annotation_of<NoWrap>(^^Type).has_value()) {
        builder.no_wrap();
    }

    for (auto& note : annotation_texts<NoteText>(values)) {
        builder.note(std::move(note));
    }

    for (auto& help : annotation_texts<HelpText>(values)) {
        builder.help(std::move(help));
    }

    template for (constexpr auto member : std::define_static_array(members_of(^^Type))) {
        constexpr auto label = annotation_of<LabelText>(member);

        if constexpr (label.has_value()) {
            const auto* value = value_of(values.[:member:]);
            auto text = fill_text<label->text>(values);

            if (value && text) { 
                builder.label(std::move(*text), span_of(*value));
            }
        }
    }

    return builder.build();
}

/**
 * @brief Creates the report that is described by the annotations of a struct and prints it as text
 *
 * @tparam Type Type of the struct, which must have the annotation `bug`, `error`, `warning` or `info`
 * @param values Struct with the values that are used in the texts and the spans of the labels
 * @param config Optional configuration for the renderer
 * @param stream Output stream to write to (defaults to std::cerr)
 */
template <AnnotatedReport Type>
void print(const Type& values, Config config = {}, std::ostream& stream = std::cerr) {
    print(create_report(values), std::move(config), stream);
}
} // namespace pretty_diagnostics

#else

/*
 * Without reflection, a report can't be created from annotations. The functions are still declared, so that tools which
 * don't support reflection yet (e.g. clang-tidy) can read the code that uses them.
 */
namespace pretty_diagnostics {
template <typename Type>
concept AnnotatedReport = std::is_class_v<Type>;

template <AnnotatedReport Type>
[[nodiscard]] Report create_report(const Type& values);

template <AnnotatedReport Type>
void print(const Type& values, Config config = {}, std::ostream& stream = std::cerr);
} // namespace pretty_diagnostics

#endif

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

#include <cstddef>
#include <ostream>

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

#include <cstddef>
#include <functional>
#include <iostream>
#include <map>
#include <optional>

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
    using Filter = std::function<std::optional<Severity>(const Report&)>;

public:
    /**
     * @brief Creates a sink without any reports
     *
     * @param renderer Renderer for all reports, which has to outlive the sink
     * @param stream Output stream to write to, which has to outlive the sink (defaults to std::cerr)
     */
    explicit DiagnosticSink(IReportRenderer& renderer, std::ostream& stream = std::cerr);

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
    IReportRenderer& _renderer;
    std::ostream& _stream;
    Filter _filter;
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

#ifdef PRETTY_DIAGNOSTICS_IMPLEMENTATION

#include <iostream>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

using namespace pretty_diagnostics::color;
using namespace pretty_diagnostics;

constexpr long COLOR_UNSET = 0;
constexpr long COLOR_ENABLED = 1;
constexpr long COLOR_DISABLED = 2;

std::ostream& color::operator<<(std::ostream& os, Code code) {
    if (is_color_enabled(os)) {
        os << "\033[" << static_cast<int>(code) << "m";
    }
    return os;
}

std::ostream& color::operator<<(std::ostream& os, const StyledText& text) {
    for (const auto code : text.style) {
        os << code;
    }

    os << text.text;

    if (!text.style.empty()) {
        os << Code::Reset;
    }

    return os;
}

StyledText color::style(const std::string_view text, const Style& codes) {
    return StyledText { codes, text };
}

int color::color_enabled_index() {
    static int COLOR_INDEX = std::ios_base::xalloc();
    return COLOR_INDEX;
}

void color::set_color_enabled(std::ostream& os, const bool enabled) {
    os.iword(color_enabled_index()) = enabled ? COLOR_ENABLED : COLOR_DISABLED;
}

bool color::is_color_enabled(std::ostream& os) {
    return os.iword(color_enabled_index()) == COLOR_ENABLED;
}

bool color::should_use_color(std::ostream& os) {
    return os.iword(color_enabled_index()) == COLOR_UNSET ? is_colorable(os) : is_color_enabled(os);
}

bool color::is_colorable(const std::ostream& os) {
#ifdef _WIN32
    HANDLE handle = nullptr;

    if (&os == &std::cout) {
        handle = GetStdHandle(STD_OUTPUT_HANDLE);
    } else if (&os == &std::cerr) {
        handle = GetStdHandle(STD_ERROR_HANDLE);
    } else {
        return false;
    }

    if (handle == INVALID_HANDLE_VALUE) {
        return false;
    }

    DWORD mode = 0;
    if (!GetConsoleMode(handle, &mode)) {
        return false;
    }

    mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(handle, mode);
    return true;
#else
    if (&os == &std::cout) {
        return ::isatty(STDOUT_FILENO);
    }
    if (&os == &std::cerr) {
        return ::isatty(STDERR_FILENO);
    }
    return false;
#endif
}

void color::auto_enable_color(std::ostream& os) {
    set_color_enabled(os, is_colorable(os));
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

using namespace pretty_diagnostics::color;
using namespace pretty_diagnostics;

GlyphSet Glyphs::Unicode() {
    return {
        .corner_top_left = "╭",
        .corner_bottom_right = "╯",
        .tee_right = "├",
        .tee_left = "┤",
        .cross = "┼",
        .cap_left = "╴",
        .cap_right = "╶─",
        .line_vertical = "│",
        .line_horizontal = "─",
        .corner_bottom_left = "╰",
        .tee_up = "┴",
        .filler = "·",
        .arrow_right = "▶",
    };
}

GlyphSet Glyphs::Ascii() {
    return {
        .corner_top_left = "+",
        .corner_bottom_right = "+",
        .tee_right = "+",
        .tee_left = "+",
        .cross = "+",
        .cap_left = "-",
        .cap_right = "--",
        .line_vertical = "|",
        .line_horizontal = "~",
        .corner_bottom_left = "^",
        .tee_up = "^",
        .filler = ".",
        .arrow_right = ">",
    };
}

ColorSet Colors::Default() {
    return {
        .bug = { Code::FgMagenta },
        .error = { Code::FgRed },
        .warning = { Code::FgYellow },
        .info = { Code::FgBlue },
        .unknown = { Code::FgWhite },
        .labels = {
            { Code::FgGreen },
            { Code::FgMagenta },
            { Code::FgBlue },
            { Code::FgYellow },
            { Code::FgRed },
        },
    };
}

NameSet Names::Default() {
    return {
        .bug = "bug",
        .error = "error",
        .warning = "warning",
        .info = "info",
        .unknown = "unknown",
    };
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

#include <iomanip>
#include <string>
#include <string_view>

namespace pretty_diagnostics {

/**
 * @brief Escapes control characters and quotes in a string for safe display.
 *        For example, converts newlines to "\\n" and tabs to "\\t"
 *
 * @param input Input string view to escape
 *
 * @return A newly allocated escaped string suitable for diagnostics output
 */
std::string escape_string(std::string_view input);

/**
 * @brief Returns the maximum of a single value.
 *
 * @tparam T Type of the value (supports <)
 * @param first The value
 * @return The value itself
 */
template <typename T>
T max(T first) {
    return first;
}

/**
 * @brief Returns the maximum of multiple values.
 *
 * @tparam T Type of the first argument (supports <)
 * @tparam Ts Types of remaining arguments
 * @param first First argument
 * @param rest Remaining arguments
 * @return Maximum value among all arguments
 */
template <typename T, typename... Ts>
T max(T first, Ts... rest) {
    T rest_max = max(rest...);
    return (first < rest_max) ? rest_max : first;
}

/**
 * @brief Returns the minimum of a single value
 *
 * @tparam T Type of the value (supports <)
 * @param first The value
 * @return The value itself
 */
template <typename T>
T min(T first) {
    return first;
}

/**
 * @brief Returns the minimum of multiple values
 *
 * @tparam T Type of the first argument (supports <)
 * @tparam Ts Types of remaining arguments
 * @param first First argument
 * @param rest Remaining arguments
 * @return Minimum value among all arguments
 */
template <typename T, typename... Ts>
T min(T first, Ts... rest) {
    T rest_min = min(rest...);
    return (rest_min < first) ? rest_min : first;
}

size_t get_stream_width(const std::ostream &stream);

/**
 * @brief A structure to contian the return values from `get_visual_char`
 */
struct VisualChar {
    size_t visual_width;
    size_t byte_count;
};

/**
 * @brief Returns the visual width and byte count of a given UTF8 character
 *
 * An emoji that consists of several code points is a single character, for example if they are connected by a joiner.
 *
 * @param input The input stringview that contains the UTF8 character
 * @param index The index at which the character is located
 * @return
 */
[[nodiscard]] VisualChar get_visual_char(std::string_view input, size_t index);

/**
 * @brief Returns the byte count of a UTF-8 character, but only if it's valid
 *
 * In contrast to `get_visual_char`, this is always a single code point, which is checked entirely. Thus truncated and
 * overlong characters, surrogates and everything above U+10FFFF are invalid.
 *
 * @param input String that contains the character
 * @param index Byte index at which the character starts
 * @return Number of bytes, or 0 if the character is invalid or the index is out of range
 */
[[nodiscard]] size_t utf8_size(std::string_view input, size_t index);

/**
 * @brief Calculates the visual display width of a UTF-8 string (for terminal display)
 *
 * ASCII characters count as 1, most 3- and 4-byte characters (CJK, emojis) as 2.
 * Invalid UTF-8 bytes are counted as width 1.
 *
 * @param input Input UTF-8 string view
 *
 * @return Visual width in terminal columns
 */
size_t visual_width(std::string_view input);

/**
 * @brief Returns the visual column of a specific byte column in a UTF-8 string
 *
 * @param line Input UTF-8 string view (usually a single line)
 * @param byte_column 0-based byte column into @p line
 *
 * @return 0-based visual column index
 */
size_t to_visual_column(std::string_view line, size_t byte_column);

/**
 * @brief Maps a visual column to a UTF-8 byte index in a line
 *
 * @param line Input UTF-8 string view (usually a single line)
 * @param visual_column 0-based visual column into @p line
 *
 * @return 0-based visual column index
 */
size_t from_visual_column(std::string_view line, size_t visual_column);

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

#include <algorithm>
#include <fstream>

using namespace pretty_diagnostics;

Location::Location(const size_t row, const size_t column, const size_t index) :
    _row(row), _column(column), _index(index) {
}

StringSource::StringSource(std::string contents, std::string display_path) :
    _display_path(std::move(display_path)), _contents(std::move(contents)) {
    _line_starts.push_back(0);
    for (size_t index = 0; index < _contents.size(); ++index) {
        if (_contents[index] == '\n') {
            _line_starts.push_back(index + 1);
        }
    }
}

Location StringSource::from_coords(size_t row, size_t column) const {
    if (row >= _line_starts.size()) {
        throw std::runtime_error("StringSource::from_coords(): invalid coordinates, there are not enough rows present");
    }

    const auto line_start = _line_starts[row];
    const auto line_text = this->line(row);
    const auto byte_column = from_visual_column(line_text, column);

    return { row, column, line_start + byte_column };
}

Location StringSource::from_index(const size_t index) const {
    if (index > _contents.size()) {
        throw std::runtime_error("StringSource::from_index(): invalid index, out of bounds");
    }

    const auto it = std::ranges::upper_bound(_line_starts, index);
    const auto row = (it == _line_starts.begin()) ? 0 : static_cast<size_t>(std::distance(_line_starts.begin(), it) - 1);
    const auto byte_column = index - _line_starts[row];

    const auto line_text = this->line(row);
    const auto visual_column = to_visual_column(line_text, byte_column);

    return { row, visual_column, index };
}

std::string StringSource::substr(const Location& start, const Location& end) const {
    const auto start_index = start.index();
    const auto end_index = end.index();

    if (end_index < start_index || end_index > _contents.size() || start_index > _contents.size()) {
        throw std::runtime_error("StringSource::substr(): invalid range");
    }

    return _contents.substr(start_index, end_index - start_index);
}

std::string StringSource::line(const Location& location) const {
    return StringSource::line(location.row());
}

std::string StringSource::line(const size_t line_number) const {
    if (line_number >= _line_starts.size()) {
        throw std::runtime_error("StringSource::line(): invalid line number, there are not enough lines present");
    }

    const size_t row = line_number;
    const auto line_start = _line_starts[row];
    const auto line_end = (row + 1 < _line_starts.size()) ? _line_starts[row + 1] : _contents.size();

    auto result = _contents.substr(line_start, line_end - line_start);
    if (!result.empty() && result.back() == '\n') result.pop_back();
    if (!result.empty() && result.back() == '\r') result.pop_back();

    return result;
}

size_t StringSource::line_count() const {
    return _line_starts.size();
}

const std::string& StringSource::contents() const {
    return _contents;
}

std::string StringSource::path() const {
    return _display_path;
}

size_t StringSource::size() const {
    return _contents.size();
}

FileSource::FileSource(const std::filesystem::path& path, const std::filesystem::path& working_path)
    : StringSource(_read_contents(path), std::filesystem::relative(path, working_path).string()) {}

std::string FileSource::_read_contents(const std::filesystem::path& path) {
    if (!std::filesystem::exists(path)) {
        throw std::runtime_error("FileSource::_read_contents(): file does not exist: " + path.string());
    }

    std::ifstream stream(path, std::ios::binary | std::ios::ate);
    if (!stream.is_open()) {
        throw std::runtime_error("FileSource::_read_contents(): could not open file: " + path.string());
    }

    const auto size = stream.tellg();
    if (size < 0) {
        throw std::runtime_error("FileSource::_read_contents(): failed to determine file size: " + path.string());
    }

    stream.seekg(0);

    std::string contents;
    contents.resize(size);

    if (!stream.read(contents.data(), size)) {
        throw std::runtime_error("FileSource::_read_contents(): failed to read file: " + path.string());
    }

    return contents;
}

std::shared_ptr<Source> pretty_diagnostics::make_source(std::string contents, std::string display_path) {
    return std::make_shared<StringSource>(std::move(contents), std::move(display_path));
}

std::shared_ptr<Source> pretty_diagnostics::load_source(const std::filesystem::path& path, const std::filesystem::path& working_path) {
    return std::make_shared<FileSource>(path, working_path);
}

std::ostream& operator<<(std::ostream& os, const Location& location) {
    os << "Location(";
    os << "row=\"" << location.row() << "\", ";
    os << "column=\"" << location.column() << "\", ";
    os << "index=\"" << location.index() << "\"";
    os << ")";
    return os;
}

std::ostream& operator<<(std::ostream& os, const StringSource& source) {
    os << "StringSource(";
    os << "path=\"" << source.path() << "\", ";
    os << "size=\"" << source.size() << "\"";
    os << ")";
    return os;
}

std::ostream& operator<<(std::ostream& os, const FileSource& source) {
    os << "FileSource(";
    os << "path=\"" << source.path() << "\", ";
    os << "size=\"" << source.size() << "\"";
    os << ")";
    return os;
}

std::ostream& operator<<(std::ostream& os, const Source& source) {
    os << "Source(";
    os << "path=\"" << source.path() << "\", ";
    os << "size=\"" << source.size() << "\"";
    os << ")";
    return os;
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

using namespace pretty_diagnostics;

Span::Span(const std::shared_ptr<Source>& source, const Location& start, const Location& end) :
    _source(source), _start(start), _end(end) {
    if (start.index() > end.index()) {
        throw std::runtime_error("Span::Span(): start location must be smaller than the end location");
    }
}

Span::Span(const std::shared_ptr<Source>& source,
           const size_t start_row, const size_t start_column,
           const size_t end_row, const size_t end_column) :
    Span(source, source->from_coords(start_row, start_column), source->from_coords(end_row, end_column)) {
}

Span::Span(const std::shared_ptr<Source>& source,
           const size_t start_index,
           const size_t end_index) :
    Span(source, source->from_index(start_index), source->from_index(end_index)) {
}

Span Span::join(const Span& other) const {
    if (_source != other._source) {
        throw std::runtime_error("Span::join(): the spans belong to different sources");
    }

    return { _source, std::min(_start, other._start), std::max(_end, other._end) };
}

bool Span::intersects(const Span& other) const {
    return _source == other._source && _start < other._end && other._start < _end;
}

bool Span::contains(const size_t index) const {
    return _start.index() <= index && index < _end.index();
}

std::string Span::substr() const {
    return _source->substr(_start, _end);
}

size_t Span::width() const {
    return _end.index() - _start.index();
}

size_t Span::line() const {
    return _start.row();
}

std::ostream& operator<<(std::ostream& os, const Span& span) {
    os << "Span(";
    os << "contents=\"" << escape_string(span.substr()) << "\", ";
    os << "start=\"" << span.start() << "\", ";
    os << "end=\"" << span.end() << "\", ";
    os << "source=\"" << *span.source() << "\"";
    os << ")";
    return os;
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

using namespace pretty_diagnostics;

Label::Label(std::string text, Span span) :
    _text(std::move(text)), _span(std::move(span)) {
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

#include <algorithm>
#include <stdexcept>

using namespace pretty_diagnostics;

LineGroup::LineGroup(const size_t line_number, std::set<Label> labels) :
    _labels(std::move(labels)), _line_number(line_number) {
}

FileGroup::FileGroup(const std::shared_ptr<Source>& source, MappedLineGroups line_groups) :
    _source(source), _line_groups(std::move(line_groups)) {
}

Report::Report(std::string message, std::optional<std::string> code, const Severity severity,
               FileGroups file_groups, std::vector<std::string> notes, std::vector<std::string> helps,
               const bool is_wrapped) :
    _notes(std::move(notes)), _helps(std::move(helps)), _code(std::move(code)),
    _file_groups(std::move(file_groups)), _message(std::move(message)), _severity(severity),
    _is_wrapped(is_wrapped) {
}

Report::Builder& Report::Builder::severity(Severity severity) {
    _severity = severity;
    return *this;
}

Report::Builder& Report::Builder::message(std::string message) {
    _message = std::move(message);
    return *this;
}

Report::Builder& Report::Builder::code(std::string code) {
    _code = std::move(code);
    return *this;
}

Report::Builder& Report::Builder::label(std::string text, Span span) {
    if (text.empty()) throw std::runtime_error("Report::Builder::label(): label text is empty");

    auto file_group = std::ranges::find(_file_groups, span.source(), &FileGroup::source);
    if (file_group == _file_groups.end()) {
        file_group = _file_groups.insert(file_group, FileGroup(span.source(), {}));
    }

    auto& line_group = file_group->line_groups().try_emplace(span.line(), LineGroup(span.line(), {})).first->second;

    line_group.labels().insert(Label(std::move(text), std::move(span)));

    return *this;
}

Report::Builder& Report::Builder::note(std::string note) {
    _notes.push_back(std::move(note));
    return *this;
}

Report::Builder& Report::Builder::help(std::string help) {
    _helps.push_back(std::move(help));
    return *this;
}

Report::Builder& Report::Builder::no_wrap() {
    _is_wrapped = false;
    return *this;
}

Report Report::Builder::build() const {
    if (!_message.has_value()) {
        throw std::runtime_error("Report::Builder::build(): message is not set");
    }

    return {
        _message.value(),
        _code,
        _severity.value_or(Severity::Error),
        _file_groups,
        _notes,
        _helps,
        _is_wrapped,
    };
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

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace pretty_diagnostics {
/**
 * @brief Direction in which a line leaves a cell, where several ones can be combined with `|`
 */
enum class GlyphDirection : uint8_t {
    None  = 0 << 0,
    Up    = 1 << 0,
    Down  = 1 << 1,
    Left  = 1 << 2,
    Right = 1 << 3,
};

/**
 * @brief Combines the directions of both sides
 *
 * @param lhs Left-hand side directions
 * @param rhs Right-hand side directions
 *
 * @return All directions that are contained in at least one of them
 */
[[nodiscard]] constexpr GlyphDirection operator|(const GlyphDirection lhs, const GlyphDirection rhs) {
    return static_cast<GlyphDirection>(std::to_underlying(lhs) | std::to_underlying(rhs));
}

/**
 * @brief A single cell of a `GlyphRow`
 */
struct GlyphCell {
    GlyphDirection directions = GlyphDirection::None;
    color::Style style;
};

/**
 * @brief A single row of cells, in which lines are connected to each other
 *
 * Every cell only knows the directions in which lines leave it. Thus lines can be added independently of each other,
 * and the ones that share a cell are combined into a single glyph (e.g. a corner or a crossing) once the row is drawn.
 * Such a glyph has the color of the line that was added last
 */
class GlyphRow {
public:
    /**
     * @brief Constructs a row of empty cells
     *
     * @param width Initial number of cells
     */
    explicit GlyphRow(size_t width = 0);

    /**
     * @brief Adds directions to a cell, where the row grows if it doesn't contain the cell yet
     *
     * @param column 0-based column of the cell
     * @param directions Directions that are added to the existing ones
     * @param style Style of the cell
     */
    void add_directions(size_t column, GlyphDirection directions, const color::Style& style = color::NO_STYLE);

    /**
     * @brief Adds a horizontal line between two cells, where nothing is added if both are the same
     *
     * @param first_column 0-based column at which the line starts
     * @param last_column 0-based column at which the line ends (inclusive)
     * @param style Style of the line
     */
    void add_horizontal_line(size_t first_column, size_t last_column, const color::Style& style = color::NO_STYLE);

    /**
     * @brief Returns the number of cells
     *
     * @return Width of the row in columns
     */
    [[nodiscard]] size_t width() const { return _cells.size(); }

    /**
     * @brief Converts all cells of the row into text, which includes the color codes of every cell that has a style
     *
     * @param glyphs Glyph set to take the glyphs from
     *
     * @return Glyphs of all cells, with a space for every empty one
     */
    [[nodiscard]] std::string to_string(const GlyphSet& glyphs) const;

private:
    std::vector<GlyphCell> _cells;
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

#include <algorithm>
#include <format>
#include <functional>
#include <limits>
#include <ranges>
#include <set>
#include <sstream>
#include <utility>
#include <vector>

using namespace pretty_diagnostics::color;
using namespace pretty_diagnostics;

constexpr size_t MIN_TEXT_WRAP = 10;
constexpr size_t LINE_PADDING = 1;

// Every lane is followed by a space, to separate it from the next one or the source code.
constexpr size_t LANE_WIDTH = 2;

// Width of "─▶ ", which is drawn between a label and its text. It can't be measured with `visual_width`, as that counts
// two columns for each of the glyphs.
constexpr size_t ARROW_WIDTH = 3;

// A span that ends at the start of a line only includes the newline in front of it, but nothing of the line itself.
// Thus it visibly ends on the previous line.
static Location visible_end(const Span& span) {
    const auto end = span.end();
    if (end.row() == span.start().row() || end.column() > 0) return end;

    const auto row = end.row() - 1;
    return span.source()->from_coords(row, visual_width(span.source()->line(row)));
}

// Writes a line of the source code, in which everything that is marked by a label has its style. If there are several
// labels, the shortest one is used, as the others are still visible around it.
static void render_source_line(const Source& source, const size_t line, const LabelLayout& layout,
                               std::ostream& stream) {
    const auto text = source.line(line);

    if (!is_color_enabled(stream)) {
        stream << text;
        return;
    }

    const auto line_start = source.from_coords(line, 0).index();
    const auto style_at = [&](const size_t index) -> const Style& {
        auto found_labels = layout.labels | std::views::filter([&](const PlacedLabel& placed) {
            return placed.label.span().contains(line_start + index);
        });

        const auto shortest = std::ranges::min_element(found_labels, {}, [](const PlacedLabel& placed) {
            return placed.label.span().width();
        });

        return shortest != found_labels.end() ? shortest->style : NO_STYLE;
    };

    for (size_t index = 0; index < text.size();) {
        const auto& style = style_at(index);
        const auto start = index;

        while (index < text.size() && style_at(index) == style) {
            const auto [_, byte_count] = get_visual_char(text, index);
            index += byte_count;
        }

        const auto target_text = std::string_view(text).substr(start, index - start);
        stream << color::style(target_text, style);
    }
}

std::set<size_t> LabelLayout::labeled_lines() const {
    std::set<size_t> lines;
    for (const auto& placed : labels) {
        lines.insert(placed.first_line);
        lines.insert(placed.last_line);
    }

    return lines;
}

TextRenderer::TextRenderer(Config config) : _config(std::move(config)) {
}

void TextRenderer::render(const Report& report, std::ostream& stream) {
    const auto& file_groups = report.file_groups();
    const auto max_width = report.is_wrapped() ? _config.max_width : std::nullopt;

    const auto line_number_width = widest_line_number(file_groups, LINE_PADDING) + 2;
    const auto whitespaces = std::string(line_number_width, ' ');

    stream << style(_name_of(report.severity()), _style_of(report.severity()));

    const auto code = report.code().has_value() ? "[" + report.code().value() + "]" : "";
    stream << code << ": ";

    // The width can't be taken from the position of the stream, as it also includes color codes and previous output.
    const auto message_wrapped_padding = visual_width(_name_of(report.severity()) + code + ": ");
    const auto message_wrapped_prefix = std::string(message_wrapped_padding, ' ');
    render_wrapped_text(report.message(), message_wrapped_prefix, _available_width(max_width, message_wrapped_padding), stream);

    // Without any further details there is nothing that has to be closed.
    if (file_groups.empty() && report.notes().empty() && report.helps().empty()) {
        return;
    }

    auto layouts = file_groups | std::views::transform(_create_layout) | std::ranges::to<std::vector>();

    // Without any styles, everything that is drawn for the labels doesn't contain color codes either.
    if (is_color_enabled(stream)) {
        _color_labels(layouts);
    }

    for (const auto& [index, file_group] : file_groups | std::views::enumerate) {
        if (index == 0) {
            stream << whitespaces << _config.glyphs.corner_top_left;
        } else {
            stream << whitespaces << _config.glyphs.tee_right;
        }

        stream << _config.glyphs.cap_left << file_group.source()->path() << _config.glyphs.cap_right << "\n";

        if (index == 0) {
            stream << whitespaces << _config.glyphs.filler << "\n";
        }

        _render_file_group(file_group, layouts[index], line_number_width, max_width, stream);
    }

    const auto render_section = [&](const std::string& title, const std::string& text) {
        const auto prefix = whitespaces + _config.glyphs.line_vertical + " ";
        const auto wrapped_prefix = prefix + std::string(title.size(), ' ');

        stream << prefix << title;
        render_wrapped_text(text, wrapped_prefix, _available_width(max_width, visual_width(wrapped_prefix)), stream);
    };

    for (const auto& note : report.notes()) {
        render_section("Note: ", note);
    }

    for (const auto& help : report.helps()) {
        render_section("Help: ", help);
    }

    stream << whitespaces << _config.glyphs.corner_bottom_right << "\n";
}

void TextRenderer::_render_file_group(const FileGroup& file_group, const LabelLayout& layout,
                                      const size_t line_number_width, const std::optional<size_t> max_width,
                                      std::ostream& stream) const {
    const auto whitespaces = std::string(line_number_width, ' ');
    const auto labeled_lines = layout.labeled_lines();

    // Returns the lanes of all labels that started above the line and haven't ended there yet.
    const auto lanes_at = [&](const size_t line) {
        auto row = GlyphRow(layout.lanes_width);

        for (const auto& placed : layout.labels) {
            if (placed.first_line >= line || placed.last_line < line) {
                continue;
            }

            row.add_directions(placed.lane_column, GlyphDirection::Up | GlyphDirection::Down, placed.style);
        }

        return row.to_string(_config.glyphs);
    };

    size_t previous_end_line = 0;
    for (const auto current_line : labeled_lines) {
        // If there is a gap between labeled lines there should be a gap inbetween
        const auto is_gap = current_line > (previous_end_line + LINE_PADDING);

        const auto start_line = is_gap ? current_line - LINE_PADDING : previous_end_line;
        const auto end_line = min(file_group.source()->line_count(), current_line + LINE_PADDING + 1);

        if (previous_end_line > 0 && is_gap) {
            stream << whitespaces
                   << _config.glyphs.filler
                   << " "
                   << lanes_at(start_line)
                   << "\n";
        }

        for (auto line = start_line; line < end_line; ++line) {
            stream << std::format("{:>{}} ", line + 1, line_number_width - 1)
                   << _config.glyphs.line_vertical
                   << " "
                   << lanes_at(line);
            render_source_line(*file_group.source(), line, layout, stream);
            stream << '\n';

            if (labeled_lines.contains(line)) {
                 _render_labels(layout, line, line_number_width, max_width, stream);
            }
        }

        previous_end_line = end_line;
    }

    stream << whitespaces << _config.glyphs.filler << " \n";
}

LabelLayout TextRenderer::_create_layout(const FileGroup& file_group) {
    LabelLayout layout;

    for (const auto& line_group : file_group.line_groups() | std::views::values) {
        for (const auto& label : line_group.labels()) {
            const auto& span = label.span();

            const auto start = span.start();
            const auto end = visible_end(span);

            // Even an empty label needs a single column to be visible.
            const auto min_column = (start.row() == end.row()) ? start.column() : 0;
            const auto last_column = std::max(end.column(), min_column + 1) - 1;

            layout.labels.push_back({ label, start.row(), end.row(), start.column(), last_column, 0 });
        }
    }

    std::ranges::stable_sort(layout.labels, [](const PlacedLabel& lhs, const PlacedLabel& rhs) {
        const auto lhs_start = lhs.label.span().start(), lhs_end = lhs.label.span().end();
        const auto rhs_start = rhs.label.span().start(), rhs_end = rhs.label.span().end();
        return (lhs_start != rhs_start) ? (lhs_start < rhs_start) : (lhs_end > rhs_end);
    });

    std::vector<size_t> lanes;
    for (auto& placed : layout.labels) {
        if (!placed.is_multi_line()) {
            continue;
        }

        size_t lane = 0;

        // Loop over all lanes available and check whether there is a lane that can be used as the multiline
        // label already stopped and thus the lane is not taken anymore
        while (lane < lanes.size() && lanes[lane] >= placed.first_line) {
            lane++;
        }

        // If no lane was found emplace a temporary 0
        if (lane == lanes.size()) {
            lanes.emplace_back(0);
        }

        lanes[lane] = placed.last_line;
        placed.lane_column = lane * LANE_WIDTH;
    }

    layout.lanes_width = lanes.size() * LANE_WIDTH;

    // Adjust the first columns by the lane amount calculated
    for (auto& placed : layout.labels) {
        placed.first_column += layout.lanes_width;
        placed.last_column += layout.lanes_width;
    }

    return layout;
}

void TextRenderer::_color_labels(std::vector<LabelLayout>& layouts) const {
    const auto& styles = _config.colors.labels;
    if (styles.empty()) {
        return;
    }

    size_t index = 0;
    for (auto& placed : layouts | std::views::transform(&LabelLayout::labels) | std::views::join) {
        placed.style = styles[index++ % styles.size()];
    }
}

/*
 * Every label is drawn in its own row, while the rows above contain the vertical lines that lead to it:
 *
 *      1 │   foo(bar(1),
 *        · ╭─╯   │    │
 *        · │     ╰────┴─▶ This label starts and ends on the same line
 *      2 │ │     2)
 *        · ╰──────┴─▶ This one started above, so its line comes from a lane in front of the source code
 *
 * Such a line leaves a cell upwards if it comes from the row above, and downwards if it is still needed by a label
 * below. Together with the horizontal line of the label, this results in all the corners and crossings.
 */
void TextRenderer::_render_labels(const LabelLayout& layout, const size_t line, const size_t line_number_width,
                                  const std::optional<size_t> max_width, std::ostream& stream) const {
    std::vector<PlacedLabel> labels;

    GlyphRow passing_lanes;
    for (const auto& placed : layout.labels) {
        if (placed.first_line == line || placed.last_line == line) {
            labels.push_back(placed);
        } else if (placed.first_line < line && placed.last_line > line) {
            passing_lanes.add_directions(placed.lane_column, GlyphDirection::Up | GlyphDirection::Down, placed.style);
        }
    }

    const auto starts_here = [&](const PlacedLabel& placed) { return placed.first_line == line; };
    const auto ends_here = [&](const PlacedLabel& placed) { return placed.last_line == line; };

    const auto ending_labels = std::ranges::stable_partition(labels, std::not_fn(ends_here));
    std::ranges::stable_sort(ending_labels, [](const PlacedLabel& lhs, const PlacedLabel& rhs) {
        if (lhs.last_column != rhs.last_column) return lhs.last_column > rhs.last_column;
        return lhs.connector_column() > rhs.connector_column();
    });

    // Adds the vertical lines that exist after the given number of labels is drawn.
    const auto add_vertical_lines = [&](GlyphRow& row, const size_t drawn_labels, const GlyphDirection directions) {
        for (size_t index = 0; index < labels.size(); ++index) {
            const auto& placed = labels[index];
            const auto is_drawn = index < drawn_labels;

            if (!ends_here(placed)) {
                row.add_directions(is_drawn ? placed.lane_column : placed.first_column, directions, placed.style);
            } else if (!is_drawn) {
                row.add_directions(placed.connector_column(), directions, placed.style);
                row.add_directions(placed.last_column, directions, placed.style);
            }
        }
    };

    const auto row_prefix = std::string(line_number_width, ' ') + _config.glyphs.filler + " ";
    const auto arrow = _config.glyphs.line_horizontal + _config.glyphs.arrow_right;

    for (size_t index = 0; index < labels.size(); ++index) {
        const auto& placed = labels[index];

        auto row = passing_lanes;
        add_vertical_lines(row, index, GlyphDirection::Up);
        add_vertical_lines(row, index + 1, GlyphDirection::Down);

        if (ends_here(placed)) {
            row.add_horizontal_line(placed.connector_column(), placed.last_column, placed.style);
            row.add_directions(placed.last_column, GlyphDirection::Right, placed.style);

            // Below the first row, only the lines that lead to the remaining labels are left. None of them is further right
            // than the current label, so the row is never wider and only has to be padded up to the text.
            auto wrapped_row = passing_lanes;
            add_vertical_lines(wrapped_row, index + 1, GlyphDirection::Up | GlyphDirection::Down);

            const auto wrapped_padding = row.width() - wrapped_row.width() + ARROW_WIDTH;
            const auto wrapped_prefix = row_prefix + wrapped_row.to_string(_config.glyphs) + std::string(wrapped_padding, ' ');
            const auto used_width = (line_number_width + 2) + row.width() + ARROW_WIDTH;

            stream << row_prefix << row.to_string(_config.glyphs) << style(arrow, placed.style) << " ";
            render_wrapped_text(placed.label.text(), wrapped_prefix, _available_width(max_width, used_width), stream, placed.style);
        } else if (starts_here(placed)) {
            row.add_horizontal_line(placed.lane_column, placed.first_column, placed.style);

            stream << row_prefix << row.to_string(_config.glyphs) << "\n";
        }
    }
}

const std::string& TextRenderer::_name_of(const Severity& severity) const {
    switch (severity) {
        case Severity::Bug: return _config.names.bug;
        case Severity::Error: return _config.names.error;
        case Severity::Warning: return _config.names.warning;
        case Severity::Info: return _config.names.info;
        case Severity::Unknown:
        default: return _config.names.unknown;
    }
}

const Style& TextRenderer::_style_of(const Severity& severity) const {
    switch (severity) {
        case Severity::Bug: return _config.colors.bug;
        case Severity::Error: return _config.colors.error;
        case Severity::Warning: return _config.colors.warning;
        case Severity::Info: return _config.colors.info;
        case Severity::Unknown:
        default: return _config.colors.unknown;
    }
}

size_t TextRenderer::_available_width(const std::optional<size_t> max_width, const size_t used_width) {
    if (!max_width.has_value()) return std::numeric_limits<size_t>::max();

    return (*max_width > used_width + MIN_TEXT_WRAP) ? *max_width - used_width : MIN_TEXT_WRAP;
}

size_t TextRenderer::widest_line_number(const Report::FileGroups& groups, const size_t padding) {
    size_t max_line = 0;

    for (const auto& group : groups) {
        for (const auto& line_group : group.line_groups() | std::views::values) {
            for (const auto& label : line_group.labels()) {
                max_line = std::max(max_line, visible_end(label.span()).row());
            }
        }
    }

    // Convert to the 1-based display line number and apply padding
    const size_t display_line = max_line + 1 + padding;

    return visual_width(std::to_string(display_line));
}

std::vector<std::string> TextRenderer::wrap_text(const std::string& text, const size_t max_width) {
    std::vector<std::string> lines;
    if (text.empty()) return lines;

    std::istringstream line_stream(text);
    std::string current_paragraph;

    // Always read an entire paragraph at once to ensure \n still works.
    while (std::getline(line_stream, current_paragraph, '\n')) {
        // If the pattern \n\n occured, just add an empty line.
        if (current_paragraph.empty()) {
            lines.emplace_back("");
            continue;
        }

        size_t visual_position = 0;
        size_t byte_position = 0;
        std::string current_line;

        const auto add_chunk = [&](std::string chunk) {
            if (chunk.empty()) return;

            const size_t chunk_width = visual_width(chunk);

            // If the word itself doesn't fit into the max width, hard-break it.
            if (chunk_width > (max_width - visual_position)) {
                // If the current line is non-empty add it to the lines.
                if (!current_line.empty()) {
                    lines.push_back(current_line);
                    current_line.clear();
                    visual_position = 0;
                }

                // If the one single word is larger than the entire max width, hard-split it until it fits.
                while (true) {
                    const auto visua = visual_width(chunk);
                    if (visua <= max_width) break;

                    // Extract exactly one line worth out of the current word.
                    const auto byte_index = from_visual_column(chunk, max_width);
                    if (byte_index == 0) break;

                    const auto& substring = chunk.substr(0, byte_index);
                    lines.push_back(substring);

                    // Remove the added substring part from the current word.
                    chunk = chunk.substr(byte_index);
                }

                current_line = chunk;
                visual_position = visual_width(chunk);
            } else {
                current_line += chunk;
                visual_position += chunk_width;
            }
        };

        while (byte_position < current_paragraph.size()) {
            const auto word_start = byte_position;
            while (byte_position < current_paragraph.size()) {
                const auto current_char = current_paragraph[byte_position];
                if (std::isspace(current_char)) break;

                const auto [_, byte_count] = get_visual_char(current_paragraph, byte_position);
                byte_position += byte_count;
            }

            const auto word = current_paragraph.substr(word_start, byte_position - word_start);
            add_chunk(word);

            const auto space_start = byte_position;
            while (byte_position < current_paragraph.size()) {
                const auto current_char = current_paragraph[byte_position];
                if (!std::isspace(current_char)) break;

                const auto [_, byte_count] = get_visual_char(current_paragraph, byte_position);
                byte_position += byte_count;
            }

            const auto space = current_paragraph.substr(space_start, byte_position - space_start);
            if (visual_position + visual_width(space) <= max_width) {
                current_line += space;
                visual_position += visual_width(space);
            } else if (!current_line.empty()) {
                // The line break replaces the space, otherwise the next line would start with it.
                lines.push_back(current_line);
                current_line.clear();
                visual_position = 0;
            }
        }

        // Add the remaining line to the vector.
        if (!current_line.empty()) lines.push_back(current_line);
    }

    return lines;
}

void TextRenderer::render_wrapped_text(const std::string& text, const std::string& wrapped_prefix, const size_t max_width, std::ostream& stream,
                                       const Style& style) {
    const auto lines = wrap_text(text, max_width);
    if (lines.empty()) {
        stream << "\n";
        return;
    }

    stream << color::style(lines.front(), style) << "\n";

    for (const auto& line : lines | std::views::drop(1)) {
        stream << wrapped_prefix << color::style(line, style) << "\n";
    }
}

void pretty_diagnostics::print(const Report& report, Config config, std::ostream& stream) {
    auto renderer = TextRenderer(std::move(config));
    DiagnosticSink(renderer, stream).report(report);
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

#include <algorithm>
#include <format>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

using namespace pretty_diagnostics;

static std::string to_json(const std::string& text) {
    std::string result = "\"";

    for (size_t index = 0; index < text.size();) {
        const auto current = text[index];
        const auto size = utf8_size(text, index);

        if (size == 0) {
            result += "\\ufffd";
        } else if (current == '"' || current == '\\') {
            result += '\\';
            result += current;
        } else if (current == '\n') {
            result += "\\n";
        } else if (current == '\r') {
            result += "\\r";
        } else if (current == '\t') {
            result += "\\t";
        } else if (size == 1 && current < 0x20) {
            result += std::format("\\u{:04x}", static_cast<int>(current));
        } else {
            result.append(text, index, size);
        }

        index += std::max<size_t>(size, 1);
    }

    result += '"';
    return result;
}

static std::string to_json(const std::optional<std::string>& text) {
    return text.has_value() ? to_json(*text) : "null";
}

static std::string to_json(const Severity severity) {
    switch (severity) {
        case Severity::Bug: return "\"bug\"";
        case Severity::Error: return "\"error\"";
        case Severity::Warning: return "\"warning\"";
        case Severity::Info: return "\"info\"";
        case Severity::Unknown:
        default: return "\"unknown\"";
    }
}

static std::string field(const std::string_view name, const std::string_view value, const size_t indent) {
    return std::format("\"{}\":{}{}", name, indent > 0 ? " " : "", value);
}

static std::string enclose(const char open, const std::vector<std::string>& elements, const char close, const size_t indent, const size_t depth) {
    const auto add_line = [&](std::string& result, const size_t line_depth) {
        if (indent <= 0) {
            return;
        }

        result += '\n' + std::string(indent * line_depth, ' ');
    };

    std::string result(1, open);
    for (size_t index = 0; index < elements.size(); ++index) {
        if (index > 0) {
            result += ',';
        }

        add_line(result, depth + 1);
        result += elements[index];
    }

    if (!elements.empty()) {
        add_line(result, depth);
    }

    result += close;
    return result;
}

static std::string to_json(const std::vector<std::string>& texts, const size_t indent, const size_t depth) {
    std::vector<std::string> elements;
    for (const auto& text : texts) {
        elements.push_back(to_json(text));
    }

    return enclose('[', elements, ']', indent, depth);
}

static std::string to_json(const Location& location, const size_t indent) {
    return std::format(
        R"({{{3}"line":{3}{0},{3}"column":{3}{1},{3}"index":{3}{2}{3}}})",
        location.row(),
        location.column(),
        location.index(),
        indent > 0 ? " " : ""
    );
}

static std::string to_json(const Label& label, const size_t indent, const size_t depth) {
    const auto& span = label.span();
    return enclose('{', {
                       field("text", to_json(label.text()), indent),
                       field("path", to_json(span.source()->path()), indent),
                       field("start", to_json(span.start(), indent), indent),
                       field("end", to_json(span.end(), indent), indent),
                   }, '}', indent, depth);
}

JsonRenderer::JsonRenderer(const size_t indent) : _indent(indent) {
}

void JsonRenderer::render(const Report& report, std::ostream& stream) {
    std::vector<const FileGroup*> file_groups;
    for (const auto& file_group : report.file_groups()) {
        file_groups.push_back(&file_group);
    }

    std::ranges::sort(file_groups, {}, [](const FileGroup* file_group) {
        return file_group->source()->path();
    });

    std::vector<std::string> labels;
    for (const auto* file_group : file_groups) {
        for (const auto& line_group : file_group->line_groups() | std::views::values) {
            for (const auto& label : line_group.labels()) {
                labels.push_back(to_json(label, _indent, 2));
            }
        }
    }

    const auto json = enclose('{', {
        field("severity", to_json(report.severity()), _indent),
        field("code", to_json(report.code()), _indent),
        field("message", to_json(report.message()), _indent),
        field("labels", enclose('[', labels, ']', _indent, 1), _indent),
        field("notes", to_json(report.notes(), _indent, 1), _indent),
        field("helps", to_json(report.helps(), _indent, 1), _indent),
    }, '}', _indent, 0);

    // A width that is set for the stream must not change the output.
    stream.write(json.data(), static_cast<std::streamsize>(json.size())).put('\n');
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

#include <cstdint>
#include <iostream>
#include <limits>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#include <sys/ioctl.h>
#endif

using namespace pretty_diagnostics;

std::string pretty_diagnostics::escape_string(const std::string_view input) {
    std::ostringstream output;

    for (const unsigned char current : input) {
        switch (current) {
            case '\n': {
                output << "\\n";
                break;
            }
            case '\t': {
                output << "\\t";
                break;
            }
            case '\r': {
                output << "\\r";
                break;
            }
            case '\"': {
                output << "\\\"";
                break;
            }
            case '\\': {
                output << "\\\\";
                break;
            }
            default: {
                if (std::isprint(current)) {
                    output << current;
                } else {
                    output << "\\x" << std::hex << std::uppercase << std::setw(2) << std::setfill('0') << static_cast<int>(current) << std::dec;
                }
                break;
            }
        }
    }

    return output.str();
}

size_t pretty_diagnostics::get_stream_width(const std::ostream& stream) {
    int file_descriptor;
    if (&stream == &std::cout) {
        file_descriptor = STDOUT_FILENO;
    } else if (&stream == &std::cerr || &stream == &std::clog) {
        file_descriptor = STDERR_FILENO;
    } else {
        return std::numeric_limits<size_t>::max();
    }

#ifdef _WIN32
    HANDLE handle = (file_descriptor == STDOUT_FILENO) ? GetStdHandle(STD_OUTPUT_HANDLE) : GetStdHandle(STD_ERROR_HANDLE);

    if (handle == INVALID_HANDLE_VALUE) {
        return std::numeric_limits<size_t>::max();
    }

    CONSOLE_SCREEN_BUFFER_INFO screen_buffer_info;

    const int result = GetConsoleScreenBufferInfo(handle, &screen_buffer_info);
    if (result == 0) {
        return std::numeric_limits<size_t>::max();
    }

    return static_cast<size_t>(screen_buffer_info.srWindow.Right - screen_buffer_info.srWindow.Left + 1);
#else
    if (!isatty(file_descriptor)) {
        return std::numeric_limits<size_t>::max();
    }

    winsize window_size{};

    const int result = ioctl(file_descriptor, TIOCGWINSZ, &window_size);
    if (result == -1) {
        return std::numeric_limits<size_t>::max();
    }

    return window_size.ws_col;
#endif
}

// Returns the width and size of a single code point, without anything that belongs to it.
static VisualChar get_code_point(const std::string_view input, const size_t index) {
    if (index >= input.size()) {
        return { 0, 0 };
    }

    const unsigned char current = input[index];

    // ASCII
    if (current <= 0x7F) {
        return { 1, 1 };
    }

    // 2-byte UTF-8
    if ((current & 0xE0) == 0xC0 && index + 1 < input.size()) {
        return { 1, 2 };
    }

    // 3-byte UTF-8
    if ((current & 0xF0) == 0xE0 && index + 2 < input.size()) {
        return { 2, 3 };
    }

    // 4-byte UTF-8 (emoji, etc.)
    if ((current & 0xF8) == 0xF0 && index + 3 < input.size()) {
        return { 2, 4 };
    }

    // Invalid or truncated UTF-8
    return { 1, 1 };
}

VisualChar pretty_diagnostics::get_visual_char(const std::string_view input, const size_t index) {
    static constexpr std::string_view EMOJI_SELECTOR = "\uFE0F", JOINER = "\u200D";

    auto result = get_code_point(input, index);
    if (result.byte_count == 0) return result;

    // An emoji can consist of several code points, which are still drawn as a single one.
    while (true) {
        const auto next = index + result.byte_count;
        const auto remaining = input.substr(next);

        if (remaining.starts_with(EMOJI_SELECTOR)) {
            result.byte_count += EMOJI_SELECTOR.size();
            continue;
        }

        const auto joined = get_code_point(input, next + JOINER.size());
        if (!remaining.starts_with(JOINER) || result.visual_width != 2 || joined.visual_width != 2) return result;

        result.byte_count += JOINER.size() + joined.byte_count;
    }
}

size_t pretty_diagnostics::utf8_size(const std::string_view input, const size_t index) {
    if (index >= input.size()) return 0;

    const auto first = static_cast<uint8_t>(input[index]);

    // Anything that isn't ASCII, but still only a single byte, is invalid or truncated.
    const auto size = get_code_point(input, index).byte_count;
    if (size == 1) return first < 0x80 ? 1 : 0;

    uint32_t code_point = first & (0x7F >> size);
    for (const auto character : input.substr(index + 1, size - 1)) {
        const auto byte = static_cast<uint8_t>(character);
        if ((byte & 0xC0) != 0x80) return 0;

        code_point = (code_point << 6) | (byte & 0x3F);
    }

    const uint32_t min_code_point = (size == 2) ? 0x80 : (size == 3) ? 0x800 : 0x10000;
    const auto is_surrogate = code_point >= 0xD800 && code_point <= 0xDFFF;
    const auto is_valid = code_point >= min_code_point && code_point <= 0x10FFFF && !is_surrogate;
    return is_valid ? size : 0;
}

size_t pretty_diagnostics::visual_width(const std::string_view input) {
    size_t visual_width = 0;

    for (size_t index = 0; index < input.size();) {
        auto [width, byte_count] = get_visual_char(input, index);
        visual_width += width;
        index += byte_count;
    }

    return visual_width;
}

size_t pretty_diagnostics::to_visual_column(const std::string_view line, const size_t byte_column) {
    size_t visual_column = 0;

    for (size_t index = 0; index < byte_column && index < line.size();) {
        auto [width, byte_count] = get_visual_char(line, index);
        visual_column += width;
        index += byte_count;
    }

    return visual_column;
}

size_t pretty_diagnostics::from_visual_column(const std::string_view line, const size_t visual_column) {
    size_t current_column = 0;
    size_t byte_column = 0;

    while (byte_column < line.size() && current_column < visual_column) {
        auto [width, byte_count] = get_visual_char(line, byte_column);

        if (current_column + width > visual_column) {
            break;
        }

        byte_column += byte_count;
        current_column += width;
    }

    return byte_column;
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

#include <ranges>
#include <sstream>

using namespace pretty_diagnostics;

static const std::string& glyph_of(const GlyphDirection directions, const GlyphSet& glyphs) {
    using enum GlyphDirection;

    switch (std::to_underlying(directions)) {
        case std::to_underlying(Up | Down): {
            return glyphs.line_vertical;
        }
        case std::to_underlying(Left | Right): {
            return glyphs.line_horizontal;
        }
        case std::to_underlying(Up | Right): {
            return glyphs.corner_bottom_left;
        }
        case std::to_underlying(Up | Left | Right): {
            return glyphs.tee_up;
        }
        case std::to_underlying(Down | Right): {
            return glyphs.corner_top_left;
        }
        case std::to_underlying(Up | Left): {
            return glyphs.corner_bottom_right;
        }
        case std::to_underlying(Up | Down | Right): {
            return glyphs.tee_right;
        }
        case std::to_underlying(Up | Down | Left): {
            return glyphs.tee_left;
        }
        case std::to_underlying(None): {
            return Glyphs::EMPTY;
        }
        default: {
            return glyphs.cross;
        }
    }
}

GlyphRow::GlyphRow(const size_t width)
    : _cells(width) {
}

void GlyphRow::add_directions(const size_t column, const GlyphDirection directions, const color::Style& style) {
    if (column >= _cells.size()) {
        _cells.resize(column + 1);
    }

    _cells[column].directions = _cells[column].directions | directions;
    _cells[column].style = style;
}

void GlyphRow::add_horizontal_line(const size_t first_column, const size_t last_column, const color::Style& style) {
    for (auto column = first_column; column < last_column; ++column) {
        add_directions(column, GlyphDirection::Right, style);
        add_directions(column + 1, GlyphDirection::Left, style);
    }
}

std::string GlyphRow::to_string(const GlyphSet& glyphs) const {
    std::ostringstream stream;
    color::set_color_enabled(stream, true);

    const auto has_same_style = [](const GlyphCell& lhs, const GlyphCell& rhs) {
        return lhs.style == rhs.style;
    };

    for (const auto cells : _cells | std::views::chunk_by(has_same_style)) {
        std::string text;

        for (const auto& cell : cells) {
            text += glyph_of(cell.directions, glyphs);
        }

        stream << color::style(text, cells.front().style);
    }

    return stream.str();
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


#endif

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
