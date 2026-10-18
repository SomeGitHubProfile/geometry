add_library(geometry_presentation INTERFACE)

add_library(geometry::presentation ALIAS geometry_presentation)

target_link_libraries(geometry_presentation INTERFACE geometry::application)
