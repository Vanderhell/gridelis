# Gridelis API Reference

The public C99 API contains **20 callable functions**. Each function is declared in a self-contained public header and implemented in its own C translation unit. The contracts below reflect the current headers and implementation. A `false` return leaves output objects unchanged where stated; callers must still provide valid writable objects for non-null pointers.

## `gridelis_grid_chebyshev_distance_u32`

Chebyshev distance between two unsigned grid coordinates.

**Declaration:** [`include/gridelis/grid/chebyshev_distance_u32.h`](../include/gridelis/grid/chebyshev_distance_u32.h)

```c
uint32_t gridelis_grid_chebyshev_distance_u32(uint32_t ax, uint32_t ay,
                                        uint32_t bx, uint32_t by);
```

**Inputs and results:** Returns max(|ax-bx|, |ay-by|), exactly.

**Failure:** All four coordinates are uint32_t; the result range is 0..UINT32_MAX.

**Aliasing and output state:** Cannot fail; there are no pointer outputs.

**Direct test:** tests/missing_api_coverage.c

**Implementation unit:** `src/gridelis_grid_chebyshev_distance_u32.c`

## `gridelis_grid_coords_2d_u32`

Convert a row-major linear index to x/y coordinates.

**Declaration:** [`include/gridelis/grid/coords_2d_u32.h`](../include/gridelis/grid/coords_2d_u32.h)

```c
bool gridelis_grid_coords_2d_u32(uint32_t width, uint32_t height, uint32_t index,
                           uint32_t *x, uint32_t *y);
```

**Inputs and results:** Requires a nonempty grid and an index less than width*height; the cell count may not exceed 2^32. The two output pointers must be non-null and distinct.

**Failure:** Returns false for invalid dimensions, an out-of-range index, an unrepresentable grid capacity, or invalid outputs. Writes neither output on failure.

**Aliasing and output state:** Output aliasing is rejected; failure preserves both output values.

**Direct test:** tests/missing_api_coverage.c

**Implementation unit:** `src/gridelis_grid_coords_2d_u32.c`

## `gridelis_grid_index_2d_u32`

Convert x/y coordinates to a row-major linear index.

**Declaration:** [`include/gridelis/grid/index_2d_u32.h`](../include/gridelis/grid/index_2d_u32.h)

```c
bool gridelis_grid_index_2d_u32(uint32_t width, uint32_t height,
                          uint32_t x, uint32_t y, uint32_t *index);
```

**Inputs and results:** Requires nonzero dimensions, x < width, y < height, and width*height <= 2^32.

**Failure:** Returns false for invalid dimensions/coordinates, excessive grid capacity, or a null output. Failure preserves the output.

**Aliasing and output state:** Single output pointer; no output value is written before validation.

**Direct test:** tests/missing_api_coverage.c

**Implementation unit:** `src/gridelis_grid_index_2d_u32.c`

## `gridelis_grid_manhattan_distance_u32`

Compute the Manhattan distance between two unsigned grid coordinates.

**Declaration:** [`include/gridelis/grid/manhattan_distance_u32.h`](../include/gridelis/grid/manhattan_distance_u32.h)

```c
uint64_t gridelis_grid_manhattan_distance_u32(uint32_t ax, uint32_t ay,
                                        uint32_t bx, uint32_t by);
```

**Inputs and results:** Returns |ax-bx| + |ay-by| using a 64-bit result.

**Failure:** All uint32_t coordinate pairs are accepted; result is at most 2*(UINT32_MAX).

**Aliasing and output state:** Cannot fail; there are no pointer outputs.

**Direct test:** tests/missing_api_coverage.c

**Implementation unit:** `src/gridelis_grid_manhattan_distance_u32.c`

## `gridelis_grid_neighbor4_u32`

Find bounded north/east/south/west neighbors in a row-major grid.

**Declaration:** [`include/gridelis/grid/neighbor4_u32.h`](../include/gridelis/grid/neighbor4_u32.h)

```c
bool gridelis_grid_neighbor4_u32(uint32_t width, uint32_t height,
                           uint32_t x, uint32_t y,
                           gridelis_grid_neighbors4_u32 *neighbors);
```

**Inputs and results:** Requires nonempty dimensions, an in-range coordinate, and a grid capacity no greater than 2^32. Existing neighbors are indexed in north, east, south, west order; absent slots contain UINT32_MAX and are clear in valid_mask.

**Failure:** Returns false for invalid dimensions, coordinates, capacity, or null output. Failure preserves the structure.

**Aliasing and output state:** Output is written only after validation.

**Direct test:** tests/test_grid_neighbor4_u32_test.c (corner and invalid cases); tests/missing_api_coverage.c (100,000 seeded mask/index comparisons against coordinate-derived expectations)

