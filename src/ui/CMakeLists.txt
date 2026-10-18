qt_add_library(
    geometry_ui
    STATIC
    main_window.cpp
    include/geometry/ui/main_window.hpp
)

add_library(geometry::ui ALIAS geometry_ui)

target_include_directories(geometry_ui PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

target_link_libraries(
    geometry_ui
    PUBLIC
    Qt6::Widgets
    geometry::presentation
)
