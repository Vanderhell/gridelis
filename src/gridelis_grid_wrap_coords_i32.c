#include <gridelis/grid/wrap_coords_i32.h>
#include <stddef.h>

static uint32_t wrap_axis(int32_t coordinate, uint32_t extent)
{
    uint32_t remainder;
    if (coordinate >= 0) {
        return (uint32_t)coordinate % extent;
    }
    remainder = (uint32_t)(-(int64_t)coordinate) % extent;
    return remainder == 0u ? 0u : extent - remainder;
}

bool gridelis_grid_wrap_coords_i32(int32_t x, int32_t y,
                             uint32_t width, uint32_t height,
                             uint32_t *wrapped_x, uint32_t *wrapped_y)
{
    uint32_t result_x;
    uint32_t result_y;
    if (width == 0u || height == 0u || wrapped_x == NULL || wrapped_y == NULL ||
        wrapped_x == wrapped_y) {
        return false;
    }
    result_x = wrap_axis(x, width);
    result_y = wrap_axis(y, height);
    *wrapped_x = result_x;
    *wrapped_y = result_y;
    return true;
}
