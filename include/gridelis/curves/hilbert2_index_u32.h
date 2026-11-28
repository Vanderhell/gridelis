#ifndef GRIDELIS_CURVES_HILBERT2_INDEX_U32_H
#define GRIDELIS_CURVES_HILBERT2_INDEX_U32_H

#include <stdbool.h>
#include <stdint.h>

/* Index a 2D point in the fixed 16-bit-per-axis Hilbert curve. Failure
 * preserves index. */
bool gridelis_hilbert2_index_u32(uint32_t x, uint32_t y, uint32_t *index);

#endif /* GRIDELIS_CURVES_HILBERT2_INDEX_U32_H */