**Implementation unit:** `src/gridelis_grid_neighbor4_u32.c`

## `gridelis_grid_neighbor8_u32`

Find bounded eight-way neighbors in a row-major grid.

**Declaration:** [`include/gridelis/grid/neighbor8_u32.h`](../include/gridelis/grid/neighbor8_u32.h)

```c
bool gridelis_grid_neighbor8_u32(uint32_t width,uint32_t height,uint32_t x,uint32_t y,gridelis_grid_neighbors8_u32 *neighbors);
```

**Inputs and results:** Requires nonempty dimensions, an in-range coordinate, and a grid capacity no greater than 2^32. Slots are north, northeast, east, southeast, south, southwest, west, northwest; absent slots contain UINT32_MAX.

**Failure:** Returns false for invalid dimensions, coordinates, capacity, or null output. Failure preserves the structure.

**Aliasing and output state:** Output is written only after validation.

**Direct test:** tests/test_grid_neighbor8_u32_test.c (center, singleton, and invalid cases); tests/missing_api_coverage.c (100,000 seeded mask/index comparisons against coordinate-derived expectations)

**Implementation unit:** `src/gridelis_grid_neighbor8_u32.c`

## `gridelis_grid_octile_distance_q`

Compute an octile-distance approximation in unsigned Q16.16 units.

**Declaration:** [`include/gridelis/grid/octile_distance_q.h`](../include/gridelis/grid/octile_distance_q.h)

```c
uint64_t gridelis_grid_octile_distance_q(uint32_t ax, uint32_t ay,
                                  uint32_t bx, uint32_t by);
```

**Inputs and results:** The documented formula is max(dx,dy) + min(dx,dy)*K/2^32, scaled to Q16.16, where K=1779033704; fractional rounding is nearest-even.

**Failure:** All uint32_t coordinate pairs are accepted. This is a fixed-coefficient approximation, not an exact Euclidean distance.

**Aliasing and output state:** Cannot fail; there are no pointer outputs.

**Direct test:** tests/test_grid_octile_distance_q_test_octile.c

**Implementation unit:** `src/gridelis_grid_octile_distance_q.c`

## `gridelis_grid_spiral_coords_i32`

Decode a square-spiral index to signed x/y coordinates.

**Declaration:** [`include/gridelis/curves/spiral_coords_i32.h`](../include/gridelis/curves/spiral_coords_i32.h)

```c
bool gridelis_grid_spiral_coords_i32(uint32_t index, int32_t *x, int32_t *y);
```

**Inputs and results:** The mapping is the inverse of gridelis_grid_spiral_index_u32 and begins at (0,0), then (1,0), turning counter-clockwise. Output pointers must be non-null and distinct.

**Failure:** Every uint32_t index is mapped. Returns false only for invalid output pointers.

**Aliasing and output state:** Aliasing is rejected; failure preserves both outputs.

**Direct test:** tests/missing_api_coverage.c

**Implementation unit:** `src/gridelis_grid_spiral_coords_i32.c`

## `gridelis_grid_spiral_index_u32`

Encode signed x/y coordinates in the checked square spiral.

**Declaration:** [`include/gridelis/curves/spiral_index_u32.h`](../include/gridelis/curves/spiral_index_u32.h)

```c
bool gridelis_grid_spiral_index_u32(int32_t x, int32_t y, uint32_t *index);
```

**Inputs and results:** The spiral starts at (0,0), then (1,0), and turns counter-clockwise.

**Failure:** Returns false if output is null, the coordinate ring exceeds the representable index domain, or the computed index exceeds UINT32_MAX.

**Aliasing and output state:** Failure preserves index.

**Direct test:** tests/test_grid_spiral_index_u32_test_spiral.c; tests/missing_api_coverage.c

**Implementation unit:** `src/gridelis_grid_spiral_index_u32.c`

## `gridelis_grid_wrap_coords_i32`

Wrap signed coordinates into a nonempty toroidal grid.

**Declaration:** [`include/gridelis/grid/wrap_coords_i32.h`](../include/gridelis/grid/wrap_coords_i32.h)

```c
bool gridelis_grid_wrap_coords_i32(int32_t x, int32_t y,
                             uint32_t width, uint32_t height,
                             uint32_t *wrapped_x, uint32_t *wrapped_y);
```

**Inputs and results:** Each coordinate is reduced modulo its unsigned extent; negative coordinates wrap to the corresponding nonnegative residue. Width and height must be nonzero. Outputs must be non-null and distinct.

**Failure:** Returns false for zero extent, null outputs, or aliased outputs.

