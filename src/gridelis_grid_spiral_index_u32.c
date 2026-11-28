#include <gridelis/curves/spiral_index_u32.h>

#include <stddef.h>

bool gridelis_grid_spiral_index_u32(int32_t x, int32_t y, uint32_t *index)
{
    int64_t sx = (int64_t)x;
    int64_t sy = (int64_t)y;
    uint64_t ax;
    uint64_t ay;
    uint64_t radius;
    uint64_t offset;
    uint64_t side;
    uint64_t value;

    if (index == NULL) {
        return false;
    }
    ax = (uint64_t)(sx < 0 ? -sx : sx);
    ay = (uint64_t)(sy < 0 ? -sy : sy);
    radius = ax >= ay ? ax : ay;
    if (radius == 0u) {
        *index = 0u;
        return true;
    }
    if (radius > UINT64_C(32768)) {
        return false;
    }

    if (sx == (int64_t)radius && sy >= -((int64_t)radius - 1)) {
        offset = (uint64_t)(sy + (int64_t)radius - 1);
    } else if (sy == (int64_t)radius && sx < (int64_t)radius) {
        offset = UINT64_C(2) * radius +
                 (uint64_t)((int64_t)radius - 1 - sx);
    } else if (sx == -(int64_t)radius && sy < (int64_t)radius) {
        offset = UINT64_C(4) * radius +
                 (uint64_t)((int64_t)radius - 1 - sy);
    } else {
        offset = UINT64_C(6) * radius +
                 (uint64_t)(sx + (int64_t)radius - 1);
    }
    side = UINT64_C(2) * radius - 1u;
    value = side * side + offset;
    if (value > (uint64_t)UINT32_MAX) {
        return false;
    }
    *index = (uint32_t)value;
    return true;
}
