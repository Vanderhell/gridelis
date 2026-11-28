#include <gridelis/grid/index_2d_u32.h>

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint32_t index;
    if (!gridelis_grid_index_2d_u32(16u, 12u, 3u, 4u, &index)) {
        return 1;
    }
    printf("cell index: %" PRIu32 "\n", index);
    return 0;
}
