### --- Project Initialization and Configuration --- ###
cmake_minimum_required(VERSION 4.2)                     # Require CMake 4.2 or later
project(pretty_diagnostics VERSION 1.0.0 LANGUAGES CXX) # Define project name, version, and language

# Use C++26 and enforce it
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

# Reflection is needed, and an older compiler would only fail with an unknown flag or confusing errors
if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_VERSION VERSION_LESS 16)
    message(FATAL_ERROR
            "GCC 16 or newer is required, but the compiler is ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}. "
            "Configure with 'cmake --preset debug --fresh', or select it with -DCMAKE_CXX_COMPILER=g++-16.")
endif()

# Option to enable/disable testing:
option(BUILD_TESTING "Enable testing" ON)
# Option to enable/disable installation:
option(MAKE_INSTALLABLE "Make the library installable" ON)
# Option to control static vs shared library
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)
# Option to update all the snapshots
option(UPDATE_SNAPSHOTS "Regenerate snapshot tests" OFF)

### --- CMake Modules for Installation and Fetching --- ###
include(CMakePackageConfigHelpers) # Helper for creating config files for package managers
include(GNUInstallDirs)            # Define standard install directories (lib, include, etc.)
include(FetchContent)              # For downloading and using external dependencies

### --- Define Library Target --- ##

# Create the main library from source file
add_library(${PROJECT_NAME}
        src/pretty_diagnostics/source.cpp
        src/pretty_diagnostics/report.cpp
        src/pretty_diagnostics/sink.cpp
        src/pretty_diagnostics/renderers/text_renderer.cpp
        src/pretty_diagnostics/renderers/json_renderer.cpp
        src/pretty_diagnostics/span.cpp
        src/pretty_diagnostics/label.cpp
        src/pretty_diagnostics/utils.cpp
        src/pretty_diagnostics/color.cpp
        src/pretty_diagnostics/glyphs.cpp
        src/pretty_diagnostics/config.cpp)
# Create an alias for the library: your_project::your_project
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

# Setup include directories for consumers and installers
target_include_directories(
        ${PROJECT_NAME}
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include> # For build tree
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)      # For install tree

# Every project that uses the library needs C++26 as well, including the flag that enables reflection in its headers
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_26)
target_compile_options(${PROJECT_NAME} PUBLIC $<$<COMPILE_LANGUAGE:CXX>:-freflection>)

# Define public headers, where a file set keeps the folders when they are installed
target_sources(${PROJECT_NAME}
        PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
        include/pretty_diagnostics/source.hpp
        include/pretty_diagnostics/report.hpp
        include/pretty_diagnostics/sink.hpp
        include/pretty_diagnostics/renderers/renderer.hpp
        include/pretty_diagnostics/renderers/text_renderer.hpp
        include/pretty_diagnostics/renderers/json_renderer.hpp
        include/pretty_diagnostics/span.hpp
        include/pretty_diagnostics/label.hpp
        include/pretty_diagnostics/utils.hpp
        include/pretty_diagnostics/color.hpp
        include/pretty_diagnostics/glyphs.hpp
        include/pretty_diagnostics/config.hpp
        include/pretty_diagnostics/annotations.hpp
        include/pretty_diagnostics/pretty_diagnostics.hpp)

# Set the properties of the resulting library
set_target_properties(${PROJECT_NAME}
        PROPERTIES
        VERSION ${PROJECT_VERSION}
        SOVERSION ${PROJECT_VERSION_MAJOR})

### --- Install Rules --- ###

if(MAKE_INSTALLABLE)
    # Install the library and its headers
    install(TARGETS ${PROJECT_NAME}
            EXPORT ${PROJECT_NAME}Targets
            LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
            ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
            RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
            FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

    # Install the target export file (for find_package)
    install(EXPORT ${PROJECT_NAME}Targets
            FILE ${PROJECT_NAME}Targets.cmake
            NAMESPACE ${PROJECT_NAME}::
            DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME})

    # Generate version file for package configuration
    write_basic_package_version_file(
            "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
            VERSION ${PROJECT_VERSION}
            COMPATIBILITY AnyNewerVersion)

    # Creates a config file for package configuration
    configure_package_config_file(
            "${CMAKE_CURRENT_SOURCE_DIR}/cmake/Config.cmake.in"
            "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
            INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME})

    # Install the generated config and config version file
    install(FILES
            "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
            "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
            DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME})
endif ()

### --- Unit Testing Setup --- ###

if(BUILD_TESTING)
    # Enable testing framework
    enable_testing()
    # Adds the test directory to the build
    add_subdirectory(tests)
endif()