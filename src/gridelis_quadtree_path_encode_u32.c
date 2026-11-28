#include <gridelis/trees/quadtree_path_encode_u32.h>

#include <stddef.h>

bool gridelis_quadtree_path_encode_u32(uint32_t x, uint32_t y, uint32_t depth,
                                uint32_t *path)
{
    uint32_t limit;
    uint32_t result = 0u;
    if (path == NULL || depth > 16u) return false;
    limit = depth == 16u ? UINT32_C(65536) : (UINT32_C(1) << depth);
    if (x >= limit || y >= limit) return false;
    for (uint32_t bit = depth; bit > 0u; --bit) {
        uint32_t q = ((x >> (bit - 1u)) & 1u) |
                     (((y >> (bit - 1u)) & 1u) << 1);
        result = (result << 2) | q;
    }
    *path = result;
    return true;
}
