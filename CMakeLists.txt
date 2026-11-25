cmake_minimum_required(VERSION 3.20)
project(Gridelis VERSION 0.1.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(GRIDELIS_BUILD_TESTS "Build Gridelis tests" OFF)
option(GRIDELIS_STRICT_WARNINGS "Enable strict warnings for Gridelis targets" ON)
option(GRIDELIS_BUILD_MODULE_SOURCE_CHECKS "Enable compile-only checks for preserved module sources" OFF)
option(GRIDELIS_BUILD_ARCHIVED_MODULE_TESTS "Register preserved module tests" ON)

set(GRIDELIS_SOURCES
    src/0064_snap-to-grid-i32_pc_snap_to_grid_i32.c
    src/0501_grid-index-2d-u32_pc_grid_index_2d_u32.c
    src/0502_grid-coords-2d-u32_pc_grid_coords_2d_u32.c
    src/0503_grid-neighbor4-u32_pc_grid_neighbor4_u32.c
    src/0504_grid-neighbor8-u32_pc_grid_neighbor8_u32.c
    src/0505_grid-manhattan-distance-u32_pc_grid_manhattan_distance_u32.c
    src/0506_grid-chebyshev-distance-u32_pc_grid_chebyshev_distance_u32.c
    src/0507_grid-octile-distance-q_pc_grid_octile_distance_q.c
    src/0509_grid-spiral-index-u32_pc_grid_spiral_index_u32.c
    src/0510_grid-spiral-coords-i32_pc_grid_spiral_coords_i32.c
    src/0515_hilbert2-index-u32_pc_hilbert2_index_u32.c
    src/0516_hilbert2-coords-u32_pc_hilbert2_coords_u32.c
    src/0520_grid-wrap-coords-i32_pc_grid_wrap_coords_i32.c
    src/1887_tile-neighbor6-3d-u32_pc_tile_neighbor6_3d_u32.c
    src/1895_quadtree-path-encode-u32_pc_quadtree_path_encode_u32.c
    src/1896_quadtree-path-decode-u32_pc_quadtree_path_decode_u32.c
    src/1897_octree-path-encode-u32_pc_octree_path_encode_u32.c
    src/1898_octree-path-decode-u32_pc_octree_path_decode_u32.c
    src/3651_layout-grid-cell-i32_pc_layout_grid_cell_i32.c
    src/3653_layout-grid-span-i32_pc_layout_grid_span_i32.c)

add_library(gridelis STATIC ${GRIDELIS_SOURCES})
add_library(Gridelis::Gridelis ALIAS gridelis)
set_target_properties(gridelis PROPERTIES
    EXPORT_NAME Gridelis
    C_STANDARD 99
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS NO)
target_compile_features(gridelis PUBLIC c_std_99)
target_include_directories(gridelis PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
if(GRIDELIS_STRICT_WARNINGS)
  if(MSVC)
    target_compile_options(gridelis PRIVATE /W4 /WX)
  else()
    target_compile_options(gridelis PRIVATE -Wall -Wextra -Wpedantic -Werror)
  endif()
endif()

install(TARGETS gridelis EXPORT GridelisTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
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

if(GRIDELIS_BUILD_TESTS)
  enable_testing()
  file(GLOB GRIDELIS_TESTS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.c")
  foreach(test_source IN LISTS GRIDELIS_TESTS)
    get_filename_component(test_stem "${test_source}" NAME_WE)
    string(REGEX REPLACE "[^A-Za-z0-9_]" "_" test_name "${test_stem}")
    add_executable("gridelis_test_${test_name}" "${test_source}")
    target_link_libraries("gridelis_test_${test_name}" PRIVATE Gridelis::Gridelis)
    target_compile_features("gridelis_test_${test_name}" PRIVATE c_std_99)
    if(GRIDELIS_STRICT_WARNINGS)
      if(MSVC)
        target_compile_options("gridelis_test_${test_name}" PRIVATE /W4 /WX /UNDEBUG)
        target_compile_definitions("gridelis_test_${test_name}" PRIVATE _CRT_SECURE_NO_WARNINGS)
      else()
        target_compile_options("gridelis_test_${test_name}" PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
      endif()
    endif()
    add_test(NAME "Gridelis_${test_name}" COMMAND "gridelis_test_${test_name}")
  endforeach()

  if(GRIDELIS_BUILD_MODULE_SOURCE_CHECKS)
    file(GLOB_RECURSE GRIDELIS_MODULE_IMPLEMENTATIONS CONFIGURE_DEPENDS
         "${CMAKE_CURRENT_SOURCE_DIR}/modules/*/src/*.c")
    if(GRIDELIS_MODULE_IMPLEMENTATIONS)
      add_library(gridelis_module_sources OBJECT EXCLUDE_FROM_ALL ${GRIDELIS_MODULE_IMPLEMENTATIONS})
      target_include_directories(gridelis_module_sources PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
      target_compile_features(gridelis_module_sources PRIVATE c_std_99)
      if(GRIDELIS_STRICT_WARNINGS)
        if(MSVC)
          target_compile_options(gridelis_module_sources PRIVATE /W4 /WX)
        else()
          target_compile_options(gridelis_module_sources PRIVATE -Wall -Wextra -Wpedantic -Werror)
        endif()
      endif()
    endif()
  endif()

  if(GRIDELIS_BUILD_ARCHIVED_MODULE_TESTS)
    file(GLOB_RECURSE GRIDELIS_ARCHIVED_TESTS CONFIGURE_DEPENDS
         "${CMAKE_CURRENT_SOURCE_DIR}/modules/*/tests/*.c")
    foreach(test_source IN LISTS GRIDELIS_ARCHIVED_TESTS)
      get_filename_component(test_dir "${test_source}" DIRECTORY)
      get_filename_component(module_dir "${test_dir}" DIRECTORY)
      file(GLOB module_sources "${module_dir}/src/*.c")
      if(NOT module_sources)
        continue()
      endif()
      file(RELATIVE_PATH relative_test "${CMAKE_CURRENT_SOURCE_DIR}/modules" "${test_source}")
      string(SHA1 test_hash "${relative_test}")
      string(SUBSTRING "${test_hash}" 0 12 test_name)
      add_executable("gridelis_module_test_${test_name}" "${test_source}")
      target_link_libraries("gridelis_module_test_${test_name}" PRIVATE Gridelis::Gridelis)
      target_include_directories("gridelis_module_test_${test_name}" PRIVATE
          "${CMAKE_CURRENT_SOURCE_DIR}/include" "${CMAKE_CURRENT_SOURCE_DIR}/modules")
      target_compile_features("gridelis_module_test_${test_name}" PRIVATE c_std_99)
      if(GRIDELIS_STRICT_WARNINGS)
        if(MSVC)
        target_compile_options("gridelis_module_test_${test_name}" PRIVATE /W4 /WX /UNDEBUG)
        else()
          target_compile_options("gridelis_module_test_${test_name}" PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
        endif()
      endif()
      add_test(NAME "Gridelis_module_${test_name}" COMMAND "gridelis_module_test_${test_name}")
    endforeach()
  endif()
endif()
