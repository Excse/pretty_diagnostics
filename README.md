# Pretty Diagnostics

Pretty Diagnostics is a small C++ library for rendering elegant, informative diagnostics with labeled spans across one or 
multiple files similar to the output you get from Rust compilers. It is useful for compilers, interpreters, code analyzers,
and any tool that needs to point to precise locations in text sources and explain what went wrong.

![State](https://img.shields.io/github/actions/workflow/status/Excse/pretty_diagnostics/cmake-single-platform.yml?style=flat&label=Build%2FTest)
![Last Commit](https://img.shields.io/github/last-commit/Excse/pretty_diagnostics?style=flat&label=Last%20Commit)
![Contributors](https://img.shields.io/github/contributors/Excse/pretty_diagnostics?style=flat&label=Contributors)
![Visitors](https://api.visitorbadge.io/api/visitors?path=https%3A%2F%2Fgithub.com%2FExcse%2Fpretty_diagnostics&label=Repository%20Visits&countColor=%232ccce4&style=flat&labelStyle=none)
![License](https://img.shields.io/github/license/Excse/pretty_diagnostics?style=flat&label=License)
![Stars](https://img.shields.io/github/stars/Excse/pretty_diagnostics)

## Table of Contents

- [Features](#features)
- [Demo](#demo)
- [Requirements](#requirements)
- [Installation](#installation)
  - [Option A: Install to your system](#option-a-install-to-your-system)
  - [Option B: FetchContent (vendored)](#option-b-fetchcontent-vendored)
  - [Option C: Single header](#option-c-single-header)
- [CMake Integration](#cmake-integration)
- [Example Usage](#example-usage)
- [Describing Reports with Annotations](#describing-reports-with-annotations)
- [Reporting Several Problems](#reporting-several-problems)
- [Other Output Formats](#other-output-formats)
- [License](#license)

## Features

- Labeled diagnostics with precise spans
- Grouping by file and line with clean text layout
- Output similar to modern compilers (multi-line, guides/arrows)
- Works with multiple sources/files in a single report
- Works without any source as well, where a report with only a message is a single line
- Reports can be described by the annotations of a struct, which are checked by the compiler
- Output as text or JSON, where other formats can be added with a custom renderer
- Labels have different colors, so that they can be told apart
- Configurable glyphs, colors, severity names and line width

## Demo

The text renderer produces output like this:

![Rendered example](resources/example.png)

## Requirements

- GCC 16 or newer, as the library uses C++26 with reflection
- CMake 4.2+ (for the provided configuration)
- Tested on Linux only

## Installation

Clone the repository:

```sh
git clone https://github.com/Excse/pretty_diagnostics.git
cd pretty_diagnostics
```

### Option A: Install to your system

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
                    -DCMAKE_CXX_COMPILER=g++-16 \
                    -DBUILD_TESTING=OFF        \
                    -DBUILD_EXECUTABLE=OFF     \
                    -DMAKE_INSTALLABLE=ON      \
                    -DBUILD_SHARED_LIBS=OFF
cmake --build build --config Release
sudo cmake --install build --config Release
```

### Option B: FetchContent (vendored)

Add the library as a dependency without installing it globally:

```cmake
include(FetchContent)

FetchContent_Declare(
  pretty_diagnostics
  GIT_REPOSITORY https://github.com/Excse/pretty_diagnostics.git
  GIT_TAG        main
)

FetchContent_MakeAvailable(pretty_diagnostics)
```

### Option C: Single header

The entire library is also available as one file, which can be used without CMake. Copy
[`single_include/pretty_diagnostics.hpp`](single_include/pretty_diagnostics.hpp) into your project, or download it:

```sh
curl -LO https://raw.githubusercontent.com/Excse/pretty_diagnostics/main/single_include/pretty_diagnostics.hpp
```

Then add a source file that contains only the implementation:

```cpp
#define PRETTY_DIAGNOSTICS_IMPLEMENTATION
#include "pretty_diagnostics.hpp"
```

All other files include the header without the definition. Every file that includes it has to be compiled with
`-std=c++26 -freflection`.

The header is generated with [Quom](https://github.com/Viatorus/quom), which needs Python 3.11 or newer. After every change
in `include` or `src`, it has to be generated again:

```sh
pipx install quom==4.1.0
quom include/pretty_diagnostics/single.hpp single_include/pretty_diagnostics.hpp \
     --stitch "~> stitch <~"                                                     \
     --include_directory include                                                 \
     --source_directory src/pretty_diagnostics                                   \
     --source_directory src/pretty_diagnostics/renderers
```

## CMake Integration

After installing or making it available via `FetchContent`, link the target to your project:

```cmake
find_package(pretty_diagnostics CONFIG REQUIRED) # not needed when using FetchContent with exported targets in the same build

target_link_libraries(YourTarget PRIVATE pretty_diagnostics::pretty_diagnostics)
```

## Example Usage

```cpp
#include "pretty_diagnostics/pretty_diagnostics.hpp"

using namespace pretty_diagnostics;

int main() {
    const auto file = load_source("resources/main.c");

    const auto report = Report::Builder()
                       .severity(Severity::Error)
                       .message("Displaying a brief summary of what happened")
                       .code("E1337")
                       .label("And this is the function that actually makes the magic happen", { file, 37, 43 })
                       .label("This is the string that is getting printed to the console", { file, 44, 60 })
                       .label("Relevant include to enable the usage of printf", { file, 10, 17 })
                       .label("This is a new line", { file, 1, 0, 1, 1 })
                       .note("This example showcases every little detail of the library, also with the capability of line wrapping.")
                       .help("Visit https://github.com/Excse/pretty_diagnostics for more help.")
                       .build();

    print(report);
}
```

`print` writes to `std::cerr` and uses colors if it's a terminal, which can be turned off with
`color::set_color_enabled(std::cerr, false)`. The configuration and the stream can be changed, for example with
`print(report, { .max_width = 120 }, std::cout)`.

The labels and the source code they mark use the colors of `Config::colors.labels` in turn, so that they can be told apart.

## Describing Reports with Annotations

Instead of building every report by hand, a struct can describe it. Its members are the values of the report, and its
annotations contain the texts:

```cpp
#include <string>

#include "pretty_diagnostics/pretty_diagnostics.hpp"

using namespace pretty_diagnostics;

struct [[=error("E1002", "Unexpected character '{got}'")]] UnexpectedChar {
    char got;
    std::string expected;

    [[=label("Expected {expected}")]]
    Span span;
};

int main() {
    const auto source = make_source("number = 0b102", "example");

    print(UnexpectedChar{ '2', "a binary digit (0 or 1)", { source, 13, 14 } });
}
```

Use `create_report` instead of `print` to get the `Report` itself.

| Annotation                          | Belongs to                   | Meaning                                                   |
|-------------------------------------|------------------------------|-----------------------------------------------------------|
| `bug`, `error`, `warning` or `info` | the struct                   | Severity and message, optionally with a code in front     |
| `label`                             | a `Span` or `Spanned` member | Label at this span                                        |
| `note` and `help`                   | the struct                   | Note and help below the source, also several of them      |

- `{name}` inserts the value of a member, which can have any type with a `std::formatter`. Use `{{` and `}}` to print a brace.
- `{name:spec}` formats the value like `std::format` does with `{:spec}`, for example `{byte:#04x}` or `{ratio:.2f}`. Nested
  fields like `{name:{width}}` aren't supported.
- `Spanned<Type>` is a value together with its `Span`, like a name and where it's used. `{name}` inserts the value.
- A label, a note or a help is left out if its text uses a `std::optional` that is empty. The same applies to the label
  of such a member. The message can't use one, as it always has to exist.
- A mistake doesn't compile. For example, a wrong name results in `'{nam}' is used, but there is no member with this name`.

## Reporting Several Problems

A `DiagnosticSink` writes all reports with the same renderer to the same stream and counts them. Thus the code that finds a
problem only needs the sink, and it's easy to decide whether to continue:

```cpp
TextRenderer renderer;
DiagnosticSink sink(renderer);

sink.report(UnexpectedChar{ '2', "a binary digit (0 or 1)", { source, 13, 14 } });
sink.report(Report::Builder().severity(Severity::Warning).message("The file is very long").build());

std::cerr << sink.count(Severity::Warning) << " warnings\n";
if (sink.has_errors()) return 1;
```

Every report is written immediately to `std::cerr`, or to another stream with `DiagnosticSink sink(renderer, std::cout)`. Both
`Severity::Error` and `Severity::Bug` count as errors. The renderer and the stream have to outlive the sink.

A filter can change the severity of a report or ignore it, for example for command line options:

```cpp
sink.set_filter([](const Report& report) -> std::optional<Severity> {
    if (report.code() == "W1") return std::nullopt;                     // Ignore it
    if (report.severity() == Severity::Warning) return Severity::Error; // Treat warnings as errors
    return report.severity();
});
```

## Other Output Formats

`print` is a shortcut for the `TextRenderer`. The `JsonRenderer` writes every report as a JSON object on its own line, so that
other tools can read it:

```cpp
JsonRenderer json;
json.render(report, std::cout);
```

```json
{"severity":"error","code":"E1002","message":"Unexpected character '2'","labels":[{"text":"Expected a binary digit (0 or 1)","path":"example","start":{"line":0,"column":13,"index":13},"end":{"line":0,"column":14,"index":14}}],"notes":[],"helps":[]}
```

Use `JsonRenderer json(2)` to get an indented object over several lines instead, which is easier to read.

Lines, columns and indices are 0-based, and the end is exclusive. The column is the visual one, while the index is the exact
byte in the source.

Implement `IReportRenderer` to support another format. A renderer can be used for any number of reports:

```cpp
class MyRenderer final : public IReportRenderer {
public:
    void render(const Report& report, std::ostream& stream) override {
        stream << report.message() << "\n";
    }
};

MyRenderer renderer;
renderer.render(report, std::cout);
```

## License

This project is licensed under the MIT License, see the [LICENSE](LICENSE.txt) file for details.
