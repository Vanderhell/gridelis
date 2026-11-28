#include <gridelis/curves/hilbert2_index_u32.h>

#include <stddef.h>

#define GRIDELIS_HILBERT_SIDE UINT32_C(65536)

static void rotate(uint32_t *x, uint32_t *y, uint32_t rx, uint32_t ry)
{
    if (ry == 0u) {
        if (rx != 0u) {
            *x = GRIDELIS_HILBERT_SIDE - 1u - *x;
            *y = GRIDELIS_HILBERT_SIDE - 1u - *y;
        }
        {
            uint32_t temp = *x;
            *x = *y;
            *y = temp;
        }
    }
}

bool gridelis_hilbert2_index_u32(uint32_t x, uint32_t y, uint32_t *index)
{
    uint32_t s;
    uint64_t distance = 0u;
    if (index == NULL || x >= GRIDELIS_HILBERT_SIDE || y >= GRIDELIS_HILBERT_SIDE) {
        return false;
    }
    for (s = GRIDELIS_HILBERT_SIDE >> 1; s != 0u; s >>= 1) {
        uint32_t rx = (x & s) != 0u ? 1u : 0u;
        uint32_t ry = (y & s) != 0u ? 1u : 0u;
        uint64_t step = (uint64_t)s * (uint64_t)s;
        distance += step * (uint64_t)((3u * rx) ^ ry);
        rotate(&x, &y, rx, ry);
    }
    *index = (uint32_t)distance;
    return true;
}
