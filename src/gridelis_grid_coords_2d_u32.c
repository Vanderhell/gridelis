#include <gridelis/grid/coords_2d_u32.h>

#include <stddef.h>

bool gridelis_grid_coords_2d_u32(uint32_t width, uint32_t height, uint32_t index,
                           uint32_t *x, uint32_t *y)
{
    uint64_t cells;
    uint32_t result_y;
    uint32_t result_x;
    if (width == 0u || height == 0u || x == NULL || y == NULL || x == y) {
        return false;
    }
    cells = (uint64_t)width * (uint64_t)height;
    if (cells > (uint64_t)UINT32_MAX + UINT64_C(1) || (uint64_t)index >= cells) {
        return false;
    }
    result_y = index / width;
    result_x = index - result_y * width;
    *x = result_x;
    *y = result_y;
    return true;
}
