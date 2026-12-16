file(GLOB_RECURSE blaze_tensor_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_library(blaze_tensor SHARED ${blaze_tensor_sources})
add_library(Blaze::Tensor ALIAS blaze_tensor)

target_include_directories(blaze_tensor PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(blaze_tensor
    PRIVATE ${blaze_project_options}
    PUBLIC Nexus::Nexus Blaze::Blaze
)

if(BUILD_TESTING)
    foreach(system IN ITEMS tensor network tape)
        add_executable(blaze_${system}_tests tests/b_${system}_tests.c)
        target_link_libraries(blaze_${system}_tests PRIVATE ${blaze_project_options} Blaze::Tensor)
        add_test(NAME blaze_${system}_tests COMMAND blaze_${system}_tests)
    endforeach()
endif()
