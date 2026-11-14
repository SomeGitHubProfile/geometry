add_library(
    geometry_presentation
    STATIC
    include/geometry/presentation/convex_hull_view.hpp
    include/geometry/presentation/convex_hull_presenter.hpp
    convex_hull_presenter.cpp
)

add_library(geometry::presentation ALIAS geometry_presentation)

target_include_directories(geometry_presentation PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
target_link_libraries(geometry_presentation PUBLIC geometry::application)
