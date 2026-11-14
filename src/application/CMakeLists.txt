add_library(
    geometry_application
    STATIC
    include/geometry/application/convex_hull_use_case.hpp
    include/geometry/application/compute_convex_hull.hpp
    compute_convex_hull.cpp
)

add_library(geometry::application ALIAS geometry_application)

target_include_directories(geometry_application PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
target_link_libraries(geometry_application PUBLIC geometry::domain)
