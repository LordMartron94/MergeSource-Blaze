file(GLOB_RECURSE blaze_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

if(blaze_sources)
    add_library(blaze SHARED ${blaze_sources})
    target_include_directories(blaze PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(blaze PRIVATE MergeSource::Options PUBLIC Nexus::Nexus)

    if(UNIX)
        target_link_libraries(blaze PUBLIC m)
    endif()
else()
    add_library(blaze INTERFACE)
    target_include_directories(blaze INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(blaze INTERFACE Nexus::Nexus)

    if(UNIX)
        target_link_libraries(blaze INTERFACE m)
    endif()
endif()

add_library(Blaze::Blaze ALIAS blaze)