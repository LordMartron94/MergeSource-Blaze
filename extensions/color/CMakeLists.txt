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

if(BUILD_TESTING)
    add_executable(blaze_color_tests tests/b_color_tests.c)
    target_link_libraries(blaze_color_tests PRIVATE ${blaze_project_options} Blaze::Color)
    add_test(NAME blaze_color_tests COMMAND blaze_color_tests)
endif()
