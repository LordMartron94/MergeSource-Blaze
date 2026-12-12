file(GLOB_RECURSE blaze_exact_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_library(blaze_exact SHARED ${blaze_exact_sources})
add_library(Blaze::Exact ALIAS blaze_exact)

target_include_directories(blaze_exact PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(blaze_exact
    PRIVATE MergeSource::Options
    PUBLIC Nexus::Nexus Blaze::Blaze
)

if(BUILD_TESTING)
    foreach(system IN ITEMS integer number rational fraction)
        add_executable(blaze_${system}_tests tests/b_${system}_tests.c)
        target_link_libraries(blaze_${system}_tests PRIVATE MergeSource::Options Blaze::Exact)
        add_test(NAME blaze_${system}_tests COMMAND blaze_${system}_tests)
    endforeach()
endif()
