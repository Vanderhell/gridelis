#ifndef GRIDELIS_TREES_QUADTREE_PATH_DECODE_U32_H
#define GRIDELIS_TREES_QUADTREE_PATH_DECODE_U32_H

#include <stdbool.h>
#include <stdint.h>

/* Decode a root-to-leaf 2-bit quadrant path (x bit at q bit 0, y at bit 1),
 * with explicit depth 0..16. Invalid input preserves both outputs. */
bool gridelis_quadtree_path_decode_u32(uint32_t path, uint32_t depth,
                                uint32_t *x, uint32_t *y);

#endif /* GRIDELIS_TREES_QUADTREE_PATH_DECODE_U32_H */
