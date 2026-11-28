#include <gridelis/grid/manhattan_distance_u32.h>

uint64_t gridelis_grid_manhattan_distance_u32(uint32_t ax, uint32_t ay,
                                        uint32_t bx, uint32_t by)
{
    uint32_t dx = ax >= bx ? ax - bx : bx - ax;
    uint32_t dy = ay >= by ? ay - by : by - ay;
    return (uint64_t)dx + (uint64_t)dy;
}
