#include <gridelis/grid/chebyshev_distance_u32.h>

uint32_t gridelis_grid_chebyshev_distance_u32(uint32_t ax, uint32_t ay,
                                        uint32_t bx, uint32_t by)
{
    uint32_t dx = ax >= bx ? ax - bx : bx - ax;
    uint32_t dy = ay >= by ? ay - by : by - ay;
    return dx >= dy ? dx : dy;
}
