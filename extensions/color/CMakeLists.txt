file(GLOB_RECURSE blaze_color_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_library(blaze_color SHARED ${blaze_color_sources})
add_library(Blaze::Color ALIAS blaze_color)

target_include_directories(blaze_color PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(blaze_color
    PRIVATE ${blaze_project_options}
    PUBLIC Nexus::Nexus Blaze::Blaze
)

# Contrast of colour pairs read from stdin, for checking a rendered interface.
add_executable(blaze_color_contrast_tool tools/b_color_contrast.c)
target_link_libraries(blaze_color_contrast_tool PRIVATE ${blaze_project_options} Blaze::Color)

if(BUILD_TESTING)
    add_executable(blaze_color_tests tests/b_color_tests.c)
    target_link_libraries(blaze_color_tests PRIVATE ${blaze_project_options} Blaze::Color)
    add_test(NAME blaze_color_tests COMMAND blaze_color_tests)
    add_test(NAME blaze_color_contrast_tests COMMAND ${CMAKE_COMMAND} -DTOOL=$<TARGET_FILE:blaze_color_contrast_tool>
        -DWORK=${CMAKE_CURRENT_BINARY_DIR} -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/b_color_contrast_test.cmake")
endif()
