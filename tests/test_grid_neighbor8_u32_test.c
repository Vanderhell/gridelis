#include <gridelis/grid/neighbor8_u32.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    gridelis_grid_neighbors8_u32 n={{0u},0u};
    CHECK(gridelis_grid_neighbor8_u32(3u,3u,1u,1u,&n));
    CHECK(n.valid_mask==UINT8_MAX);
    CHECK(n.index[0]==1u&&n.index[1]==2u&&n.index[2]==5u&&n.index[3]==8u);
    CHECK(n.index[4]==7u&&n.index[5]==6u&&n.index[6]==3u&&n.index[7]==0u);
    CHECK(gridelis_grid_neighbor8_u32(1u,1u,0u,0u,&n));
    CHECK(n.valid_mask==0u);
    for(unsigned i=0u;i<8u;++i) CHECK(n.index[i]==UINT32_MAX);
    n.valid_mask=0x5au;n.index[0]=4u;
    CHECK(!gridelis_grid_neighbor8_u32(0u,1u,0u,0u,&n));
    CHECK(n.valid_mask==0x5au&&n.index[0]==4u);
    CHECK(!gridelis_grid_neighbor8_u32(1u,1u,1u,0u,&n));
    CHECK(n.valid_mask==0x5au&&n.index[0]==4u);
    CHECK(!gridelis_grid_neighbor8_u32(1u,1u,0u,0u,0));
    return 0;
}
