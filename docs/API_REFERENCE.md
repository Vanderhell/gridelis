# Gridelis API Reference

## Scope and source of truth

This inventory is extracted from the public `include/` headers. It repeats the declaration and adjacent header description so consumers can locate each primitive. This generated reference does **not** invent range, rounding, aliasing, or failure guarantees absent from the header. A missing contract detail is a review item, not an implied guarantee.

Implemented public declarations in this tree: **20**. Candidate source packages assigned: **21**; candidate count is not API count.

An included declaration without a matching implementation in this project is not counted as an implemented public API. Such declarations are listed separately as dependencies or ownership gaps below.

## Declarations

### `pc_grid_chebyshev_distance_u32`

- Header: `include/pc_grid_chebyshev_distance_u32.h`
- Declaration: `uint32_t pc_grid_chebyshev_distance_u32(uint32_t ax, uint32_t ay, uint32_t bx, uint32_t by);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0506_grid-chebyshev-distance-u32_pc_grid_chebyshev_distance_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_grid_coords_2d_u32`

- Header: `include/pc_grid_coords_2d_u32.h`
- Declaration: `bool pc_grid_coords_2d_u32(uint32_t width, uint32_t height, uint32_t index, uint32_t *x, uint32_t *y);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0502_grid-coords-2d-u32_pc_grid_coords_2d_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_grid_index_2d_u32`

- Header: `include/pc_grid_index_2d_u32.h`
- Declaration: `bool pc_grid_index_2d_u32(uint32_t width, uint32_t height, uint32_t x, uint32_t y, uint32_t *index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0501_grid-index-2d-u32_pc_grid_index_2d_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_grid_manhattan_distance_u32`

- Header: `include/pc_grid_manhattan_distance_u32.h`
- Declaration: `uint64_t pc_grid_manhattan_distance_u32(uint32_t ax, uint32_t ay, uint32_t bx, uint32_t by);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0505_grid-manhattan-distance-u32_pc_grid_manhattan_distance_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_grid_neighbor4_u32`

- Header: `include/roundmath/grid_neighbor4_u32.h`
- Declaration: `bool pc_grid_neighbor4_u32(uint32_t width, uint32_t height, uint32_t x, uint32_t y, pc_grid_neighbors4_u32 *neighbors);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0503_grid-neighbor4-u32_pc_grid_neighbor4_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_grid_neighbor8_u32`

- Header: `include/roundmath/grid_neighbor8_u32.h`
- Declaration: `bool pc_grid_neighbor8_u32(uint32_t width,uint32_t height,uint32_t x,uint32_t y,pc_grid_neighbors8_u32 *neighbors);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0504_grid-neighbor8-u32_pc_grid_neighbor8_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_grid_octile_distance_q`

- Header: `include/pc_grid_octile_distance_q.h`
- Declaration: `uint64_t pc_grid_octile_distance_q(uint32_t ax, uint32_t ay, uint32_t bx, uint32_t by);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0507_grid-octile-distance-q_pc_grid_octile_distance_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_grid_spiral_coords_i32`

- Header: `include/pc_grid_spiral_coords_i32.h`
- Declaration: `bool pc_grid_spiral_coords_i32(uint32_t index, int32_t *x, int32_t *y);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0510_grid-spiral-coords-i32_pc_grid_spiral_coords_i32.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_grid_spiral_index_u32`

- Header: `include/pc_grid_spiral_index_u32.h`
- Declaration: `bool pc_grid_spiral_index_u32(int32_t x, int32_t y, uint32_t *index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0509_grid-spiral-index-u32_pc_grid_spiral_index_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_grid_wrap_coords_i32`

- Header: `include/pc_grid_wrap_coords_i32.h`
- Declaration: `bool pc_grid_wrap_coords_i32(int32_t x, int32_t y, uint32_t width, uint32_t height, uint32_t *wrapped_x, uint32_t *wrapped_y);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0520_grid-wrap-coords-i32_pc_grid_wrap_coords_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_hilbert2_coords_u32`

- Header: `include/pc_hilbert2_coords_u32.h`
- Declaration: `bool pc_hilbert2_coords_u32(uint32_t index, uint32_t *x, uint32_t *y);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0516_hilbert2-coords-u32_pc_hilbert2_coords_u32.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_hilbert2_index_u32`

- Header: `include/pc_hilbert2_index_u32.h`
- Declaration: `bool pc_hilbert2_index_u32(uint32_t x, uint32_t y, uint32_t *index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0515_hilbert2-index-u32_pc_hilbert2_index_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_layout_grid_cell_i32`

- Header: `include/pc_layout_grid_cell_i32.h`
- Declaration: `bool pc_layout_grid_cell_i32(int32_t origin_x,int32_t origin_y, int32_t width,int32_t height, int32_t columns,int32_t rows, int32_t column,int32_t row, pc_layout_cell_i32_t *cell);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3651_layout-grid-cell-i32_pc_layout_grid_cell_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_layout_grid_span_i32`

- Header: `include/pc_layout_grid_span_i32.h`
- Declaration: `bool pc_layout_grid_span_i32(int32_t total, int32_t count, int32_t index, int32_t *start, int32_t *length);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3653_layout-grid-span-i32_pc_layout_grid_span_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_octree_path_decode_u32`

- Header: `include/octree_path_decode_u32.h`
- Declaration: `bool pc_octree_path_decode_u32(uint32_t path, uint32_t depth, uint32_t *x, uint32_t *y, uint32_t *z);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1898_octree-path-decode-u32_pc_octree_path_decode_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_octree_path_encode_u32`

- Header: `include/octree_path_encode_u32.h`
- Declaration: `bool pc_octree_path_encode_u32(uint32_t x, uint32_t y, uint32_t z, uint32_t depth, uint32_t *path);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1897_octree-path-encode-u32_pc_octree_path_encode_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quadtree_path_decode_u32`

- Header: `include/pc_quadtree_path_decode_u32.h`
- Declaration: `bool pc_quadtree_path_decode_u32(uint32_t path, uint32_t depth, uint32_t *x, uint32_t *y);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1896_quadtree-path-decode-u32_pc_quadtree_path_decode_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quadtree_path_encode_u32`

- Header: `include/pc_quadtree_path_encode_u32.h`
- Declaration: `bool pc_quadtree_path_encode_u32(uint32_t x, uint32_t y, uint32_t depth, uint32_t *path);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1895_quadtree-path-encode-u32_pc_quadtree_path_encode_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_snap_to_grid_i32`

- Header: `include/pc_snap_to_grid_i32.h`
- Declaration: `bool pc_snap_to_grid_i32(int32_t value, int32_t origin, int32_t step, int32_t *snapped);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0064_snap-to-grid-i32_pc_snap_to_grid_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_tile_neighbor6_3d_u32`

- Header: `include/pc_tile_neighbor6_3d_u32.h`
- Declaration: `bool pc_tile_neighbor6_3d_u32(uint32_t width, uint32_t height, uint32_t depth, uint32_t x, uint32_t y, uint32_t z, pc_tile_neighbors6_3d_u32 *neighbors);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1887_tile-neighbor6-3d-u32_pc_tile_neighbor6_3d_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

## Declarations not implemented in this project

These headers are retained as dependency or provenance artifacts. They are not counted as this project's callable API until a corresponding implementation is included and linked.

- `pc_control_output_clamp_i32` — `include/roundmath/control_output_clamp_i32.h`; no definition found under this project's `src/`.
