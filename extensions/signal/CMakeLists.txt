file(GLOB_RECURSE blaze_signal_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_library(blaze_signal SHARED ${blaze_signal_sources})
add_library(Blaze::Signal ALIAS blaze_signal)

target_include_directories(blaze_signal PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(blaze_signal
    PRIVATE ${blaze_project_options}
    PUBLIC Nexus::Nexus Blaze::Blaze
)

if(BUILD_TESTING)
    foreach(system IN ITEMS fourier convolution filter spectrum)
        add_executable(blaze_${system}_tests tests/b_${system}_tests.c)
        target_link_libraries(blaze_${system}_tests PRIVATE ${blaze_project_options} Blaze::Signal)
        add_test(NAME blaze_${system}_tests COMMAND blaze_${system}_tests)
    endforeach()
endif()
