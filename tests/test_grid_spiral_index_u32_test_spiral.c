#ifdef NDEBUG
#undef NDEBUG
#endif
#include <gridelis/curves/spiral_index_u32.h>

#include <assert.h>
#include <limits.h>
#include <stdint.h>

int main(void)
{
    uint32_t index = UINT32_C(99);
    uint32_t radius;
    assert(gridelis_grid_spiral_index_u32(0, 0, &index) && index == 0u);
    assert(gridelis_grid_spiral_index_u32(1, 0, &index) && index == 1u);
    assert(gridelis_grid_spiral_index_u32(1, 1, &index) && index == 2u);
    assert(gridelis_grid_spiral_index_u32(0, 1, &index) && index == 3u);
    assert(gridelis_grid_spiral_index_u32(-1, 1, &index) && index == 4u);
    assert(gridelis_grid_spiral_index_u32(-1, 0, &index) && index == 5u);
    assert(gridelis_grid_spiral_index_u32(-1, -1, &index) && index == 6u);
    assert(gridelis_grid_spiral_index_u32(0, -1, &index) && index == 7u);
    assert(gridelis_grid_spiral_index_u32(1, -1, &index) && index == 8u);

    for (radius = 1u; radius <= 512u; ++radius) {
        int32_t r = (int32_t)radius;
        int32_t v;
        uint32_t expected = (UINT32_C(2) * radius - 1u) *
                            (UINT32_C(2) * radius - 1u);
        for (v = -r + 1; v <= r; ++v) {
            assert(gridelis_grid_spiral_index_u32(r, v, &index));
            assert(index == expected++);
        }
        for (v = r - 1; v >= -r; --v) {
            assert(gridelis_grid_spiral_index_u32(v, r, &index));
            assert(index == expected++);
        }
        for (v = r - 1; v >= -r; --v) {
            assert(gridelis_grid_spiral_index_u32(-r, v, &index));
            assert(index == expected++);
        }
        for (v = -r + 1; v <= r; ++v) {
            assert(gridelis_grid_spiral_index_u32(v, -r, &index));
            assert(index == expected++);
        }
        assert(expected == (UINT32_C(2) * radius + 1u) *
                           (UINT32_C(2) * radius + 1u));
    }

    index = UINT32_C(1234);
    assert(!gridelis_grid_spiral_index_u32(INT32_MIN, 0, &index));
    assert(index == UINT32_C(1234));
    assert(!gridelis_grid_spiral_index_u32(0, 32769, &index));
    assert(index == UINT32_C(1234));
    assert(gridelis_grid_spiral_index_u32(32768, -32767, &index));
    assert(index == UINT32_C(4294836225));
    assert(gridelis_grid_spiral_index_u32(32768, 32768, &index));
    assert(index == UINT32_C(4294901760));
    assert(gridelis_grid_spiral_index_u32(-32767, 32768, &index));
    assert(index == UINT32_MAX);
    assert(!gridelis_grid_spiral_index_u32(-32768, 32768, &index));
    assert(index == UINT32_MAX);
    assert(!gridelis_grid_spiral_index_u32(0, 0, 0));
    return 0;
}
