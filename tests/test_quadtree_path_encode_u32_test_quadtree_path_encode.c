#include <gridelis/trees/quadtree_path_encode_u32.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)

static uint32_t next_random(uint32_t *s)
{ *s=*s*UINT32_C(1664525)+UINT32_C(1013904223); return *s; }

static uint32_t oracle(uint32_t x,uint32_t y,uint32_t d)
{
    uint32_t p=0u;
    for (uint32_t i=d;i>0u;--i) {
        uint32_t q=((x>>(i-1u))&1u)|(((y>>(i-1u))&1u)<<1);
        p=p*4u+q;
    }
    return p;
}

int main(void)
{
    uint32_t p=77u, seed=UINT32_C(0x1895);
    CHECK(gridelis_quadtree_path_encode_u32(0,0,0,&p) && p==0u);
    CHECK(gridelis_quadtree_path_encode_u32(3,2,2,&p) && p==13u);
    CHECK(gridelis_quadtree_path_encode_u32(65535u,65535u,16,&p) && p==UINT32_MAX);
    for (uint32_t d=0;d<=6;++d)
        for (uint32_t y=0;y<(1u<<d);++y)
            for (uint32_t x=0;x<(1u<<d);++x) {
                CHECK(gridelis_quadtree_path_encode_u32(x,y,d,&p));
                CHECK(p==oracle(x,y,d));
            }
    for (uint32_t i=0;i<100000u;++i) {
        uint32_t d=next_random(&seed)%17u;
        uint32_t mask=d==16u?UINT32_C(65535):((1u<<d)-1u);
        uint32_t x=next_random(&seed)&mask, y=next_random(&seed)&mask;
        CHECK(gridelis_quadtree_path_encode_u32(x,y,d,&p));
        CHECK(p==oracle(x,y,d));
    }
    p=77u;
    CHECK(!gridelis_quadtree_path_encode_u32(0,0,17,&p) && p==77u);
    CHECK(!gridelis_quadtree_path_encode_u32(65536u,0,16,&p) && p==77u);
    CHECK(!gridelis_quadtree_path_encode_u32(0,0,0,NULL));
    return 0;
}
