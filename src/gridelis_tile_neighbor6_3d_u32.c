#include <gridelis/grid/tile_neighbor6_3d_u32.h>

#include <stddef.h>

bool gridelis_tile_neighbor6_3d_u32(uint32_t width, uint32_t height, uint32_t depth,
                              uint32_t x, uint32_t y, uint32_t z,
                              gridelis_tile_neighbors6_3d_u32 *neighbors)
{
    const uint64_t capacity_limit = (uint64_t)UINT32_MAX + UINT64_C(1);
    uint64_t plane;
    uint64_t volume;
    uint64_t base64;
    uint32_t base;
    gridelis_tile_neighbors6_3d_u32 result;
    if (neighbors == NULL || width == 0u || height == 0u || depth == 0u ||
        x >= width || y >= height || z >= depth) {
        return false;
    }
    plane = (uint64_t)width * (uint64_t)height;
    if (plane > capacity_limit) {
        return false;
    }
    /* Once plane <= 2^32, multiplying by a uint32 depth cannot overflow uint64. */
    volume = plane * (uint64_t)depth;
    if (volume > capacity_limit) return false;
    base64 = (uint64_t)z * plane + (uint64_t)y * width + x;
    base = (uint32_t)base64;
    result.valid_mask = 0u;
    for (size_t i = 0u; i < 6u; ++i) result.index[i] = UINT32_MAX;
    if (x > 0u) {
        result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_TILE_NEIGHBOR6_NEG_X);
        result.index[0] = base - 1u;
    }
    if (x < width - 1u) {
        result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_TILE_NEIGHBOR6_POS_X);
        result.index[1] = base + 1u;
    }
    if (y > 0u) {
        result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_TILE_NEIGHBOR6_NEG_Y);
        result.index[2] = base - width;
    }
    if (y < height - 1u) {
        result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_TILE_NEIGHBOR6_POS_Y);
        result.index[3] = base + width;
    }
    if (z > 0u) {
        result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_TILE_NEIGHBOR6_NEG_Z);
        result.index[4] = (uint32_t)(base64 - plane);
    }
    if (z < depth - 1u) {
        result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_TILE_NEIGHBOR6_POS_Z);
        result.index[5] = (uint32_t)(base64 + plane);
    }
    *neighbors = result;
    return true;
}
