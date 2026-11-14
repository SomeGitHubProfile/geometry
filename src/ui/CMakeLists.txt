qt_add_library(
    geometry_ui
    STATIC
    include/geometry/ui/utils/named_widget.hpp
    include/geometry/ui/convex_hull_widget/convex_hull_widgets_descriptors.hpp include/geometry/ui/convex_hull_widget/convex_hull_widget.hpp convex_hull_widget.cpp
    include/geometry/ui/main_window.hpp main_window.cpp
)

add_library(geometry::ui ALIAS geometry_ui)

target_include_directories(geometry_ui PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

target_link_libraries(
    geometry_ui
    PUBLIC
    Qt6::Widgets
    geometry::presentation
)
