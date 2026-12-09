# Performance and memory

## ESP32-S3 validation firmware

The validation firmware was built with ESP-IDF v5.5.1, Xtensa GCC 14.2.0, `-O3`, for an ESP32-S3 revision v0.2 at 240 MHz. The complete app image was 208,048 bytes (0x32cb0), including ESP-IDF runtime, test harness and linked Gridelis code. This is not an isolated library flash measurement.

API cycle observations and linked production-source flash/static RAM contributions are reported in the profile section below. Stack usage was not measured.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). Profiling is opt-in in the hardware project (`-D HW_PROFILE_MODE=ON`); the normal hardware test build does not compile profiler hooks or skip test cases. The profile build applied `-finstrument-functions` to library translation units. Values are observed cycles per call (mean, minimum and maximum) for calls reached by those tests. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.

The uninstrumented validation link map attributes **6493 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `20` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `gridelis_grid_chebyshev_distance_u32` | 100001 | 39 | 38 | 1433 |
| `gridelis_grid_coords_2d_u32` | 200000 | 69 | 60 | 1489 |
| `gridelis_grid_index_2d_u32` | 100002 | 65 | 43 | 1457 |
| `gridelis_grid_manhattan_distance_u32` | 100001 | 40 | 39 | 1451 |
| `gridelis_grid_neighbor4_u32` | 100005 | 96 | 45 | 1498 |
| `gridelis_grid_neighbor8_u32` | 100005 | 109 | 46 | 2989 |
| `gridelis_grid_octile_distance_q` | 200004 | 56 | 54 | 1474 |
| `gridelis_grid_spiral_coords_i32` | 100002 | 416 | 43 | 2195 |
| `gridelis_grid_spiral_index_u32` | 1150641 | 96 | 37 | 2024 |
| `gridelis_grid_wrap_coords_i32` | 8722222 | 450 | 44 | 1931 |
| `gridelis_hilbert2_coords_u32` | 100000 | 3411 | 3369 | 5019 |
| `gridelis_hilbert2_index_u32` | 265544 | 3512 | 41 | 5105 |
| `gridelis_layout_grid_cell_i32` | 2 | 1964 | 480 | 3449 |
| `gridelis_layout_grid_span_i32` | 100000 | 276 | 244 | 1702 |
| `gridelis_octree_path_decode_u32` | 137456 | 150 | 45 | 2192 |
| `gridelis_octree_path_encode_u32` | 137455 | 148 | 43 | 2779 |
| `gridelis_quadtree_path_decode_u32` | 105468 | 162 | 45 | 4050 |
| `gridelis_quadtree_path_encode_u32` | 105467 | 159 | 46 | 4685 |
| `gridelis_snap_to_grid_i32` | 9 | 430 | 45 | 2131 |
| `gridelis_tile_neighbor6_3d_u32` | 121174 | 136 | 47 | 2509 |
