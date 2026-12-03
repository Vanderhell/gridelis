#include <stdint.h>
#include <stdio.h>
#include <gridelis/grid/chebyshev_distance_u32.h>
#include <gridelis/grid/coords_2d_u32.h>
#include <gridelis/grid/index_2d_u32.h>
#include <gridelis/grid/manhattan_distance_u32.h>
#include <gridelis/grid/neighbor4_u32.h>
#include <gridelis/grid/neighbor8_u32.h>
#include <gridelis/curves/spiral_coords_i32.h>
#include <gridelis/curves/spiral_index_u32.h>
#include <gridelis/curves/hilbert2_coords_u32.h>
#include <gridelis/curves/hilbert2_index_u32.h>
#include <gridelis/layout/grid_cell_i32.h>
#include <gridelis/layout/grid_span_i32.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "check failed at %s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static uint32_t absdiff_u32(uint32_t a, uint32_t b)
{
    return a >= b ? a - b : b - a;
}

int main(void)
{
    uint32_t seed = UINT32_C(0x4f1bbcdc);
    uint32_t i;

    CHECK(gridelis_grid_chebyshev_distance_u32(0u, 0u, UINT32_MAX, 3u) == UINT32_MAX);
    CHECK(gridelis_grid_manhattan_distance_u32(0u, 0u, UINT32_MAX, UINT32_MAX) ==
          UINT64_C(2) * UINT32_MAX);
    for (i = 0u; i < 100000u; ++i) {
        uint32_t ax = next_u32(&seed), ay = next_u32(&seed);
        uint32_t bx = next_u32(&seed), by = next_u32(&seed);
        uint32_t dx = absdiff_u32(ax, bx), dy = absdiff_u32(ay, by);
        uint32_t maxd = dx >= dy ? dx : dy;
        CHECK(gridelis_grid_chebyshev_distance_u32(ax, ay, bx, by) == maxd);
        CHECK(gridelis_grid_manhattan_distance_u32(ax, ay, bx, by) ==
              (uint64_t)dx + (uint64_t)dy);
    }

    for (i = 0u; i < 100000u; ++i) {
        uint32_t w = next_u32(&seed) % 65536u + 1u;
        uint32_t h = next_u32(&seed) % 65536u + 1u;
        uint32_t x = next_u32(&seed) % w, y = next_u32(&seed) % h;
        uint32_t index = 0u, ox = UINT32_MAX, oy = UINT32_MAX;
        uint32_t flat = y * w + x;
        CHECK(gridelis_grid_index_2d_u32(w, h, x, y, &index));
        CHECK(index == flat);
        CHECK(gridelis_grid_coords_2d_u32(w, h, flat, &ox, &oy));
        CHECK(ox == x && oy == y);
        ox = 7u; oy = 9u;
        CHECK(!gridelis_grid_coords_2d_u32(w, h, w * h, &ox, &oy));
        CHECK(ox == 7u && oy == 9u);
    }
    {
        uint32_t out = UINT32_C(0xdeadbeef);
        CHECK(!gridelis_grid_index_2d_u32(0u, 1u, 0u, 0u, &out));
        CHECK(out == UINT32_C(0xdeadbeef));
        CHECK(!gridelis_grid_index_2d_u32(3u, 4u, 3u, 0u, &out));
        CHECK(out == UINT32_C(0xdeadbeef));
    }

    /* Compare neighbor masks and indices with independent coordinate rules. */
    for (i = 0u; i < 100000u; ++i) {
        const uint32_t w = next_u32(&seed) % 65536u + 1u;
        const uint32_t h = next_u32(&seed) % 65536u + 1u;
        const uint32_t x = next_u32(&seed) % w;
        const uint32_t y = next_u32(&seed) % h;
        const uint64_t base = (uint64_t)y * w + x;
        gridelis_grid_neighbors4_u32 actual4;
        gridelis_grid_neighbors8_u32 actual8;
        uint32_t expected4[4] = {UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX};
        uint32_t expected8[8] = {UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX,
                                 UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX};
        uint8_t mask4 = 0u, mask8 = 0u;

        if (y != 0u) {
            expected4[0] = (uint32_t)(base - w);
            mask4 = (uint8_t)(mask4 | GRIDELIS_GRID_NEIGHBOR_NORTH);
            expected8[0] = (uint32_t)(base - w);
            mask8 = (uint8_t)(mask8 | GRIDELIS_GRID_NEIGHBOR8_NORTH);
            if (x + 1u < w) {
                expected8[1] = (uint32_t)(base - w + 1u);
                mask8 = (uint8_t)(mask8 | GRIDELIS_GRID_NEIGHBOR8_NORTH_EAST);
            }
            if (x != 0u) {
                expected8[7] = (uint32_t)(base - w - 1u);
                mask8 = (uint8_t)(mask8 | GRIDELIS_GRID_NEIGHBOR8_NORTH_WEST);
            }
        }
        if (x + 1u < w) {
            expected4[1] = (uint32_t)(base + 1u);
            mask4 = (uint8_t)(mask4 | GRIDELIS_GRID_NEIGHBOR_EAST);
            expected8[2] = (uint32_t)(base + 1u);
            mask8 = (uint8_t)(mask8 | GRIDELIS_GRID_NEIGHBOR8_EAST);
            if (y + 1u < h) {
                expected8[3] = (uint32_t)(base + w + 1u);
                mask8 = (uint8_t)(mask8 | GRIDELIS_GRID_NEIGHBOR8_SOUTH_EAST);
            }
        }
        if (y + 1u < h) {
            expected4[2] = (uint32_t)(base + w);
            mask4 = (uint8_t)(mask4 | GRIDELIS_GRID_NEIGHBOR_SOUTH);
            expected8[4] = (uint32_t)(base + w);
            mask8 = (uint8_t)(mask8 | GRIDELIS_GRID_NEIGHBOR8_SOUTH);
            if (x != 0u) {
                expected8[5] = (uint32_t)(base + w - 1u);
                mask8 = (uint8_t)(mask8 | GRIDELIS_GRID_NEIGHBOR8_SOUTH_WEST);
            }
        }
        if (x != 0u) {
            expected4[3] = (uint32_t)(base - 1u);
            mask4 = (uint8_t)(mask4 | GRIDELIS_GRID_NEIGHBOR_WEST);
            expected8[6] = (uint32_t)(base - 1u);
            mask8 = (uint8_t)(mask8 | GRIDELIS_GRID_NEIGHBOR8_WEST);
        }

        CHECK(gridelis_grid_neighbor4_u32(w, h, x, y, &actual4));
        CHECK(actual4.valid_mask == mask4);
        for (size_t j = 0u; j < 4u; ++j) CHECK(actual4.index[j] == expected4[j]);
        CHECK(gridelis_grid_neighbor8_u32(w, h, x, y, &actual8));
        CHECK(actual8.valid_mask == mask8);
        for (size_t j = 0u; j < 8u; ++j) CHECK(actual8.index[j] == expected8[j]);
    }

    for (i = 0u; i < 100000u; ++i) {
        int32_t x = (int32_t)(next_u32(&seed) % 60001u) - 30000;
        int32_t y = (int32_t)(next_u32(&seed) % 60001u) - 30000;
        uint32_t index = 0u;
        int32_t ox = 123, oy = 456;
        CHECK(gridelis_grid_spiral_index_u32(x, y, &index));
        CHECK(gridelis_grid_spiral_coords_i32(index, &ox, &oy));
        CHECK(ox == x && oy == y);
        {
            uint32_t hindex = next_u32(&seed);
            uint32_t hx = 0u, hy = 0u, roundtrip = 0u;
            CHECK(gridelis_hilbert2_coords_u32(hindex, &hx, &hy));
            CHECK(gridelis_hilbert2_index_u32(hx, hy, &roundtrip));
            CHECK(roundtrip == hindex);
        }
    }
    {
        int32_t x = 11, y = 12;
        uint32_t index = 0u;
        CHECK(gridelis_grid_spiral_coords_i32(UINT32_MAX, &x, &y));
        CHECK(gridelis_grid_spiral_index_u32(x, y, &index));
        CHECK(index == UINT32_MAX);
        x = 11;
        CHECK(!gridelis_grid_spiral_coords_i32(0u, &x, &x));
        CHECK(x == 11);
    }

    for (i = 0u; i < 100000u; ++i) {
        int32_t total = (int32_t)(next_u32(&seed) & UINT32_C(0x7fffffff));
        int32_t count = (int32_t)(next_u32(&seed) % 100000u + 1u);
        int32_t index = (int32_t)(next_u32(&seed) % (uint32_t)count);
        int32_t start = -1, length = -1;
        int64_t first = (int64_t)index * total / count;
        int64_t last = ((int64_t)index + 1) * total / count;
        CHECK(gridelis_layout_grid_span_i32(total, count, index, &start, &length));
        CHECK(start == first && length == last - first);
    }
    {
        gridelis_layout_cell_i32_t c = { 1, 2, 3, 4 };
        uint32_t col, row;
        CHECK(gridelis_layout_grid_cell_i32(-10, 5, 101, 77, 7, 5, 3, 2, &c));
        CHECK(c.x == -10 + (int64_t)3 * 101 / 7);
        CHECK(c.y == 5 + (int64_t)2 * 77 / 5);
        CHECK(c.width == ((int64_t)4 * 101 / 7 - (int64_t)3 * 101 / 7));
        CHECK(c.height == ((int64_t)3 * 77 / 5 - (int64_t)2 * 77 / 5));
        CHECK(!gridelis_layout_grid_cell_i32(INT32_MAX, 0, 1, 1, 1, 1, 0, 0, &c));
        CHECK(c.x == -10 + (int64_t)3 * 101 / 7);
        col = 7u; row = 5u;
        CHECK(col == 7u && row == 5u);
    }

    return 0;
}
