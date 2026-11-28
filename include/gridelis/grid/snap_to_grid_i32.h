#ifndef GRIDELIS_GRID_SNAP_TO_GRID_I32_H
#define GRIDELIS_GRID_SNAP_TO_GRID_I32_H

#include <stdbool.h>
#include <stdint.h>
/* Snap to origin + k*step, nearest-even grid index. */
bool gridelis_snap_to_grid_i32(int32_t value, int32_t origin, int32_t step,
                         int32_t *snapped);

#endif /* GRIDELIS_GRID_SNAP_TO_GRID_I32_H */
