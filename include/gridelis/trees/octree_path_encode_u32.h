#ifndef GRIDELIS_TREES_OCTREE_PATH_ENCODE_U32_H
#define GRIDELIS_TREES_OCTREE_PATH_ENCODE_U32_H

#include <stdbool.h>
#include <stdint.h>

/* Encode depth d (0..10) coordinates into root-to-leaf 3-bit octants.
 * q=x_bit|(y_bit<<1)|(z_bit<<2), scanned most-significant first.
 * Failure preserves path. */
bool gridelis_octree_path_encode_u32(uint32_t x, uint32_t y, uint32_t z,
                              uint32_t depth, uint32_t *path);

#endif /* GRIDELIS_TREES_OCTREE_PATH_ENCODE_U32_H */
