qt_add_library(
    ui
    STATIC
    main_window.cpp
    include/geometry/ui/main_window.hpp
)

add_library(geometry::ui ALIAS ui)

target_include_directories(ui PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

target_link_libraries(
    ui
    PUBLIC
    Qt6::Widgets
    geometry::presentation
)
