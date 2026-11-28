#ifndef GRIDELIS_GRID_WRAP_COORDS_I32_H
#define GRIDELIS_GRID_WRAP_COORDS_I32_H

#include <stdbool.h>
#include <stdint.h>

/* Wrap signed coordinates into a nonempty toroidal grid. Outputs must differ. */
bool gridelis_grid_wrap_coords_i32(int32_t x, int32_t y,
                             uint32_t width, uint32_t height,
                             uint32_t *wrapped_x, uint32_t *wrapped_y);

#endif /* GRIDELIS_GRID_WRAP_COORDS_I32_H */
