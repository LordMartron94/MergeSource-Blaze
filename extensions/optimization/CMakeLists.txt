file(GLOB_RECURSE blaze_optimization_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_library(blaze_optimization SHARED ${blaze_optimization_sources})
add_library(Blaze::Optimization ALIAS blaze_optimization)

target_include_directories(blaze_optimization PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(blaze_optimization
    PRIVATE ${blaze_project_options}
    PUBLIC Nexus::Nexus Blaze::Blaze
)

if(BUILD_TESTING)
    add_executable(blaze_optimization_tests tests/b_optimization_tests.c)
    target_link_libraries(blaze_optimization_tests PRIVATE ${blaze_project_options} Blaze::Optimization)
    add_test(NAME blaze_optimization_tests COMMAND blaze_optimization_tests)
    set_tests_properties(blaze_optimization_tests PROPERTIES TIMEOUT 30)

    foreach(system IN ITEMS program annealing)
        add_executable(blaze_${system}_tests tests/b_${system}_tests.c)
        target_link_libraries(blaze_${system}_tests PRIVATE ${blaze_project_options} Blaze::Optimization)
        add_test(NAME blaze_${system}_tests COMMAND blaze_${system}_tests)
        set_tests_properties(blaze_${system}_tests PROPERTIES TIMEOUT 30)
    endforeach()

    add_executable(blaze_minimize_tests tests/b_minimize_tests.c)
    target_link_libraries(blaze_minimize_tests PRIVATE ${blaze_project_options} Blaze::Optimization)
    add_test(NAME blaze_minimize_tests COMMAND blaze_minimize_tests)
    set_tests_properties(blaze_minimize_tests PROPERTIES TIMEOUT 60)
endif()
