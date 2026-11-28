#include <gridelis/grid/snap_to_grid_i32.h>
#include <stddef.h>

bool gridelis_snap_to_grid_i32(int32_t value, int32_t origin, int32_t step,
                         int32_t *snapped)
{
    int64_t delta, q, r, magnitude, twice, result;
    if (snapped == NULL || step <= 0) return false;
    delta = (int64_t)value - origin;
    q = delta / step;
    r = delta % step;
    magnitude = r < 0 ? -r : r;
    twice = magnitude * 2;
    if (twice > step || (twice == step && q % 2 != 0))
        q += delta < 0 ? -1 : 1;
    result = (int64_t)origin + q * step;
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *snapped = (int32_t)result;
    return true;
}
