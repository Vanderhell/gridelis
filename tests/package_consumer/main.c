#include <stdint.h>
#include <gridelis/grid/chebyshev_distance_u32.h>

int main(void)
{
    return gridelis_grid_chebyshev_distance_u32(0u, 0u, UINT32_MAX, 7u) == UINT32_MAX ? 0 : 1;
}
