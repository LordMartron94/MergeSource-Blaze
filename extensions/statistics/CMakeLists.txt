file(GLOB_RECURSE blaze_statistics_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_library(blaze_statistics SHARED ${blaze_statistics_sources})
add_library(Blaze::Statistics ALIAS blaze_statistics)

target_include_directories(blaze_statistics PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(blaze_statistics
    PRIVATE ${blaze_project_options}
    PUBLIC Nexus::Nexus Blaze::Blaze
)

if(BUILD_TESTING)
    foreach(precision IN ITEMS 32 64)
        set(test_target "blaze_statistics_f${precision}_tests")
        add_executable(${test_target} tests/b_statistics_tests.c)
        target_link_libraries(${test_target} PRIVATE ${blaze_project_options} Blaze::Statistics)
        if(precision EQUAL 64)
            target_compile_definitions(${test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
        else()
            target_compile_definitions(${test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=0)
        endif()
        add_test(NAME ${test_target} COMMAND ${test_target})
    endforeach()

    foreach(precision IN ITEMS 32 64)
        set(test_target "blaze_probability_distribution_f${precision}_tests")
        add_executable(${test_target} tests/b_probability_distribution_tests.c)
        target_link_libraries(${test_target} PRIVATE ${blaze_project_options} Blaze::Statistics)
        if(precision EQUAL 64)
            target_compile_definitions(${test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
        else()
            target_compile_definitions(${test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=0)
        endif()
        add_test(NAME ${test_target} COMMAND ${test_target})
    endforeach()

    foreach(system IN ITEMS inference information montecarlo metrics)
        add_executable(blaze_${system}_tests tests/b_${system}_tests.c)
        target_link_libraries(blaze_${system}_tests PRIVATE ${blaze_project_options} Blaze::Statistics)
        add_test(NAME blaze_${system}_tests COMMAND blaze_${system}_tests)
    endforeach()

    add_executable(blaze_probability_sample_tests tests/b_probability_sample_tests.c)
    target_link_libraries(blaze_probability_sample_tests PRIVATE ${blaze_project_options} Blaze::Statistics)
    add_test(NAME blaze_probability_sample_tests COMMAND blaze_probability_sample_tests)

    add_library(blaze_probability_distribution_bridge SHARED EXCLUDE_FROM_ALL tests/b_probability_distribution_bridge.c)
    target_link_libraries(blaze_probability_distribution_bridge PRIVATE ${blaze_project_options} Blaze::Statistics)
endif()
