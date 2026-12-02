file(GLOB_RECURSE blaze_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

if(blaze_sources)
    add_library(blaze SHARED ${blaze_sources})
    target_include_directories(blaze PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(blaze PUBLIC Nexus::Nexus)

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

add_executable(blaze_voronoi_diagram_benchmark EXCLUDE_FROM_ALL benchmarks/b_voronoi_diagram_benchmark.c)
target_link_libraries(blaze_voronoi_diagram_benchmark PRIVATE Blaze::Blaze)

if(BUILD_TESTING)
    add_executable(blaze_noise_nd_tests tests/b_noise_nd_tests.c)
    target_link_libraries(blaze_noise_nd_tests PRIVATE Blaze::Blaze)
    add_test(NAME blaze_noise_nd_tests COMMAND blaze_noise_nd_tests)
    set_tests_properties(blaze_noise_nd_tests PROPERTIES TIMEOUT 30)

    add_executable(blaze_projection_tests tests/b_projection_tests.c)
    target_link_libraries(blaze_projection_tests PRIVATE Blaze::Blaze)
    add_test(NAME blaze_projection_tests COMMAND blaze_projection_tests)

    add_executable(blaze_projection_f64_tests tests/b_projection_tests.c)
    target_link_libraries(blaze_projection_f64_tests PRIVATE Blaze::Blaze)
    target_compile_definitions(blaze_projection_f64_tests PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
    add_test(NAME blaze_projection_f64_tests COMMAND blaze_projection_f64_tests)

    add_executable(blaze_projection_32bit_alias_tests tests/b_projection_tests.c)
    target_link_libraries(blaze_projection_32bit_alias_tests PRIVATE Blaze::Blaze)
    target_compile_definitions(blaze_projection_32bit_alias_tests PRIVATE NEXUS_FORCE_32_BIT=1)
    add_test(NAME blaze_projection_32bit_alias_tests COMMAND blaze_projection_32bit_alias_tests)

    add_executable(blaze_voronoi_diagram_tests tests/b_voronoi_diagram_tests.c)
    target_link_libraries(blaze_voronoi_diagram_tests PRIVATE Blaze::Blaze)
    add_test(NAME blaze_voronoi_diagram_tests COMMAND blaze_voronoi_diagram_tests)

    add_executable(blaze_noise_tests tests/b_noise_tests.c)
    target_link_libraries(blaze_noise_tests PRIVATE Blaze::Blaze)
    add_test(NAME blaze_noise_tests COMMAND blaze_noise_tests)
    set_tests_properties(blaze_noise_tests PROPERTIES TIMEOUT 30)

    add_executable(blaze_affine_tests tests/b_affine_tests.c)
    target_link_libraries(blaze_affine_tests PRIVATE Blaze::Blaze)
    add_test(NAME blaze_affine_tests COMMAND blaze_affine_tests)

    add_executable(blaze_affine_f64_tests tests/b_affine_tests.c)
    target_link_libraries(blaze_affine_f64_tests PRIVATE Blaze::Blaze)
    target_compile_definitions(blaze_affine_f64_tests PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
    add_test(NAME blaze_affine_f64_tests COMMAND blaze_affine_f64_tests)

    add_executable(blaze_color_tests tests/b_color_tests.c)
    target_link_libraries(blaze_color_tests PRIVATE Blaze::Blaze)
    add_test(NAME blaze_color_tests COMMAND blaze_color_tests)

    foreach(vector_precision IN ITEMS 32 64)
        set(vector_test_target "blaze_vectors_f${vector_precision}_tests")
        add_executable(${vector_test_target} tests/b_vectors_tests.c)
        target_link_libraries(${vector_test_target} PRIVATE Blaze::Blaze)
        if(vector_precision EQUAL 64)
            target_compile_definitions(${vector_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
        else()
            target_compile_definitions(${vector_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=0)
        endif()
        add_test(NAME ${vector_test_target} COMMAND ${vector_test_target})

        set(lerp_test_target "blaze_lerp_f${vector_precision}_tests")
        add_executable(${lerp_test_target} tests/b_lerp_tests.c)
        target_link_libraries(${lerp_test_target} PRIVATE Blaze::Blaze)
        if(vector_precision EQUAL 64)
            target_compile_definitions(${lerp_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
        else()
            target_compile_definitions(${lerp_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=0)
        endif()
        add_test(NAME ${lerp_test_target} COMMAND ${lerp_test_target})

        set(numerics_test_target "blaze_numerics_f${vector_precision}_tests")
        add_executable(${numerics_test_target} tests/b_numerics_tests.c)

        # These tests use C99 NAN/INFINITY macros, also on strict MinGW builds.
        set_target_properties(${numerics_test_target} PROPERTIES C_STANDARD 99)

        target_link_libraries(${numerics_test_target} PRIVATE Blaze::Blaze)
        if(vector_precision EQUAL 64)
            target_compile_definitions(${numerics_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
        else()
            target_compile_definitions(${numerics_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=0)
        endif()
        add_test(NAME ${numerics_test_target} COMMAND ${numerics_test_target})
    endforeach()

    add_executable(blaze_lerp_32bit_alias_tests tests/b_lerp_tests.c)
    target_link_libraries(blaze_lerp_32bit_alias_tests PRIVATE Blaze::Blaze)
    target_compile_definitions(blaze_lerp_32bit_alias_tests PRIVATE NEXUS_FORCE_32_BIT=1)
    add_test(NAME blaze_lerp_32bit_alias_tests COMMAND blaze_lerp_32bit_alias_tests)
endif()

if(BUILD_TESTING)
    foreach(math_precision IN ITEMS 32 64)
        set(math_test_target "blaze_math_f${math_precision}_tests")
        add_executable(${math_test_target} tests/b_math_tests.c)
        target_link_libraries(${math_test_target} PRIVATE Blaze::Blaze)
        if(math_precision EQUAL 64)
            target_compile_definitions(${math_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
        else()
            target_compile_definitions(${math_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=0)
        endif()
        add_test(NAME ${math_test_target} COMMAND ${math_test_target})
    endforeach()

    add_library(blaze_math_reference_bridge SHARED EXCLUDE_FROM_ALL tests/b_math_reference_bridge.c)
    target_link_libraries(blaze_math_reference_bridge PRIVATE Blaze::Blaze)
endif()

add_executable(blaze_math_benchmark EXCLUDE_FROM_ALL benchmarks/b_math_benchmark.c)
target_link_libraries(blaze_math_benchmark PRIVATE Blaze::Blaze)
