#ifndef GRIDELIS_TREES_OCTREE_PATH_DECODE_U32_H
#define GRIDELIS_TREES_OCTREE_PATH_DECODE_U32_H

#include <stdbool.h>
#include <stdint.h>

/* Decode a root-to-leaf path of depth 0..10, q bit0=x, bit1=y, bit2=z.
 * Invalid input preserves all three outputs. */
bool gridelis_octree_path_decode_u32(uint32_t path, uint32_t depth,
                              uint32_t *x, uint32_t *y, uint32_t *z);

#endif /* GRIDELIS_TREES_OCTREE_PATH_DECODE_U32_H */