**Aliasing and output state:** Failure preserves both outputs.

**Direct test:** tests/test_grid_wrap_coords_i32_test_wrap.c

**Implementation unit:** `src/gridelis_grid_wrap_coords_i32.c`

## `gridelis_hilbert2_coords_u32`

Decode a 32-bit Hilbert index into coordinates on a fixed 2^16 by 2^16 square.

**Declaration:** [`include/gridelis/curves/hilbert2_coords_u32.h`](../include/gridelis/curves/hilbert2_coords_u32.h)

```c
bool gridelis_hilbert2_coords_u32(uint32_t index, uint32_t *x, uint32_t *y);
```

**Inputs and results:** The index spans the full 32-bit curve domain. Output pointers must be non-null and distinct.

**Failure:** Returns false only for invalid output pointers.

**Aliasing and output state:** Failure preserves both outputs.

**Direct test:** tests/missing_api_coverage.c

**Implementation unit:** `src/gridelis_hilbert2_coords_u32.c`

## `gridelis_hilbert2_index_u32`

Encode a point on the fixed 2^16 by 2^16 square as a Hilbert index.

**Declaration:** [`include/gridelis/curves/hilbert2_index_u32.h`](../include/gridelis/curves/hilbert2_index_u32.h)

```c
bool gridelis_hilbert2_index_u32(uint32_t x, uint32_t y, uint32_t *index);
```

**Inputs and results:** Requires x,y < 65536 and a non-null output.

**Failure:** Returns false for coordinates outside the fixed square or a null output.

**Aliasing and output state:** Failure preserves index.

**Direct test:** tests/test_hilbert2_index_u32_test_hilbert.c; tests/missing_api_coverage.c

**Implementation unit:** `src/gridelis_hilbert2_index_u32.c`

## `gridelis_layout_grid_cell_i32`

Calculate the integer rectangle assigned to one cell in a regular grid layout.

**Declaration:** [`include/gridelis/layout/grid_cell_i32.h`](../include/gridelis/layout/grid_cell_i32.h)

```c
bool gridelis_layout_grid_cell_i32(int32_t origin_x,int32_t origin_y,
                             int32_t width,int32_t height,
                             int32_t columns,int32_t rows,
                             int32_t column,int32_t row,
                             gridelis_layout_cell_i32_t *cell);
```

**Inputs and results:** Requires nonnegative width/height, positive column/row counts, and an in-range cell position. Boundaries use integer division; origin and rectangle edges must remain representable as int32_t.

**Failure:** Returns false for invalid parameters, null output, or unrepresentable resulting coordinates.

**Aliasing and output state:** Builds a local result and writes the structure only on success.

**Direct test:** tests/missing_api_coverage.c

**Implementation unit:** `src/gridelis_layout_grid_cell_i32.c`

## `gridelis_layout_grid_span_i32`

Partition a nonnegative integer total into indexed contiguous spans.

**Declaration:** [`include/gridelis/layout/grid_span_i32.h`](../include/gridelis/layout/grid_span_i32.h)

```c
bool gridelis_layout_grid_span_i32(int32_t total, int32_t count, int32_t index,
                             int32_t *start, int32_t *length);
```

**Inputs and results:** Requires total >= 0, count > 0, and 0 <= index < count. start and length must be non-null and distinct. Boundaries use floor(index*total/count).

**Failure:** Returns false for invalid parameters, null outputs, or aliased outputs.

**Aliasing and output state:** Failure preserves both outputs.

**Direct test:** tests/missing_api_coverage.c

**Implementation unit:** `src/gridelis_layout_grid_span_i32.c`

## `gridelis_octree_path_decode_u32`

Decode a root-to-leaf octree path into x/y/z coordinates.

**Declaration:** [`include/gridelis/trees/octree_path_decode_u32.h`](../include/gridelis/trees/octree_path_decode_u32.h)

```c
bool gridelis_octree_path_decode_u32(uint32_t path, uint32_t depth,
                              uint32_t *x, uint32_t *y, uint32_t *z);
```

**Inputs and results:** Depth is 0..10. Each octant stores x in bit 0, y in bit 1, z in bit 2; levels are read most-significant first. Output pointers must be non-null and pairwise distinct.

**Failure:** Returns false for excessive depth, path bits above the selected depth, or invalid outputs.

**Aliasing and output state:** Failure preserves all three outputs.

**Direct test:** tests/test_octree_path_decode_u32_test_octree_path_decode.c; tests/missing_api_coverage.c

**Implementation unit:** `src/gridelis_octree_path_decode_u32.c`

## `gridelis_octree_path_encode_u32`

Encode x/y/z coordinates as a root-to-leaf octree path.

