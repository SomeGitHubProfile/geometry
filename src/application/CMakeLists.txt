add_library(geometry_application INTERFACE)

add_library(geometry::application ALIAS geometry_application)

target_link_libraries(geometry_application INTERFACE geometry::domain)
