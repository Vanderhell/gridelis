# Functional guide

Gridelis groups bounded spatial operations into four practical areas:

## Regular grids

Row-major index/coordinate conversion, Manhattan/Chebyshev/octile distances, 4-way and 8-way neighbors, signed coordinate wrapping, grid snapping, and six-face voxel neighbors. See the [grid API entries](API_REFERENCE.md#gridelis_grid_index_2d_u32).

## Space-filling curves

Square-spiral and fixed 16-bit-per-axis Hilbert mapping between coordinates and linear indices. See the [curve API entries](API_REFERENCE.md#gridelis_hilbert2_index_u32).

## Hierarchical paths

Depth-limited quadtree and octree coordinate/path encoding and decoding. See the [tree API entries](API_REFERENCE.md#gridelis_quadtree_path_encode_u32).

## Layout partitioning

Even integer subdivision into a cell rectangle or one contiguous span. See the [layout API entries](API_REFERENCE.md#gridelis_layout_grid_span_i32).

The [API reference](API_REFERENCE.md) documents each function's valid inputs, failure behavior, numerical representation, and direct test source.
