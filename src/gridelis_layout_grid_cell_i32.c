#include <gridelis/layout/grid_cell_i32.h>
#include <limits.h>
#include <stddef.h>
bool gridelis_layout_grid_cell_i32(int32_t ox,int32_t oy,int32_t w,int32_t h,
                             int32_t cols,int32_t rows,int32_t col,int32_t row,
                             gridelis_layout_cell_i32_t *out)
{
    int64_t x0,x1,y0,y1,ax,ay,right,bottom;gridelis_layout_cell_i32_t c;
    if(out==NULL||w<0||h<0||cols<=0||rows<=0||col<0||row<0||col>=cols||row>=rows)return false;
    x0=(int64_t)col*w/cols;x1=(int64_t)(col+1)*w/cols;
    y0=(int64_t)row*h/rows;y1=(int64_t)(row+1)*h/rows;
    ax=(int64_t)ox+x0;ay=(int64_t)oy+y0;
    right=ax+(x1-x0);bottom=ay+(y1-y0);
    if(ax<INT32_MIN||ax>INT32_MAX||ay<INT32_MIN||ay>INT32_MAX||right>INT32_MAX||bottom>INT32_MAX)return false;
    c.x=(int32_t)ax;c.y=(int32_t)ay;c.width=(int32_t)(x1-x0);c.height=(int32_t)(y1-y0);
    *out=c;return true;
}
