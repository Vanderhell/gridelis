#include <gridelis/trees/octree_path_decode_u32.h>

#include <stddef.h>

bool gridelis_octree_path_decode_u32(uint32_t path, uint32_t depth,
                              uint32_t *x, uint32_t *y, uint32_t *z)
{
    uint32_t dx=0u,dy=0u,dz=0u;
    if (x==NULL || y==NULL || z==NULL || x==y || x==z || y==z || depth>10u)
        return false;
    if (path >= (UINT32_C(1) << (3u*depth))) return false;
    for (uint32_t level=depth;level>0u;--level) {
        uint32_t q=(path>>(3u*(level-1u)))&7u;
        dx=(dx<<1)|(q&1u);
        dy=(dy<<1)|((q>>1)&1u);
        dz=(dz<<1)|((q>>2)&1u);
    }
    *x=dx; *y=dy; *z=dz;
    return true;
}
