#include <gridelis/trees/quadtree_path_decode_u32.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)

static uint32_t next_random(uint32_t *s)
{ *s=*s*UINT32_C(1664525)+UINT32_C(1013904223); return *s; }

static void oracle(uint32_t path,uint32_t depth,uint32_t *x,uint32_t *y)
{
    *x=0u; *y=0u;
    for (uint32_t i=depth;i>0u;--i) {
        uint32_t q=(path>>(2u*(i-1u)))&3u;
        *x=*x*2u+(q&1u); *y=*y*2u+((q>>1)&1u);
    }
}

int main(void)
{
    uint32_t x=77u,y=88u,seed=UINT32_C(0x1896);
    CHECK(gridelis_quadtree_path_decode_u32(0u,0u,&x,&y) && x==0u && y==0u);
    CHECK(gridelis_quadtree_path_decode_u32(13u,2u,&x,&y) && x==3u && y==2u);
    CHECK(gridelis_quadtree_path_decode_u32(UINT32_MAX,16u,&x,&y) && x==65535u && y==65535u);
    for (uint32_t d=0;d<=6u;++d)
        for (uint32_t p=0;p<(1u<<(2u*d));++p) {
            uint32_t ex,ey; oracle(p,d,&ex,&ey);
            CHECK(gridelis_quadtree_path_decode_u32(p,d,&x,&y));
            CHECK(x==ex && y==ey);
        }
    for (uint32_t i=0;i<100000u;++i) {
        uint32_t d=next_random(&seed)%17u;
        uint32_t p=d==16u?next_random(&seed):(next_random(&seed)&((1u<<(2u*d))-1u));
        uint32_t ex,ey; oracle(p,d,&ex,&ey);
        CHECK(gridelis_quadtree_path_decode_u32(p,d,&x,&y));
        CHECK(x==ex && y==ey);
    }
    x=77u; y=88u;
    CHECK(!gridelis_quadtree_path_decode_u32(4u,1u,&x,&y) && x==77u && y==88u);
    CHECK(!gridelis_quadtree_path_decode_u32(0u,17u,&x,&y) && x==77u && y==88u);
    CHECK(!gridelis_quadtree_path_decode_u32(0u,0u,NULL,&y) && y==88u);
    CHECK(!gridelis_quadtree_path_decode_u32(0u,0u,&x,&x) && x==77u);
    return 0;
}
