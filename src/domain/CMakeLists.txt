add_library(geometry_algorithms INTERFACE)

add_library(geometry::domain ALIAS geometry_algorithms)

target_compile_features(geometry_algorithms INTERFACE cxx_std_23)
