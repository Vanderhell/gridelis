#ifndef GRIDELIS_CURVES_SPIRAL_INDEX_U32_H
#define GRIDELIS_CURVES_SPIRAL_INDEX_U32_H

#include <stdbool.h>
#include <stdint.h>

/* Checked index in the square spiral starting at (0,0), then (1,0),
 * turning counter-clockwise. Failure preserves index. */
bool gridelis_grid_spiral_index_u32(int32_t x, int32_t y, uint32_t *index);

#endif /* GRIDELIS_CURVES_SPIRAL_INDEX_U32_H */
