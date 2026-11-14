add_library(
    geometry_algorithms
    STATIC
    include/geometry/domain/algorithms/convex_hull.hpp
    algorithms/convex_hull/andrews_monotone_chain.cpp
)

add_library(geometry::domain ALIAS geometry_algorithms)

set_target_properties(geometry_algorithms PROPERTIES LINKER_LANGUAGE CXX)
target_include_directories(geometry_algorithms PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
target_link_libraries(
    geometry_algorithms
    PUBLIC
    geometry::maths
)
