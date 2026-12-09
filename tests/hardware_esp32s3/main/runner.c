#ifdef HW_PROFILE_MODE
void hw_trace_dump(void);
#endif
#include <stdio.h>
#include <stddef.h>
typedef int (*hw_test_fn)(void);
typedef struct { const char *name; hw_test_fn run; } hw_test_case;
int hw_test_0(void);
static int invoke_0(void) { return hw_test_0(); }
int hw_test_1(void);
static int invoke_1(void) { return hw_test_1(); }
int hw_test_2(void);
static int invoke_2(void) { return hw_test_2(); }
int hw_test_3(void);
static int invoke_3(void) { return hw_test_3(); }
int hw_test_4(void);
static int invoke_4(void) { return hw_test_4(); }
int hw_test_5(void);
static int invoke_5(void) { return hw_test_5(); }
int hw_test_6(void);
static int invoke_6(void) { return hw_test_6(); }
int hw_test_7(void);
static int invoke_7(void) { return hw_test_7(); }
int hw_test_8(void);
static int invoke_8(void) { return hw_test_8(); }
int hw_test_9(void);
static int invoke_9(void) { return hw_test_9(); }
int hw_test_10(void);
static int invoke_10(void) { return hw_test_10(); }
int hw_test_11(void);
static int invoke_11(void) { return hw_test_11(); }
int hw_test_12(void);
static int invoke_12(void) { return hw_test_12(); }
static const hw_test_case tests[] = {
  { "missing_api_coverage", invoke_0 },
  { "test_grid_neighbor4_u32_test", invoke_1 },
  { "test_grid_neighbor8_u32_test", invoke_2 },
  { "test_grid_octile_distance_q_test_octile", invoke_3 },
  { "test_grid_spiral_index_u32_test_spiral", invoke_4 },
  { "test_grid_wrap_coords_i32_test_wrap", invoke_5 },
  { "test_hilbert2_index_u32_test_hilbert", invoke_6 },
  { "test_octree_path_decode_u32_test_octree_path_decode", invoke_7 },
  { "test_octree_path_encode_u32_test_octree_path_encode", invoke_8 },
  { "test_quadtree_path_decode_u32_test_quadtree_path_decode", invoke_9 },
  { "test_quadtree_path_encode_u32_test_quadtree_path_encode", invoke_10 },
  { "test_snap_to_grid_i32_test_basic", invoke_11 },
  { "test_tile_neighbor6_3d_u32_test_tile_neighbor6_3d_u32", invoke_12 },
};
void app_main(void) {
  unsigned passed=0u;
  const unsigned total=(unsigned)(sizeof(tests)/sizeof(tests[0]));
  printf("HW_RUNNING|total=%u\n",total);
  for (unsigned i=0u; i<total; ++i) {
    const int rc=tests[i].run();
    if (rc==0) { ++passed; printf("HW_TEST_PASS|index=%u|test=%s\n",i+1u,tests[i].name); }
    else printf("HW_FAIL|index=%u|test=%s|rc=%d\n",i+1u,tests[i].name,rc);
  }
  if (passed==total) printf("GRIDELIS_HW_ALL_PASS|passed=%u/%u|first_failed=0\n",passed,total);
  else printf("_HW_FAIL|passed=%u/%u\n",passed,total);
#ifdef HW_PROFILE_MODE
  hw_trace_dump();
#endif
}
