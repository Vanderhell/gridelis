#include <gridelis/trees/octree_path_encode_u32.h>

#include <stddef.h>

bool gridelis_octree_path_encode_u32(uint32_t x, uint32_t y, uint32_t z,
                              uint32_t depth, uint32_t *path)
{
    uint32_t limit, result=0u;
    if (path==NULL || depth>10u) return false;
    limit=UINT32_C(1)<<depth;
    if (x>=limit || y>=limit || z>=limit) return false;
    for (uint32_t bit=depth;bit>0u;--bit) {
        uint32_t q=((x>>(bit-1u))&1u) |
                   (((y>>(bit-1u))&1u)<<1) |
                   (((z>>(bit-1u))&1u)<<2);
        result=(result<<3)|q;
    }
    *path=result;
    return true;
}
