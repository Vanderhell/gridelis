# rm_grid_wrap_coords_i32 ? ESP32-S3

## Device and build

- ESP32-S3 Dongle v0.2 at 240 MHz, COM36; Arduino ESP32 core 3.3.10.
- Sketch: 311,148 bytes flash (23% of 1,310,720), 22,184 bytes globals (6% of 327,680); upload and flash verification passed.

## Function and category

Maps arbitrary signed `int32_t` x/y into nonempty `uint32_t` width/height using Euclidean modulo, yielding coordinates in `[0,width)` and `[0,height)`. Category: toroidal grids, periodic sensor maps and framebuffer wrap. It safely handles `INT32_MIN`, supports extents through `UINT32_MAX`, preserves outputs for zero extents and invalid pointers, and uses no allocation or state.

## Device evidence

- 5,460,325 checks passed: exhaustive x/y in `[-64,64]` for every width/height pair 1..16 (4,260,096 cases); 225 combinations of signed endpoints and extents from 1 to `UINT32_MAX`; four invalid zero-dimension/pointer cases; 200,000 seeded full-width random points; plus one million further random points.
- Independent Python `%` Euclidean semantics matched 1,024 streamed full-width input/output rows from the physical board.
- Five runs of 100,000 calls at 240 MHz: checked implementation 172.65 cycles/call; independent int64 remainder normalization 329.15 cycles/call. Variable `%` remains target/compiler-dependent. Power-of-two extents may be faster with a carefully defined mask path.
- Three pytest tests passed. Strict GCC C11 test passed with conversion/sign warnings as errors. Sanitizers not run on this board build.

## Use and limits

Useful when an embedded toroidal grid accepts arbitrary signed jumps and extents are not necessarily powers of two, especially when Euclidean behavior for negative coordinates and wide extents needs one checked contract. For bounded nonperiodic grids, reject or clamp instead. For power-of-two extents with a proven input representation, a local mask may be cheaper; for already valid one-step ring progression, use a round-robin helper. The call performs variable modulo and must be costed on the target.

## Result

Boundary, exhaustive small-domain, random, million-call and independent Python differential checks passed on ESP32-S3. The operation has useful exact full-width semantics but is topology-specific and has variable modulo cost. **SPECIALIZED**, kept isolated (not integrated into public API).
