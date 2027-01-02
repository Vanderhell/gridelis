cmake_minimum_required(VERSION 3.16)
project(Gridelis VERSION 0.2.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(GRIDELIS_BUILD_TESTS "Build Gridelis validation tests" OFF)
option(GRIDELIS_BUILD_EXAMPLES "Build Gridelis examples" OFF)
option(GRIDELIS_STRICT_WARNINGS "Treat compiler warnings as errors on Gridelis targets" ON)

function(gridelis_apply_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
        if(GRIDELIS_STRICT_WARNINGS)
            target_compile_options(${target} PRIVATE /WX)
        endif()
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
        if(GRIDELIS_STRICT_WARNINGS)
            target_compile_options(${target} PRIVATE -Werror)
        endif()
    endif()
endfunction()

add_library(gridelis STATIC
    src/gridelis_grid_chebyshev_distance_u32.c
    src/gridelis_grid_coords_2d_u32.c
    src/gridelis_grid_index_2d_u32.c
    src/gridelis_grid_manhattan_distance_u32.c
    src/gridelis_grid_neighbor4_u32.c
    src/gridelis_grid_neighbor8_u32.c
    src/gridelis_grid_octile_distance_q.c
    src/gridelis_grid_spiral_coords_i32.c
    src/gridelis_grid_spiral_index_u32.c
    src/gridelis_grid_wrap_coords_i32.c
    src/gridelis_hilbert2_coords_u32.c
    src/gridelis_hilbert2_index_u32.c
    src/gridelis_layout_grid_cell_i32.c
    src/gridelis_layout_grid_span_i32.c
    src/gridelis_octree_path_decode_u32.c
    src/gridelis_octree_path_encode_u32.c
    src/gridelis_quadtree_path_decode_u32.c
    src/gridelis_quadtree_path_encode_u32.c
    src/gridelis_snap_to_grid_i32.c
    src/gridelis_tile_neighbor6_3d_u32.c)
add_library(Gridelis::Gridelis ALIAS gridelis)
set_target_properties(gridelis PROPERTIES
    EXPORT_NAME Gridelis C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
target_compile_features(gridelis PUBLIC c_std_99)
target_include_directories(gridelis PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
gridelis_apply_warnings(gridelis)

if(GRIDELIS_BUILD_EXAMPLES)
    add_executable(gridelis_example_minimal examples/minimal.c)
    target_link_libraries(gridelis_example_minimal PRIVATE Gridelis::Gridelis)
    set_target_properties(gridelis_example_minimal PROPERTIES
        C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
    gridelis_apply_warnings(gridelis_example_minimal)
endif()

if(GRIDELIS_BUILD_TESTS)
    enable_testing()
    enable_language(CXX)
    set(GRIDELIS_BEHAVIOR_TESTS
        missing_api_coverage
        test_grid_neighbor4_u32_test
        test_grid_neighbor8_u32_test
        test_grid_octile_distance_q_test_octile
        test_grid_spiral_index_u32_test_spiral
        test_grid_wrap_coords_i32_test_wrap
        test_hilbert2_index_u32_test_hilbert
        test_octree_path_decode_u32_test_octree_path_decode
        test_octree_path_encode_u32_test_octree_path_encode
        test_quadtree_path_decode_u32_test_quadtree_path_decode
        test_quadtree_path_encode_u32_test_quadtree_path_encode
        test_snap_to_grid_i32_test_basic
        test_tile_neighbor6_3d_u32_test_tile_neighbor6_3d_u32)
    set(test_index 0)
    foreach(test_name IN LISTS GRIDELIS_BEHAVIOR_TESTS)
        math(EXPR test_index "${test_index} + 1")
        set(test_target "gridelis_t${test_index}")
        add_executable(${test_target} tests/${test_name}.c)
        target_link_libraries(${test_target} PRIVATE Gridelis::Gridelis)
        set_target_properties(${test_target} PROPERTIES
            C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
        gridelis_apply_warnings(${test_target})
        if(MSVC)
            target_compile_options(${test_target} PRIVATE /UNDEBUG)
        else()
            target_compile_options(${test_target} PRIVATE -UNDEBUG)
        endif()
        add_test(NAME gridelis.${test_name} COMMAND ${test_target})
    endforeach()

    set(GRIDELIS_PUBLIC_HEADERS
        grid/chebyshev_distance_u32.h grid/coords_2d_u32.h grid/index_2d_u32.h
        grid/manhattan_distance_u32.h grid/neighbor4_u32.h grid/neighbor8_u32.h
        grid/octile_distance_q.h grid/wrap_coords_i32.h grid/snap_to_grid_i32.h
        grid/tile_neighbor6_3d_u32.h layout/grid_cell_i32.h layout/grid_span_i32.h
        curves/spiral_coords_i32.h curves/spiral_index_u32.h
        curves/hilbert2_coords_u32.h curves/hilbert2_index_u32.h
        trees/quadtree_path_encode_u32.h trees/quadtree_path_decode_u32.h
        trees/octree_path_encode_u32.h trees/octree_path_decode_u32.h)
    foreach(header IN LISTS GRIDELIS_PUBLIC_HEADERS)
        string(REPLACE "/" "_" header_test_name "${header}")
        string(REPLACE ".h" "" header_test_name "${header_test_name}")
        set(header_source "${CMAKE_CURRENT_BINARY_DIR}/header_${header_test_name}.c")
        file(WRITE "${header_source}" "#include <gridelis/${header}>\nint main(void) { return 0; }\n")
        add_executable(gridelis_header_${header_test_name} "${header_source}")
        target_link_libraries(gridelis_header_${header_test_name} PRIVATE Gridelis::Gridelis)
        set_target_properties(gridelis_header_${header_test_name} PROPERTIES
            C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
        gridelis_apply_warnings(gridelis_header_${header_test_name})
        add_test(NAME gridelis.header.${header_test_name} COMMAND gridelis_header_${header_test_name})
    endforeach()
    set(GRIDELIS_CPP_SMOKE "")
    foreach(header IN LISTS GRIDELIS_PUBLIC_HEADERS)
        string(APPEND GRIDELIS_CPP_SMOKE "#include <gridelis/${header}>\n")
    endforeach()
    string(APPEND GRIDELIS_CPP_SMOKE "int main() { return 0; }\n")
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/headers_cpp.cpp" "${GRIDELIS_CPP_SMOKE}")
    add_executable(gridelis_headers_cpp "${CMAKE_CURRENT_BINARY_DIR}/headers_cpp.cpp")
    target_link_libraries(gridelis_headers_cpp PRIVATE Gridelis::Gridelis)
    gridelis_apply_warnings(gridelis_headers_cpp)
    add_test(NAME gridelis.headers_cpp COMMAND gridelis_headers_cpp)
endif()

install(TARGETS gridelis EXPORT GridelisTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(FILES LICENSE NOTICE DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/${PROJECT_NAME})
install(EXPORT GridelisTargets FILE GridelisTargets.cmake NAMESPACE Gridelis::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Gridelis)
configure_package_config_file(cmake/GridelisConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/GridelisConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Gridelis)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/GridelisConfigVersion.cmake
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/GridelisConfig.cmake
              ${CMAKE_CURRENT_BINARY_DIR}/GridelisConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Gridelis)
