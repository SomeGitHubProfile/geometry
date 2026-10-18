cmake_minimum_required(VERSION 3.25)

project(
    geometry
    VERSION 0.1.0
    LANGUAGES CXX
)

# Project-wide defaults for C++ compilation
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Generate compile_commands.json for tooling such as clang-tidy
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Allow configuring the non-Qt layers without installing Qt
option(
    QT_UI_ENABLED
    "Building the Qt desktop application"
    ON
)

# Architecture layers
add_subdirectory(src/domain)
add_subdirectory(src/application)
add_subdirectory(src/presentation)

# Qt is required only when building the desktop application
if(QT_UI_ENABLED)
    find_package(Qt6 6.8 REQUIRED COMPONENTS Widgets)

    qt_standard_project_setup()

    add_subdirectory(src/ui)
    add_subdirectory(src/app)
endif()
