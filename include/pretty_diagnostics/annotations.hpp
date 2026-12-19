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

#include "renderers/text_renderer.hpp"
#include "report.hpp"
#include "span.hpp"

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