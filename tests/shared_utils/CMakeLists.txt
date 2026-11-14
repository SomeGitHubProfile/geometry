add_executable(
    geometry_shared_utils_tests
)

target_link_libraries(
    geometry_shared_utils_tests
    PRIVATE
    Catch2::Catch2WithMain
    geometry::shared_utils
)

catch_discover_tests(geometry_shared_utils_tests)
