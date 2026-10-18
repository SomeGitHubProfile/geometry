qt_add_executable(geometry main.cpp)

target_link_libraries(geometry PRIVATE geometry::ui)

set_target_properties(
    geometry
    PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
