#include <gridelis/grid/neighbor8_u32.h>

#include <stddef.h>

bool gridelis_grid_neighbor8_u32(uint32_t width, uint32_t height,
                           uint32_t x, uint32_t y,
                           gridelis_grid_neighbors8_u32 *neighbors)
{
    uint64_t cells;
    uint32_t base;
    uint32_t last_column;
    uint32_t last_row;
    gridelis_grid_neighbors8_u32 result;
    if (neighbors == NULL || width == 0u || height == 0u || x >= width || y >= height) {
        return false;
    }
    cells = (uint64_t)width * (uint64_t)height;
    if (cells > (uint64_t)UINT32_MAX + UINT64_C(1)) {
        return false;
    }
    base = y * width + x;
    last_column = width - 1u;
    last_row = height - 1u;
    result.valid_mask = 0u;
    result.index[0] = UINT32_MAX;
    result.index[1] = UINT32_MAX;
    result.index[2] = UINT32_MAX;
    result.index[3] = UINT32_MAX;
    result.index[4] = UINT32_MAX;
    result.index[5] = UINT32_MAX;
    result.index[6] = UINT32_MAX;
    result.index[7] = UINT32_MAX;
    if (y > 0u) {
        result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_GRID_NEIGHBOR8_NORTH);
        result.index[0] = base - width;
        if (x < last_column) {
            result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_GRID_NEIGHBOR8_NORTH_EAST);
            result.index[1] = base - width + 1u;
        }
        if (x > 0u) {
            result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_GRID_NEIGHBOR8_NORTH_WEST);
            result.index[7] = base - width - 1u;
        }
    }
    if (x < last_column) {
        result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_GRID_NEIGHBOR8_EAST);
        result.index[2] = base + 1u;
        if (y < last_row) {
            result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_GRID_NEIGHBOR8_SOUTH_EAST);
            result.index[3] = base + width + 1u;
        }
    }
    if (y < last_row) {
        result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_GRID_NEIGHBOR8_SOUTH);
        result.index[4] = base + width;
        if (x > 0u) {
            result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_GRID_NEIGHBOR8_SOUTH_WEST);
            result.index[5] = base + width - 1u;
        }
    }
    if (x > 0u) {
        result.valid_mask = (uint8_t)(result.valid_mask | GRIDELIS_GRID_NEIGHBOR8_WEST);
        result.index[6] = base - 1u;
    }
    *neighbors = result;
    return true;
}