**Declaration:** [`include/gridelis/trees/octree_path_encode_u32.h`](../include/gridelis/trees/octree_path_encode_u32.h)

```c
bool gridelis_octree_path_encode_u32(uint32_t x, uint32_t y, uint32_t z,
                              uint32_t depth, uint32_t *path);
```

**Inputs and results:** Depth is 0..10; each coordinate must be less than 2^depth. Octants are packed most-significant level first with x/y/z bits in positions 0/1/2.

**Failure:** Returns false for excessive depth, out-of-range coordinates, or null output.

**Aliasing and output state:** Failure preserves path.

**Direct test:** tests/test_octree_path_encode_u32_test_octree_path_encode.c; tests/missing_api_coverage.c

**Implementation unit:** `src/gridelis_octree_path_encode_u32.c`

## `gridelis_quadtree_path_decode_u32`

Decode a root-to-leaf quadtree path into x/y coordinates.

**Declaration:** [`include/gridelis/trees/quadtree_path_decode_u32.h`](../include/gridelis/trees/quadtree_path_decode_u32.h)

```c
bool gridelis_quadtree_path_decode_u32(uint32_t path, uint32_t depth,
                                uint32_t *x, uint32_t *y);
```

**Inputs and results:** Depth is 0..16. Each quadrant stores x in bit 0 and y in bit 1; levels are read most-significant first. Output pointers must be non-null and distinct.

**Failure:** Returns false for excessive depth, path bits outside the selected depth (when depth < 16), or invalid outputs.

**Aliasing and output state:** Failure preserves both outputs.

**Direct test:** tests/test_quadtree_path_decode_u32_test_quadtree_path_decode.c; tests/missing_api_coverage.c

**Implementation unit:** `src/gridelis_quadtree_path_decode_u32.c`

## `gridelis_quadtree_path_encode_u32`

Encode x/y coordinates as a root-to-leaf quadtree path.

**Declaration:** [`include/gridelis/trees/quadtree_path_encode_u32.h`](../include/gridelis/trees/quadtree_path_encode_u32.h)

```c
bool gridelis_quadtree_path_encode_u32(uint32_t x, uint32_t y, uint32_t depth,
                                uint32_t *path);
```

**Inputs and results:** Depth is 0..16; each coordinate must be less than 2^depth. Quadrants are packed most-significant level first with x/y bits in positions 0/1.

**Failure:** Returns false for excessive depth, out-of-range coordinates, or null output.

**Aliasing and output state:** Failure preserves path.

**Direct test:** tests/test_quadtree_path_encode_u32_test_quadtree_path_encode.c; tests/missing_api_coverage.c

**Implementation unit:** `src/gridelis_quadtree_path_encode_u32.c`

## `gridelis_snap_to_grid_i32`

Snap a signed value to the nearest point on an integer grid.

**Declaration:** [`include/gridelis/grid/snap_to_grid_i32.h`](../include/gridelis/grid/snap_to_grid_i32.h)

```c
bool gridelis_snap_to_grid_i32(int32_t value, int32_t origin, int32_t step,
                         int32_t *snapped);
```

**Inputs and results:** Grid points are origin + k*step; step must be positive. Halfway grid-index ties use nearest-even. The resulting point must fit int32_t.

**Failure:** Returns false for nonpositive step, null output, or an unrepresentable result.

**Aliasing and output state:** Failure preserves snapped.

**Direct test:** tests/test_snap_to_grid_i32_test_basic.c; tests/missing_api_coverage.c

**Implementation unit:** `src/gridelis_snap_to_grid_i32.c`

## `gridelis_tile_neighbor6_3d_u32`

Find nonwrapping face neighbors in a row-major 3D voxel grid.

**Declaration:** [`include/gridelis/grid/tile_neighbor6_3d_u32.h`](../include/gridelis/grid/tile_neighbor6_3d_u32.h)

```c
bool gridelis_tile_neighbor6_3d_u32(uint32_t width, uint32_t height, uint32_t depth,
                              uint32_t x, uint32_t y, uint32_t z,
                              gridelis_tile_neighbors6_3d_u32 *neighbors);
```

**Inputs and results:** Requires nonzero dimensions, in-range x/y/z, and a total volume no greater than 2^32. Slots are -X,+X,-Y,+Y,-Z,+Z; absent slots contain UINT32_MAX.

**Failure:** Returns false for invalid dimensions/coordinates, excessive volume, or null output.

**Aliasing and output state:** Failure preserves the neighbor structure.

**Direct test:** tests/test_tile_neighbor6_3d_u32_test_tile_neighbor6_3d_u32.c

**Implementation unit:** `src/gridelis_tile_neighbor6_3d_u32.c`
