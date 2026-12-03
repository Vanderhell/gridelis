#include <gridelis/curves/hilbert2_index_u32.h>

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)

static void rotate(uint32_t side, uint32_t *x, uint32_t *y,
                   uint32_t rx, uint32_t ry)
{
    if (ry == 0u) {
        if (rx != 0u) {
            *x = side - 1u - *x;
            *y = side - 1u - *y;
        }
        { uint32_t temp = *x; *x = *y; *y = temp; }
    }
}

static void reference_coords(uint32_t index, uint32_t *x, uint32_t *y)
{
    uint32_t t = index, s;
    *x = 0u; *y = 0u;
    for (s = 1u; s < UINT32_C(65536); s <<= 1) {
        uint32_t rx = (t >> 1) & 1u;
        uint32_t ry = (t ^ rx) & 1u;
        rotate(s, x, y, rx, ry);
        *x += s * rx;
        *y += s * ry;
        t >>= 2;
    }
}

int main(void)
{
    uint32_t index = 77u;
    uint32_t x, y, expected_x, expected_y;
    uint32_t seed = UINT32_C(515);
    unsigned int i;
    CHECK(gridelis_hilbert2_index_u32(0u, 0u, &index) && index == 0u);
    CHECK(gridelis_hilbert2_index_u32(1u, 0u, &index) && index == 1u);
    CHECK(gridelis_hilbert2_index_u32(1u, 1u, &index) && index == 2u);
    CHECK(gridelis_hilbert2_index_u32(0u, 1u, &index) && index == 3u);
    CHECK(gridelis_hilbert2_index_u32(65535u, 0u, &index) && index == UINT32_MAX);
    index = 77u;
    CHECK(!gridelis_hilbert2_index_u32(65536u, 0u, &index) && index == 77u);
    CHECK(!gridelis_hilbert2_index_u32(0u, 65536u, &index) && index == 77u);
    CHECK(!gridelis_hilbert2_index_u32(0u, 0u, NULL));
    for (x = 0u; x < 256u; ++x) {
        for (y = 0u; y < 256u; ++y) {
            CHECK(gridelis_hilbert2_index_u32(x, y, &index));
            reference_coords(index, &expected_x, &expected_y);
            CHECK(expected_x == x && expected_y == y);
        }
    }
    for (i = 0u; i < 100000u; ++i) {
        seed = seed * UINT32_C(1664525) + UINT32_C(1013904223); x = seed & UINT32_C(65535);
        seed = seed * UINT32_C(1664525) + UINT32_C(1013904223); y = seed & UINT32_C(65535);
        CHECK(gridelis_hilbert2_index_u32(x, y, &index));
        reference_coords(index, &expected_x, &expected_y);
        CHECK(expected_x == x && expected_y == y);
    }
    return 0;
}
