#include <gridelis/curves/spiral_coords_i32.h>

#include <stddef.h>

bool gridelis_grid_spiral_coords_i32(uint32_t index, int32_t *x, int32_t *y)
{
    uint32_t low = 1u;
    uint32_t high = UINT32_C(32769);
    uint32_t radius;
    uint64_t side;
    uint64_t first;
    uint64_t offset;
    int64_t result_x;
    int64_t result_y;

    if (x == NULL || y == NULL || x == y) {
        return false;
    }
    if (index == 0u) {
        *x = 0;
        *y = 0;
        return true;
    }

    while (high - low > 1u) {
        uint32_t middle = low + (high - low) / 2u;
        uint64_t edge = UINT64_C(2) * middle - 1u;
        uint64_t ring_start = edge * edge;
        if (ring_start <= (uint64_t)index) {
            low = middle;
        } else {
            high = middle;
        }
    }
    radius = low;
    side = UINT64_C(2) * radius;
    first = (side - 1u) * (side - 1u);
    offset = (uint64_t)index - first;

    if (offset < side) {
        result_x = (int64_t)radius;
        result_y = -(int64_t)radius + 1 + (int64_t)offset;
    } else if (offset < UINT64_C(2) * side) {
        offset -= side;
        result_x = (int64_t)radius - 1 - (int64_t)offset;
        result_y = (int64_t)radius;
    } else if (offset < UINT64_C(3) * side) {
        offset -= UINT64_C(2) * side;
        result_x = -(int64_t)radius;
        result_y = (int64_t)radius - 1 - (int64_t)offset;
    } else {
        offset -= UINT64_C(3) * side;
        result_x = -(int64_t)radius + 1 + (int64_t)offset;
        result_y = -(int64_t)radius;
    }

    *x = (int32_t)result_x;
    *y = (int32_t)result_y;
    return true;
}
