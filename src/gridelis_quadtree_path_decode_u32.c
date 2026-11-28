#include <gridelis/trees/quadtree_path_decode_u32.h>

#include <stddef.h>

bool gridelis_quadtree_path_decode_u32(uint32_t path, uint32_t depth,
                                uint32_t *x, uint32_t *y)
{
    uint32_t decoded_x=0u, decoded_y=0u;
    if (x==NULL || y==NULL || x==y || depth>16u) return false;
    if (depth<16u && path >= (UINT32_C(1) << (2u*depth))) return false;
    for (uint32_t level=depth; level>0u; --level) {
        uint32_t q=(path>>(2u*(level-1u)))&3u;
        decoded_x=(decoded_x<<1)|(q&1u);
        decoded_y=(decoded_y<<1)|((q>>1)&1u);
    }
    *x=decoded_x;
    *y=decoded_y;
    return true;
}
