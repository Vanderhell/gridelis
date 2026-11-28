#ifndef GRIDELIS_LAYOUT_GRID_CELL_I32_H
#define GRIDELIS_LAYOUT_GRID_CELL_I32_H

#include <stdbool.h>
#include <stdint.h>
typedef struct { int32_t x,y,width,height; } gridelis_layout_cell_i32_t;
bool gridelis_layout_grid_cell_i32(int32_t origin_x,int32_t origin_y,
                             int32_t width,int32_t height,
                             int32_t columns,int32_t rows,
                             int32_t column,int32_t row,
                             gridelis_layout_cell_i32_t *cell);

#endif /* GRIDELIS_LAYOUT_GRID_CELL_I32_H */
