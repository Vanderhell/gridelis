/* Provisional public contract reconstructed from the imported implementation. */
#ifndef PC_COLLECTION2_GRID_NEIGHBOR4_U32_H
#define PC_COLLECTION2_GRID_NEIGHBOR4_U32_H
#include <stdbool.h>
#include <stdint.h>

#define RM_GRID_NEIGHBOR_NORTH UINT8_C(0x01)
#define RM_GRID_NEIGHBOR_EAST  UINT8_C(0x02)
#define RM_GRID_NEIGHBOR_SOUTH UINT8_C(0x04)
#define RM_GRID_NEIGHBOR_WEST  UINT8_C(0x08)

typedef struct {
    uint32_t index[4]; /* north, east, south, west; absent entries are UINT32_MAX */
    uint8_t valid_mask;
} pc_grid_neighbors4_u32;

bool pc_grid_neighbor4_u32(uint32_t width, uint32_t height,
                           uint32_t x, uint32_t y,
                           pc_grid_neighbors4_u32 *neighbors);
#endif
