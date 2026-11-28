#ifndef GRIDELIS_GRID_NEIGHBOR8_U32_H
#define GRIDELIS_GRID_NEIGHBOR8_U32_H

#include <stdbool.h>
#include <stdint.h>
#define GRIDELIS_GRID_NEIGHBOR8_NORTH      UINT8_C(0x01)
#define GRIDELIS_GRID_NEIGHBOR8_NORTH_EAST UINT8_C(0x02)
#define GRIDELIS_GRID_NEIGHBOR8_EAST       UINT8_C(0x04)
#define GRIDELIS_GRID_NEIGHBOR8_SOUTH_EAST UINT8_C(0x08)
#define GRIDELIS_GRID_NEIGHBOR8_SOUTH      UINT8_C(0x10)
#define GRIDELIS_GRID_NEIGHBOR8_SOUTH_WEST UINT8_C(0x20)
#define GRIDELIS_GRID_NEIGHBOR8_WEST       UINT8_C(0x40)
#define GRIDELIS_GRID_NEIGHBOR8_NORTH_WEST UINT8_C(0x80)
typedef struct { uint32_t index[8]; uint8_t valid_mask; } gridelis_grid_neighbors8_u32;
bool gridelis_grid_neighbor8_u32(uint32_t width,uint32_t height,uint32_t x,uint32_t y,gridelis_grid_neighbors8_u32 *neighbors);

#endif /* GRIDELIS_GRID_NEIGHBOR8_U32_H */
