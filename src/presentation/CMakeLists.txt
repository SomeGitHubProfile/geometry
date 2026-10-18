add_library(presentation INTERFACE)

add_library(geometry::presentation ALIAS presentation)

target_link_libraries(presentation INTERFACE geometry::application)
