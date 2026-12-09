set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/missing_api_coverage.c"
"${ROOT}/tests/test_grid_neighbor4_u32_test.c"
"${ROOT}/tests/test_grid_neighbor8_u32_test.c"
"${ROOT}/tests/test_grid_octile_distance_q_test_octile.c"
"${ROOT}/tests/test_grid_spiral_index_u32_test_spiral.c"
"${ROOT}/tests/test_grid_wrap_coords_i32_test_wrap.c"
"${ROOT}/tests/test_hilbert2_index_u32_test_hilbert.c"
"${ROOT}/tests/test_octree_path_decode_u32_test_octree_path_decode.c"
"${ROOT}/tests/test_octree_path_encode_u32_test_octree_path_encode.c"
"${ROOT}/tests/test_quadtree_path_decode_u32_test_quadtree_path_decode.c"
"${ROOT}/tests/test_quadtree_path_encode_u32_test_quadtree_path_encode.c"
"${ROOT}/tests/test_snap_to_grid_i32_test_basic.c"
"${ROOT}/tests/test_tile_neighbor6_3d_u32_test_tile_neighbor6_3d_u32.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/gridelis_grid_coords_2d_u32.c"
"${ROOT}/src/gridelis_grid_chebyshev_distance_u32.c"
"${ROOT}/src/gridelis_grid_index_2d_u32.c"
"${ROOT}/src/gridelis_grid_manhattan_distance_u32.c"
"${ROOT}/src/gridelis_grid_neighbor4_u32.c"
"${ROOT}/src/gridelis_grid_neighbor8_u32.c"
"${ROOT}/src/gridelis_grid_octile_distance_q.c"
"${ROOT}/src/gridelis_grid_spiral_coords_i32.c"
"${ROOT}/src/gridelis_grid_spiral_index_u32.c"
"${ROOT}/src/gridelis_grid_wrap_coords_i32.c"
"${ROOT}/src/gridelis_hilbert2_coords_u32.c"
"${ROOT}/src/gridelis_hilbert2_index_u32.c"
"${ROOT}/src/gridelis_layout_grid_cell_i32.c"
"${ROOT}/src/gridelis_layout_grid_span_i32.c"
"${ROOT}/src/gridelis_octree_path_decode_u32.c"
"${ROOT}/src/gridelis_octree_path_encode_u32.c"
"${ROOT}/src/gridelis_quadtree_path_decode_u32.c"
"${ROOT}/src/gridelis_quadtree_path_encode_u32.c"
"${ROOT}/src/gridelis_snap_to_grid_i32.c"
"${ROOT}/src/gridelis_tile_neighbor6_3d_u32.c"
)
option(HW_PROFILE_MODE "Enable library cycle profiling" OFF)
set(HW_PROFILE_SOURCES)
if(HW_PROFILE_MODE)
  list(APPEND HW_PROFILE_SOURCES "hw_trace.c")
endif()
idf_component_register(SRCS "runner.c" ${HW_PROFILE_SOURCES} ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include" "${ROOT}/src" "${ROOT}/tests")
if(HW_PROFILE_MODE)
  set_source_files_properties("runner.c" PROPERTIES COMPILE_DEFINITIONS "HW_PROFILE_MODE")
endif()
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
if(HW_PROFILE_MODE)
  set_source_files_properties(${HW_LIBRARY_SOURCES}
    PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions")
endif()
set_source_files_properties("${ROOT}/tests/missing_api_coverage.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/test_grid_neighbor4_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/test_grid_neighbor8_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_2)
set_source_files_properties("${ROOT}/tests/test_grid_octile_distance_q_test_octile.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_3)
set_source_files_properties("${ROOT}/tests/test_grid_spiral_index_u32_test_spiral.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_4)
set_source_files_properties("${ROOT}/tests/test_grid_wrap_coords_i32_test_wrap.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_5)
set_source_files_properties("${ROOT}/tests/test_hilbert2_index_u32_test_hilbert.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_6)
set_source_files_properties("${ROOT}/tests/test_octree_path_decode_u32_test_octree_path_decode.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_7)
set_source_files_properties("${ROOT}/tests/test_octree_path_encode_u32_test_octree_path_encode.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_8)
set_source_files_properties("${ROOT}/tests/test_quadtree_path_decode_u32_test_quadtree_path_decode.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_9)
set_source_files_properties("${ROOT}/tests/test_quadtree_path_encode_u32_test_quadtree_path_encode.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_10)
set_source_files_properties("${ROOT}/tests/test_snap_to_grid_i32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_11)
set_source_files_properties("${ROOT}/tests/test_tile_neighbor6_3d_u32_test_tile_neighbor6_3d_u32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_12)
