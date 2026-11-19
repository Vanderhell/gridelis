#ifndef PRIMITIVECORE_TILE_NEIGHBOR6_3D_U32_H
#define PRIMITIVECORE_TILE_NEIGHBOR6_3D_U32_H
#include <stdbool.h>
#include <stdint.h>

enum {
    RM_TILE_NEIGHBOR6_NEG_X = 1u,
    RM_TILE_NEIGHBOR6_POS_X = 2u,
    RM_TILE_NEIGHBOR6_NEG_Y = 4u,
    RM_TILE_NEIGHBOR6_POS_Y = 8u,
    RM_TILE_NEIGHBOR6_NEG_Z = 16u,
    RM_TILE_NEIGHBOR6_POS_Z = 32u
};

typedef struct {
    uint8_t valid_mask;
    uint32_t index[6]; /* -X, +X, -Y, +Y, -Z, +Z; absent = UINT32_MAX. */
} pc_tile_neighbors6_3d_u32;

/* Non-wrapping face neighbors in a checked row-major voxel grid.
 * Invalid input returns false and preserves neighbors. */
bool pc_tile_neighbor6_3d_u32(uint32_t width, uint32_t height, uint32_t depth,
                              uint32_t x, uint32_t y, uint32_t z,
                              pc_tile_neighbors6_3d_u32 *neighbors);
#endif
