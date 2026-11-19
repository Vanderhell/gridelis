#ifndef RM_GRID_SPIRAL_COORDS_I32_H
#define RM_GRID_SPIRAL_COORDS_I32_H
#include <stdbool.h>
#include <stdint.h>

/* Inverse of pc_grid_spiral_index_u32; failure preserves both outputs.
 * x and y must be non-null and point to distinct objects. */
bool pc_grid_spiral_coords_i32(uint32_t index, int32_t *x, int32_t *y);
#endif
