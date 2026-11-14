qt_add_executable(geometry main.cpp)

set_target_properties(
    geometry
    PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)

target_link_libraries(
    geometry
    PRIVATE
    geometry::application
    geometry::ui
)

if(DEV_DEPLOY_QT_RUNTIME)
    dev_deploy_runtime_qt_executable(geometry)
endif()
