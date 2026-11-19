#ifndef PRIMITIVECORE_QUADTREE_PATH_ENCODE_U32_H
#define PRIMITIVECORE_QUADTREE_PATH_ENCODE_U32_H
#include <stdbool.h>
#include <stdint.h>

/* Encode depth d (0..16) coordinates into a root-to-leaf 2-bit quadrant path.
 * At each level q=(x_bit)|(y_bit<<1), scanned most-significant first.
 * Failure preserves path. */
bool pc_quadtree_path_encode_u32(uint32_t x, uint32_t y, uint32_t depth,
                                uint32_t *path);
#endif
