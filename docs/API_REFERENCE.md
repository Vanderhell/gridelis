# Gridelis API Reference

## API inventory and evidence

The current implementation exposes 20 callable functions from the product's public headers. A declaration-only header without a corresponding implementation is not counted as a callable API. Every one of the 20 functions has at least one direct call in an enabled CTest source; the eight previously missing call-sites are in `tests/missing_api_coverage.c`.

This reference is maintained from the current headers and source inventory. It is not a substitute for the individual public-header contracts. Where headers do not specify a valid range, rounding rule, aliasing rule, or failure output behavior, no additional guarantee is implied.

## Implemented operations

### `pc_grid_chebyshev_distance_u32`

- Header: `include/pc_grid_chebyshev_distance_u32.h`
- Implementation: `src/0506_grid-chebyshev-distance-u32_pc_grid_chebyshev_distance_u32.c`
- Direct test call: `tests/missing_api_coverage.c`; `tests/package_consumer/main.c`

### `pc_grid_coords_2d_u32`

- Header: `include/pc_grid_coords_2d_u32.h`
- Implementation: `src/0502_grid-coords-2d-u32_pc_grid_coords_2d_u32.c`
- Direct test call: `tests/missing_api_coverage.c`

### `pc_grid_index_2d_u32`

- Header: `include/pc_grid_index_2d_u32.h`
- Implementation: `src/0501_grid-index-2d-u32_pc_grid_index_2d_u32.c`
- Direct test call: `tests/missing_api_coverage.c`

### `pc_grid_manhattan_distance_u32`

- Header: `include/pc_grid_manhattan_distance_u32.h`
- Implementation: `src/0505_grid-manhattan-distance-u32_pc_grid_manhattan_distance_u32.c`
- Direct test call: `tests/missing_api_coverage.c`

### `pc_grid_neighbor4_u32`

- Header: `include/roundmath/grid_neighbor4_u32.h`
- Implementation: `src/0503_grid-neighbor4-u32_pc_grid_neighbor4_u32.c`
- Direct test call: `tests/0503_grid-neighbor4-u32_test.c`

### `pc_grid_neighbor8_u32`

- Header: `include/roundmath/grid_neighbor8_u32.h`
- Implementation: `src/0504_grid-neighbor8-u32_pc_grid_neighbor8_u32.c`
- Direct test call: `tests/0504_grid-neighbor8-u32_test.c`

### `pc_grid_octile_distance_q`

- Header: `include/pc_grid_octile_distance_q.h`
- Implementation: `src/0507_grid-octile-distance-q_pc_grid_octile_distance_q.c`
- Direct test call: `tests/0507_grid-octile-distance-q_test_octile.c`

### `pc_grid_spiral_coords_i32`

- Header: `include/pc_grid_spiral_coords_i32.h`
- Implementation: `src/0510_grid-spiral-coords-i32_pc_grid_spiral_coords_i32.c`
- Direct test call: `tests/missing_api_coverage.c`

### `pc_grid_spiral_index_u32`

- Header: `include/pc_grid_spiral_index_u32.h`
- Implementation: `src/0509_grid-spiral-index-u32_pc_grid_spiral_index_u32.c`
- Direct test call: `tests/0509_grid-spiral-index-u32_test_spiral.c`; `tests/missing_api_coverage.c`

### `pc_grid_wrap_coords_i32`

- Header: `include/pc_grid_wrap_coords_i32.h`
- Implementation: `src/0520_grid-wrap-coords-i32_pc_grid_wrap_coords_i32.c`
- Direct test call: `tests/0520_grid-wrap-coords-i32_test_wrap.c`

### `pc_hilbert2_coords_u32`

- Header: `include/pc_hilbert2_coords_u32.h`
- Implementation: `src/0516_hilbert2-coords-u32_pc_hilbert2_coords_u32.c`
- Direct test call: `tests/missing_api_coverage.c`

### `pc_hilbert2_index_u32`

- Header: `include/pc_hilbert2_index_u32.h`
- Implementation: `src/0515_hilbert2-index-u32_pc_hilbert2_index_u32.c`
- Direct test call: `tests/0515_hilbert2-index-u32_test_hilbert.c`; `tests/missing_api_coverage.c`

### `pc_layout_grid_cell_i32`

- Header: `include/pc_layout_grid_cell_i32.h`
- Implementation: `src/3651_layout-grid-cell-i32_pc_layout_grid_cell_i32.c`
- Direct test call: `tests/missing_api_coverage.c`

### `pc_layout_grid_span_i32`

- Header: `include/pc_layout_grid_span_i32.h`
- Implementation: `src/3653_layout-grid-span-i32_pc_layout_grid_span_i32.c`
- Direct test call: `tests/missing_api_coverage.c`

### `pc_octree_path_decode_u32`

- Header: `include/octree_path_decode_u32.h`
- Implementation: `src/1898_octree-path-decode-u32_pc_octree_path_decode_u32.c`
- Direct test call: `tests/1898_octree-path-decode-u32_test_octree_path_decode.c`

### `pc_octree_path_encode_u32`

- Header: `include/octree_path_encode_u32.h`
- Implementation: `src/1897_octree-path-encode-u32_pc_octree_path_encode_u32.c`
- Direct test call: `tests/1897_octree-path-encode-u32_test_octree_path_encode.c`

### `pc_quadtree_path_decode_u32`

- Header: `include/pc_quadtree_path_decode_u32.h`
- Implementation: `src/1896_quadtree-path-decode-u32_pc_quadtree_path_decode_u32.c`
- Direct test call: `tests/1896_quadtree-path-decode-u32_test_quadtree_path_decode.c`

### `pc_quadtree_path_encode_u32`

- Header: `include/pc_quadtree_path_encode_u32.h`
- Implementation: `src/1895_quadtree-path-encode-u32_pc_quadtree_path_encode_u32.c`
- Direct test call: `tests/1895_quadtree-path-encode-u32_test_quadtree_path_encode.c`

### `pc_snap_to_grid_i32`

- Header: `include/pc_snap_to_grid_i32.h`
- Implementation: `src/0064_snap-to-grid-i32_pc_snap_to_grid_i32.c`
- Direct test call: `tests/0064_snap-to-grid-i32_test_basic.c`

### `pc_tile_neighbor6_3d_u32`

- Header: `include/pc_tile_neighbor6_3d_u32.h`
- Implementation: `src/1887_tile-neighbor6-3d-u32_pc_tile_neighbor6_3d_u32.c`
- Direct test call: `tests/1887_tile-neighbor6-3d-u32_test_tile_neighbor6_3d_u32.c`
