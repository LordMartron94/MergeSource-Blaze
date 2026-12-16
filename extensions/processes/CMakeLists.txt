file(GLOB_RECURSE blaze_processes_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_library(blaze_processes SHARED ${blaze_processes_sources})
add_library(Blaze::Processes ALIAS blaze_processes)

target_include_directories(blaze_processes PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(blaze_processes
    PRIVATE ${blaze_project_options}
    PUBLIC Nexus::Nexus Blaze::Blaze
)

if(BUILD_TESTING)
    foreach(system IN ITEMS hmm kalman series chain mdp semimarkov ctmc)
        add_executable(blaze_${system}_tests tests/b_${system}_tests.c)
        target_link_libraries(blaze_${system}_tests PRIVATE ${blaze_project_options} Blaze::Processes)
        add_test(NAME blaze_${system}_tests COMMAND blaze_${system}_tests)
        set_tests_properties(blaze_${system}_tests PROPERTIES TIMEOUT 30)
    endforeach()

    add_executable(blaze_markov_tests tests/b_markov_tests.c)
    target_link_libraries(blaze_markov_tests PRIVATE ${blaze_project_options} Blaze::Processes)
    add_test(NAME blaze_markov_tests COMMAND blaze_markov_tests)
    set_tests_properties(blaze_markov_tests PROPERTIES TIMEOUT 30)

    add_executable(blaze_markov_analysis_tests tests/b_markov_analysis_tests.c)
    target_link_libraries(blaze_markov_analysis_tests PRIVATE ${blaze_project_options} Blaze::Processes)
    add_test(NAME blaze_markov_analysis_tests COMMAND blaze_markov_analysis_tests)
    set_tests_properties(blaze_markov_analysis_tests PROPERTIES TIMEOUT 30)

    add_executable(blaze_markov_sequence_tests tests/b_markov_sequence_tests.c)
    target_link_libraries(blaze_markov_sequence_tests PRIVATE ${blaze_project_options} Blaze::Processes)
    add_test(NAME blaze_markov_sequence_tests COMMAND blaze_markov_sequence_tests)
    set_tests_properties(blaze_markov_sequence_tests PROPERTIES TIMEOUT 30)
endif()
