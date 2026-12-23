cmake_minimum_required(VERSION 3.20)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(Blaze LANGUAGES C)
    if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
        message(FATAL_ERROR "Use an out-of-source build: cmake -S . -B build")
    endif()
    if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
        set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build configuration" FORCE)
    endif()
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
    include(CTest)
endif()

set(CMAKE_C_STANDARD 90)
set(CMAKE_C_STANDARD_REQUIRED ON)
# GCC rejects // comments under -std=c90 (see CONVENTIONS.md, Language).
if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
    set(CMAKE_C_EXTENSIONS ON)
else()
    set(CMAKE_C_EXTENSIONS OFF)
endif()

set(blaze_project_options)
if(TARGET MergeSource::Options)
    set(blaze_project_options MergeSource::Options)
endif()

# MergeSource discovers Blaze before Nexus and supplies that target later.
if(NOT TARGET Nexus::Nexus AND NOT TARGET MergeSource::Options)
    set(BLAZE_NEXUS_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../nexus" CACHE PATH "Nexus source directory")
    if(NOT EXISTS "${BLAZE_NEXUS_SOURCE_DIR}/CMakeLists.txt")
        message(FATAL_ERROR "Nexus is required: clone it beside Blaze as nexus, or set BLAZE_NEXUS_SOURCE_DIR")
    endif()
    add_subdirectory("${BLAZE_NEXUS_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/nexus")
endif()

# The backend behind the matrix product, the factorisations and the fast spectral routines. The API is the
# same in both; OpenBLAS builds are faster and give results that differ from native ones in their last bits.
set(BLAZE_BACKEND "native" CACHE STRING "Blaze backend: native or openblas")
set_property(CACHE BLAZE_BACKEND PROPERTY STRINGS native openblas)
set(BLAZE_OPENBLAS_SOURCE_DIR "${PROJECT_SOURCE_DIR}/external/OpenBLAS" CACHE PATH "OpenBLAS source to build for the openblas backend")
set(BLAZE_OPENBLAS_OPTIONS "" CACHE STRING "Extra CMake arguments for that OpenBLAS build, such as -DDYNAMIC_ARCH=1")
set(BLAZE_OPENBLAS_LIBRARIES "" CACHE STRING "Installed CBLAS and LAPACKE libraries to link instead of building OpenBLAS")
set(BLAZE_OPENBLAS_INCLUDE_DIRS "" CACHE STRING "Where their cblas.h and lapacke.h are")

file(GLOB_RECURSE blaze_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

if(NOT BLAZE_BACKEND STREQUAL "openblas")
    if(NOT BLAZE_BACKEND STREQUAL "native")
        message(FATAL_ERROR "BLAZE_BACKEND must be native or openblas, not ${BLAZE_BACKEND}")
    endif()
    list(FILTER blaze_sources EXCLUDE REGEX "/b_backend_openblas\\.c$")
endif()

if(blaze_sources)
    add_library(blaze SHARED ${blaze_sources})
    target_include_directories(blaze PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(blaze PRIVATE ${blaze_project_options} PUBLIC Nexus::Nexus)

    # The unfused array kernels promise a rounding after every operation.
    set_source_files_properties(src/b_kernel.c src/b_kernel_platform_x86.c PROPERTIES COMPILE_OPTIONS "-ffp-contract=off")

    if(UNIX)
        target_link_libraries(blaze PUBLIC m)
    endif()

    if(BLAZE_BACKEND STREQUAL "openblas")
        target_compile_definitions(blaze PRIVATE BLAZE_BACKEND_OPENBLAS=1)

        if(BLAZE_OPENBLAS_LIBRARIES)
            target_include_directories(blaze SYSTEM PRIVATE ${BLAZE_OPENBLAS_INCLUDE_DIRS})
            target_link_libraries(blaze PRIVATE ${BLAZE_OPENBLAS_LIBRARIES})
        else()
            if(NOT EXISTS "${BLAZE_OPENBLAS_SOURCE_DIR}/CMakeLists.txt")
                message(FATAL_ERROR "No OpenBLAS source at ${BLAZE_OPENBLAS_SOURCE_DIR}: initialise the submodule, or set BLAZE_OPENBLAS_SOURCE_DIR or BLAZE_OPENBLAS_LIBRARIES")
            endif()

            # Built apart, so its flags and Blaze's never mix. One thread, safe to call from several.
            include(ExternalProject)
            set(blaze_openblas_prefix "${CMAKE_CURRENT_BINARY_DIR}/openblas/install")
            set(blaze_openblas_library "${blaze_openblas_prefix}/lib/libopenblas.a")
            ExternalProject_Add(blaze_openblas
                SOURCE_DIR "${BLAZE_OPENBLAS_SOURCE_DIR}"
                BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/openblas/build"
                CMAKE_ARGS
                    -DCMAKE_BUILD_TYPE=Release
                    -DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}
                    -DCMAKE_INSTALL_PREFIX=${blaze_openblas_prefix}
                    -DCMAKE_INSTALL_LIBDIR=lib
                    -DCMAKE_POSITION_INDEPENDENT_CODE=ON
                    -DBUILD_SHARED_LIBS=OFF
                    -DBUILD_STATIC_LIBS=ON
                    -DBUILD_TESTING=OFF
                    -DNOFORTRAN=1
                    -DUSE_THREAD=0
                    -DUSE_LOCKING=1
                    ${BLAZE_OPENBLAS_OPTIONS}
                BUILD_BYPRODUCTS "${blaze_openblas_library}"
            )
            add_dependencies(blaze blaze_openblas)
            target_include_directories(blaze SYSTEM PRIVATE "${blaze_openblas_prefix}/include/openblas")
            target_link_libraries(blaze PRIVATE "${blaze_openblas_library}")
            # Its symbols stay inside libblaze, so another BLAS in the same process is not disturbed.
            target_link_options(blaze PRIVATE "LINKER:--exclude-libs,libopenblas.a")
        endif()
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

if(BUILD_TESTING)
    foreach(factor_precision IN ITEMS 32 64)
        set(factor_test_target "blaze_matrixnd_factor_f${factor_precision}_tests")
        add_executable(${factor_test_target} tests/b_matrixnd_factor_tests.c)
        target_link_libraries(${factor_test_target} PRIVATE ${blaze_project_options} Blaze::Blaze)
        if(factor_precision EQUAL 64)
            target_compile_definitions(${factor_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
        else()
            target_compile_definitions(${factor_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=0)
        endif()
        add_test(NAME ${factor_test_target} COMMAND ${factor_test_target})
    endforeach()

    foreach(spectral_precision IN ITEMS 32 64)
        set(spectral_test_target "blaze_matrixnd_spectral_f${spectral_precision}_tests")
        add_executable(${spectral_test_target} tests/b_matrixnd_spectral_tests.c)
        target_link_libraries(${spectral_test_target} PRIVATE ${blaze_project_options} Blaze::Blaze)
        if(spectral_precision EQUAL 64)
            target_compile_definitions(${spectral_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
        else()
            target_compile_definitions(${spectral_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=0)
        endif()
        add_test(NAME ${spectral_test_target} COMMAND ${spectral_test_target})
    endforeach()

    foreach(sparse_precision IN ITEMS 32 64)
        set(sparse_test_target "blaze_sparse_f${sparse_precision}_tests")
        add_executable(${sparse_test_target} tests/b_sparse_tests.c)
        target_link_libraries(${sparse_test_target} PRIVATE ${blaze_project_options} Blaze::Blaze)
        if(sparse_precision EQUAL 64)
            target_compile_definitions(${sparse_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
        else()
            target_compile_definitions(${sparse_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=0)
        endif()
        add_test(NAME ${sparse_test_target} COMMAND ${sparse_test_target})
    endforeach()

    foreach(special_precision IN ITEMS 32 64)
        set(special_test_target "blaze_numerics_special_f${special_precision}_tests")
        add_executable(${special_test_target} tests/b_numerics_special_tests.c)
        target_link_libraries(${special_test_target} PRIVATE ${blaze_project_options} Blaze::Blaze)
        if(special_precision EQUAL 64)
            target_compile_definitions(${special_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
        else()
            target_compile_definitions(${special_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=0)
        endif()
        add_test(NAME ${special_test_target} COMMAND ${special_test_target})
    endforeach()

    foreach(dense_precision IN ITEMS 32 64)
        set(dense_test_target "blaze_matrixnd_dense_f${dense_precision}_tests")
        add_executable(${dense_test_target} tests/b_matrixnd_dense_tests.c)
        target_link_libraries(${dense_test_target} PRIVATE ${blaze_project_options} Blaze::Blaze)
        if(dense_precision EQUAL 64)
            target_compile_definitions(${dense_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
        else()
            target_compile_definitions(${dense_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=0)
        endif()
        add_test(NAME ${dense_test_target} COMMAND ${dense_test_target})
    endforeach()

    add_executable(blaze_kernel_tests tests/b_kernel_tests.c)
    target_link_libraries(blaze_kernel_tests PRIVATE ${blaze_project_options} Blaze::Blaze)
    add_test(NAME blaze_kernel_tests COMMAND blaze_kernel_tests)

    # The same tests against the portable code, which a processor with AVX2 would otherwise never run.
    add_executable(blaze_kernel_portable_tests tests/b_kernel_tests.c src/b_kernel.c src/b_kernel_platform_x86.c)
    target_include_directories(blaze_kernel_portable_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(blaze_kernel_portable_tests PRIVATE ${blaze_project_options} Nexus::Nexus)
    target_compile_definitions(blaze_kernel_portable_tests PRIVATE BLAZE_KERNEL_PORTABLE_ONLY=1)
    if(UNIX)
        target_link_libraries(blaze_kernel_portable_tests PRIVATE m)
    endif()
    add_test(NAME blaze_kernel_portable_tests COMMAND blaze_kernel_portable_tests)

    add_executable(blaze_projection_tests tests/b_projection_tests.c)
    target_link_libraries(blaze_projection_tests PRIVATE ${blaze_project_options} Blaze::Blaze)
    add_test(NAME blaze_projection_tests COMMAND blaze_projection_tests)

    add_executable(blaze_projection_f64_tests tests/b_projection_tests.c)
    target_link_libraries(blaze_projection_f64_tests PRIVATE ${blaze_project_options} Blaze::Blaze)
    target_compile_definitions(blaze_projection_f64_tests PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
    add_test(NAME blaze_projection_f64_tests COMMAND blaze_projection_f64_tests)

    add_executable(blaze_projection_32bit_alias_tests tests/b_projection_tests.c)
    target_link_libraries(blaze_projection_32bit_alias_tests PRIVATE ${blaze_project_options} Blaze::Blaze)
    target_compile_definitions(blaze_projection_32bit_alias_tests PRIVATE NEXUS_FORCE_32_BIT=1)
    add_test(NAME blaze_projection_32bit_alias_tests COMMAND blaze_projection_32bit_alias_tests)

    add_executable(blaze_affine_tests tests/b_affine_tests.c)
    target_link_libraries(blaze_affine_tests PRIVATE ${blaze_project_options} Blaze::Blaze)
    add_test(NAME blaze_affine_tests COMMAND blaze_affine_tests)

    add_executable(blaze_affine_f64_tests tests/b_affine_tests.c)
    target_link_libraries(blaze_affine_f64_tests PRIVATE ${blaze_project_options} Blaze::Blaze)
    target_compile_definitions(blaze_affine_f64_tests PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
    add_test(NAME blaze_affine_f64_tests COMMAND blaze_affine_f64_tests)

    add_executable(blaze_geometry_tests tests/b_geometry_tests.c)
    target_link_libraries(blaze_geometry_tests PRIVATE ${blaze_project_options} Blaze::Blaze)
    add_test(NAME blaze_geometry_tests COMMAND blaze_geometry_tests)

    add_executable(blaze_geometry_f64_tests tests/b_geometry_tests.c)
    target_link_libraries(blaze_geometry_f64_tests PRIVATE ${blaze_project_options} Blaze::Blaze)
    target_compile_definitions(blaze_geometry_f64_tests PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
    add_test(NAME blaze_geometry_f64_tests COMMAND blaze_geometry_f64_tests)

    add_executable(blaze_special_tests tests/b_special_tests.c)
    target_link_libraries(blaze_special_tests PRIVATE ${blaze_project_options} Blaze::Blaze)
    add_test(NAME blaze_special_tests COMMAND blaze_special_tests)

    add_executable(blaze_special_f64_tests tests/b_special_tests.c)
    target_link_libraries(blaze_special_f64_tests PRIVATE ${blaze_project_options} Blaze::Blaze)
    target_compile_definitions(blaze_special_f64_tests PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
    add_test(NAME blaze_special_f64_tests COMMAND blaze_special_f64_tests)

    foreach(vector_precision IN ITEMS 32 64)
        set(vector_test_target "blaze_vectors_f${vector_precision}_tests")
        add_executable(${vector_test_target} tests/b_vectors_tests.c)
        target_link_libraries(${vector_test_target} PRIVATE ${blaze_project_options} Blaze::Blaze)
        if(vector_precision EQUAL 64)
            target_compile_definitions(${vector_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
        else()
            target_compile_definitions(${vector_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=0)
        endif()
        add_test(NAME ${vector_test_target} COMMAND ${vector_test_target})

        set(lerp_test_target "blaze_lerp_f${vector_precision}_tests")
        add_executable(${lerp_test_target} tests/b_lerp_tests.c)
        target_link_libraries(${lerp_test_target} PRIVATE ${blaze_project_options} Blaze::Blaze)
        if(vector_precision EQUAL 64)
            target_compile_definitions(${lerp_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
        else()
            target_compile_definitions(${lerp_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=0)
        endif()
        add_test(NAME ${lerp_test_target} COMMAND ${lerp_test_target})

        set(numerics_test_target "blaze_numerics_f${vector_precision}_tests")
        add_executable(${numerics_test_target} tests/b_numerics_tests.c)
        set_target_properties(${numerics_test_target} PROPERTIES C_STANDARD 99)
        target_link_libraries(${numerics_test_target} PRIVATE ${blaze_project_options} Blaze::Blaze)
        if(vector_precision EQUAL 64)
            target_compile_definitions(${numerics_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
        else()
            target_compile_definitions(${numerics_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=0)
        endif()
        add_test(NAME ${numerics_test_target} COMMAND ${numerics_test_target})
    endforeach()

    add_executable(blaze_lerp_32bit_alias_tests tests/b_lerp_tests.c)
    target_link_libraries(blaze_lerp_32bit_alias_tests PRIVATE ${blaze_project_options} Blaze::Blaze)
    target_compile_definitions(blaze_lerp_32bit_alias_tests PRIVATE NEXUS_FORCE_32_BIT=1)
    add_test(NAME blaze_lerp_32bit_alias_tests COMMAND blaze_lerp_32bit_alias_tests)
endif()

if(BUILD_TESTING)
    foreach(math_precision IN ITEMS 32 64)
        set(math_test_target "blaze_math_f${math_precision}_tests")
        add_executable(${math_test_target} tests/b_math_tests.c)
        target_link_libraries(${math_test_target} PRIVATE ${blaze_project_options} Blaze::Blaze)
        if(math_precision EQUAL 64)
            target_compile_definitions(${math_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=1)
        else()
            target_compile_definitions(${math_test_target} PRIVATE NEXUS_FLOAT_DOUBLE_PRECISION=0)
        endif()
        add_test(NAME ${math_test_target} COMMAND ${math_test_target})
    endforeach()

    add_library(blaze_math_reference_bridge SHARED EXCLUDE_FROM_ALL tests/b_math_reference_bridge.c)
    target_link_libraries(blaze_math_reference_bridge PRIVATE ${blaze_project_options} Blaze::Blaze)
endif()


add_executable(blaze_math_benchmark EXCLUDE_FROM_ALL benchmarks/b_math_benchmark.c)
target_link_libraries(blaze_math_benchmark PRIVATE ${blaze_project_options} Blaze::Blaze)

add_executable(blaze_kernel_benchmark EXCLUDE_FROM_ALL benchmarks/b_kernel_benchmark.c)
target_link_libraries(blaze_kernel_benchmark PRIVATE ${blaze_project_options} Blaze::Blaze)

# Optional domains. The core never depends on them; link only what is used.
add_subdirectory(extensions/color)
add_subdirectory(extensions/noise)
add_subdirectory(extensions/statistics)
add_subdirectory(extensions/optimization)
add_subdirectory(extensions/learning)
add_subdirectory(extensions/processes)
add_subdirectory(extensions/tensor)
add_subdirectory(extensions/signal)
add_subdirectory(extensions/exact)
