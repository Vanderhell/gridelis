#include <gridelis/curves/spiral_index_u32.h>

#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)

int main(void)
{
    uint32_t index = UINT32_C(99);
    uint32_t radius;
    CHECK(gridelis_grid_spiral_index_u32(0, 0, &index) && index == 0u);
    CHECK(gridelis_grid_spiral_index_u32(1, 0, &index) && index == 1u);
    CHECK(gridelis_grid_spiral_index_u32(1, 1, &index) && index == 2u);
    CHECK(gridelis_grid_spiral_index_u32(0, 1, &index) && index == 3u);
    CHECK(gridelis_grid_spiral_index_u32(-1, 1, &index) && index == 4u);
    CHECK(gridelis_grid_spiral_index_u32(-1, 0, &index) && index == 5u);
    CHECK(gridelis_grid_spiral_index_u32(-1, -1, &index) && index == 6u);
    CHECK(gridelis_grid_spiral_index_u32(0, -1, &index) && index == 7u);
    CHECK(gridelis_grid_spiral_index_u32(1, -1, &index) && index == 8u);

    for (radius = 1u; radius <= 512u; ++radius) {
        int32_t r = (int32_t)radius;
        int32_t v;
        uint32_t expected = (UINT32_C(2) * radius - 1u) *
                            (UINT32_C(2) * radius - 1u);
        for (v = -r + 1; v <= r; ++v) {
            CHECK(gridelis_grid_spiral_index_u32(r, v, &index));
            CHECK(index == expected++);
        }
        for (v = r - 1; v >= -r; --v) {
            CHECK(gridelis_grid_spiral_index_u32(v, r, &index));
            CHECK(index == expected++);
        }
        for (v = r - 1; v >= -r; --v) {
            CHECK(gridelis_grid_spiral_index_u32(-r, v, &index));
            CHECK(index == expected++);
        }
        for (v = -r + 1; v <= r; ++v) {
            CHECK(gridelis_grid_spiral_index_u32(v, -r, &index));
            CHECK(index == expected++);
        }
        CHECK(expected == (UINT32_C(2) * radius + 1u) *
                           (UINT32_C(2) * radius + 1u));
    }

    index = UINT32_C(1234);
    CHECK(!gridelis_grid_spiral_index_u32(INT32_MIN, 0, &index));
    CHECK(index == UINT32_C(1234));
    CHECK(!gridelis_grid_spiral_index_u32(0, 32769, &index));
    CHECK(index == UINT32_C(1234));
    CHECK(gridelis_grid_spiral_index_u32(32768, -32767, &index));
    CHECK(index == UINT32_C(4294836225));
    CHECK(gridelis_grid_spiral_index_u32(32768, 32768, &index));
    CHECK(index == UINT32_C(4294901760));
    CHECK(gridelis_grid_spiral_index_u32(-32767, 32768, &index));
    CHECK(index == UINT32_MAX);
    CHECK(!gridelis_grid_spiral_index_u32(-32768, 32768, &index));
    CHECK(index == UINT32_MAX);
    CHECK(!gridelis_grid_spiral_index_u32(0, 0, 0));
    return 0;
}
