file(GLOB_RECURSE blaze_learning_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_library(blaze_learning SHARED ${blaze_learning_sources})
add_library(Blaze::Learning ALIAS blaze_learning)

target_include_directories(blaze_learning PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(blaze_learning
    PRIVATE ${blaze_project_options}
    PUBLIC Nexus::Nexus Blaze::Blaze Blaze::Optimization
)

if(BUILD_TESTING)
    foreach(test_name IN ITEMS regression pca cluster mixture neighbors bayes tree svm)
        set(test_target "blaze_${test_name}_tests")
        add_executable(${test_target} tests/b_${test_name}_tests.c)
        target_link_libraries(${test_target} PRIVATE ${blaze_project_options} Blaze::Learning)
        add_test(NAME ${test_target} COMMAND ${test_target})
        set_tests_properties(${test_target} PROPERTIES TIMEOUT 60)
    endforeach()
endif()
