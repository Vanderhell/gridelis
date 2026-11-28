#include <gridelis/grid/index_2d_u32.h>

#include <stddef.h>

bool gridelis_grid_index_2d_u32(uint32_t width, uint32_t height,
                          uint32_t x, uint32_t y, uint32_t *index)
{
    uint64_t cells;
    uint64_t value;
    if (index == NULL || width == 0u || height == 0u || x >= width || y >= height) {
        return false;
    }
    cells = (uint64_t)width * (uint64_t)height;
    if (cells > (uint64_t)UINT32_MAX + UINT64_C(1)) {
        return false;
    }
    value = (uint64_t)y * (uint64_t)width + (uint64_t)x;
    *index = (uint32_t)value;
    return true;
}
