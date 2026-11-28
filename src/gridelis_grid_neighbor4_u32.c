#include <gridelis/grid/neighbor4_u32.h>

#include <stddef.h>

bool gridelis_grid_neighbor4_u32(uint32_t width, uint32_t height,
                           uint32_t x, uint32_t y,
                           gridelis_grid_neighbors4_u32 *neighbors)
{
    uint64_t cells;
    uint32_t base;
    gridelis_grid_neighbors4_u32 result;
    if (neighbors == NULL || width == 0u || height == 0u || x >= width || y >= height) {
        return false;
    }
    cells = (uint64_t)width * (uint64_t)height;
    if (cells > (uint64_t)UINT32_MAX + UINT64_C(1)) {
        return false;
    }
    base = y * width + x;
    result.valid_mask = 0u;
    result.index[0] = UINT32_MAX;
    result.index[1] = UINT32_MAX;
    result.index[2] = UINT32_MAX;
    result.index[3] = UINT32_MAX;
    if (y > 0u) {
        result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_GRID_NEIGHBOR_NORTH);
        result.index[0] = base - width;
    }
    if (x < width - 1u) {
        result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_GRID_NEIGHBOR_EAST);
        result.index[1] = base + 1u;
    }
    if (y < height - 1u) {
        result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_GRID_NEIGHBOR_SOUTH);
        result.index[2] = base + width;
    }
    if (x > 0u) {
        result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_GRID_NEIGHBOR_WEST);
        result.index[3] = base - 1u;
    }
    *neighbors = result;
    return true;
}
