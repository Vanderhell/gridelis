#ifndef RM_HILBERT2_INDEX_U32_H
#define RM_HILBERT2_INDEX_U32_H
#include <stdbool.h>
#include <stdint.h>

/* Index a 2D point in the fixed 16-bit-per-axis Hilbert curve. Failure
 * preserves index. */
bool pc_hilbert2_index_u32(uint32_t x, uint32_t y, uint32_t *index);
#endif
