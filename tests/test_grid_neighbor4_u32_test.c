#include <gridelis/grid/neighbor4_u32.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    gridelis_grid_neighbors4_u32 n = {{99u,99u,99u,99u}, UINT8_C(0xff)};
    CHECK(gridelis_grid_neighbor4_u32(2u,2u,0u,0u,&n));
    CHECK(n.valid_mask == (GRIDELIS_GRID_NEIGHBOR_EAST|GRIDELIS_GRID_NEIGHBOR_SOUTH));
    CHECK(n.index[0] == UINT32_MAX && n.index[1] == 1u && n.index[2] == 2u && n.index[3] == UINT32_MAX);
    CHECK(gridelis_grid_neighbor4_u32(2u,2u,1u,1u,&n));
    CHECK(n.valid_mask == (GRIDELIS_GRID_NEIGHBOR_NORTH|GRIDELIS_GRID_NEIGHBOR_WEST));
    CHECK(n.index[0] == 1u && n.index[1] == UINT32_MAX && n.index[2] == UINT32_MAX && n.index[3] == 2u);
    n.valid_mask=0xa5u; n.index[0]=7u;
    CHECK(!gridelis_grid_neighbor4_u32(0u,2u,0u,0u,&n));
    CHECK(n.valid_mask==0xa5u && n.index[0]==7u);
    CHECK(!gridelis_grid_neighbor4_u32(2u,2u,2u,0u,&n));
    CHECK(n.valid_mask==0xa5u && n.index[0]==7u);
    CHECK(!gridelis_grid_neighbor4_u32(2u,2u,0u,0u,0));
    return 0;
}
