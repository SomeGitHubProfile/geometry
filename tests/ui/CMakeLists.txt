add_executable(
    geometry_ui_tests
    convex_hull_widget_tests.cpp
    main_window_tests.cpp
    test_main.cpp
)

find_package(Qt6 REQUIRED COMPONENTS Test)

target_link_libraries(
    geometry_ui_tests
    PRIVATE
    Catch2::Catch2
    Qt6::Test
    geometry::ui
)

add_test(NAME geometry_ui_tests COMMAND geometry_ui_tests)

if (DEV_DEPLOY_QT_RUNTIME)
    set_tests_properties(
        geometry_ui_tests
        PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )
    dev_deploy_runtime_qt_executable(geometry_ui_tests INCLUDE_PLUGINS qoffscreen)
else()
    set_tests_properties(
        geometry_ui_tests
        PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QPA_PLATFORM_PLUGIN_PATH=$<TARGET_FILE_DIR:Qt6::QOffscreenIntegrationPlugin>"
        ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>"
    )
endif()
