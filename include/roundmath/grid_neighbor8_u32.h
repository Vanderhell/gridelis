/* Provisional public contract reconstructed from the imported implementation. */
#ifndef PC_COLLECTION2_GRID_NEIGHBOR8_U32_H
#define PC_COLLECTION2_GRID_NEIGHBOR8_U32_H
#include <stdbool.h>
#include <stdint.h>
#define RM_GRID_NEIGHBOR8_NORTH      UINT8_C(0x01)
#define RM_GRID_NEIGHBOR8_NORTH_EAST UINT8_C(0x02)
#define RM_GRID_NEIGHBOR8_EAST       UINT8_C(0x04)
#define RM_GRID_NEIGHBOR8_SOUTH_EAST UINT8_C(0x08)
#define RM_GRID_NEIGHBOR8_SOUTH      UINT8_C(0x10)
#define RM_GRID_NEIGHBOR8_SOUTH_WEST UINT8_C(0x20)
#define RM_GRID_NEIGHBOR8_WEST       UINT8_C(0x40)
#define RM_GRID_NEIGHBOR8_NORTH_WEST UINT8_C(0x80)
typedef struct { uint32_t index[8]; uint8_t valid_mask; } pc_grid_neighbors8_u32;
bool pc_grid_neighbor8_u32(uint32_t width,uint32_t height,uint32_t x,uint32_t y,pc_grid_neighbors8_u32 *neighbors);
#endif
