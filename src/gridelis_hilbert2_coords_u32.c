#include <gridelis/curves/hilbert2_coords_u32.h>

#include <stddef.h>

static void rotate(uint32_t side, uint32_t *x, uint32_t *y,
                   uint32_t rx, uint32_t ry)
{
    if (ry == 0u) {
        if (rx != 0u) {
            *x = side - 1u - *x;
            *y = side - 1u - *y;
        }
        {
            uint32_t temp = *x;
            *x = *y;
            *y = temp;
        }
    }
}

bool gridelis_hilbert2_coords_u32(uint32_t index, uint32_t *x, uint32_t *y)
{
    uint32_t result_x = 0u, result_y = 0u;
    uint32_t t = index;
    uint32_t scale;
    if (x == NULL || y == NULL || x == y) {
        return false;
    }
    for (scale = 1u; scale < UINT32_C(65536); scale <<= 1) {
        uint32_t rx = (t >> 1) & 1u;
        uint32_t ry = (t ^ rx) & 1u;
        rotate(scale, &result_x, &result_y, rx, ry);
        result_x += scale * rx;
        result_y += scale * ry;
        t >>= 2;
    }
    *x = result_x;
    *y = result_y;
    return true;
}
