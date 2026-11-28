#include <gridelis/grid/octile_distance_q.h>

#define GRIDELIS_OCTILE_K_Q32 UINT64_C(1779033704)
#define GRIDELIS_Q16_ONE UINT64_C(65536)

uint64_t gridelis_grid_octile_distance_q(uint32_t ax, uint32_t ay,
                                  uint32_t bx, uint32_t by)
{
    uint32_t dx = ax >= bx ? ax - bx : bx - ax;
    uint32_t dy = ay >= by ? ay - by : by - ay;
    uint32_t major = dx >= dy ? dx : dy;
    uint32_t minor = dx >= dy ? dy : dx;
    uint64_t product = (uint64_t)minor * GRIDELIS_OCTILE_K_Q32;
    uint64_t fractional_q16 = product >> 16;
    uint64_t remainder = product & UINT64_C(0xFFFF);
    uint64_t result;
    if (remainder > UINT64_C(0x8000) ||
        (remainder == UINT64_C(0x8000) && (fractional_q16 & UINT64_C(1)) != 0u)) {
        ++fractional_q16;
    }
    result = (uint64_t)major * GRIDELIS_Q16_ONE + fractional_q16;
    return result;
}
