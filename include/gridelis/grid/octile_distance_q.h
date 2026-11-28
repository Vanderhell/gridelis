#ifndef GRIDELIS_GRID_OCTILE_DISTANCE_Q_H
#define GRIDELIS_GRID_OCTILE_DISTANCE_Q_H

#include <stdint.h>

/* Q16.16 octile approximation: max(dx,dy) + min(dx,dy)*K/2^32,
 * K=round((sqrt(2)-1)*2^32)=1779033704; nearest-even output. */
uint64_t gridelis_grid_octile_distance_q(uint32_t ax, uint32_t ay,
                                  uint32_t bx, uint32_t by);

#endif /* GRIDELIS_GRID_OCTILE_DISTANCE_Q_H */
