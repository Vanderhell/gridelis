#ifndef RM_HILBERT2_COORDS_U32_H
#define RM_HILBERT2_COORDS_U32_H
#include <stdbool.h>
#include <stdint.h>

/* Decode a uint32 Hilbert index in the fixed 16-bit-per-axis square.
 * Outputs must be non-null and distinct; failure preserves both. */
bool pc_hilbert2_coords_u32(uint32_t index, uint32_t *x, uint32_t *y);
#endif
