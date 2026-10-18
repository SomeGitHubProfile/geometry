add_library(application INTERFACE)

add_library(geometry::application ALIAS application)

target_link_libraries(application INTERFACE geometry::domain)
