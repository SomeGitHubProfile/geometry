set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${EXE_OUTPUT_DIR}/tests")

if(QT_UI_ENABLED)
    add_subdirectory(ui)
endif()
