#include <gridelis/layout/grid_span_i32.h>
#include <stddef.h>

bool gridelis_layout_grid_span_i32(int32_t total, int32_t count, int32_t index,
                             int32_t *start, int32_t *length)
{
    int64_t first;
    int64_t last;
    if (start == NULL || length == NULL || start == length || total < 0 || count <= 0 ||
        index < 0 || index >= count) {
        return false;
    }
    first = (int64_t)index * (int64_t)total / (int64_t)count;
    last = ((int64_t)index + INT64_C(1)) * (int64_t)total / (int64_t)count;
    *start = (int32_t)first;
    *length = (int32_t)(last - first);
    return true;
}
