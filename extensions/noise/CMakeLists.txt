file(GLOB_RECURSE blaze_noise_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_library(blaze_noise SHARED ${blaze_noise_sources})
add_library(Blaze::Noise ALIAS blaze_noise)

target_include_directories(blaze_noise PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(blaze_noise
    PRIVATE ${blaze_project_options}
    PUBLIC Nexus::Nexus Blaze::Blaze
)

add_executable(blaze_voronoi_diagram_benchmark EXCLUDE_FROM_ALL benchmarks/b_voronoi_diagram_benchmark.c)
target_link_libraries(blaze_voronoi_diagram_benchmark PRIVATE ${blaze_project_options} Blaze::Noise)

if(BUILD_TESTING)
    add_executable(blaze_noise_tests tests/b_noise_tests.c)
    target_link_libraries(blaze_noise_tests PRIVATE ${blaze_project_options} Blaze::Noise)
    add_test(NAME blaze_noise_tests COMMAND blaze_noise_tests)
    set_tests_properties(blaze_noise_tests PROPERTIES TIMEOUT 30)

    add_executable(blaze_noise_nd_tests tests/b_noise_nd_tests.c)
    target_link_libraries(blaze_noise_nd_tests PRIVATE ${blaze_project_options} Blaze::Noise)
    add_test(NAME blaze_noise_nd_tests COMMAND blaze_noise_nd_tests)
    set_tests_properties(blaze_noise_nd_tests PROPERTIES TIMEOUT 30)

    add_executable(blaze_voronoi_diagram_tests tests/b_voronoi_diagram_tests.c)
    target_link_libraries(blaze_voronoi_diagram_tests PRIVATE ${blaze_project_options} Blaze::Noise)
    add_test(NAME blaze_voronoi_diagram_tests COMMAND blaze_voronoi_diagram_tests)
endif()
