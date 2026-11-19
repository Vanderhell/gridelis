# rm_hilbert2_coords_u32 ? ESP32-S3

## Device and build

- ESP32-S3 Dongle v0.2 at 240 MHz, COM36; Arduino ESP32 core 3.3.10.
- Sketch: 310,608 bytes flash (23% of 1,310,720); globals 22,184 bytes (6% of 327,680). Upload and flash verification passed.

## Function and embedded category

Decodes any 32-bit ordinal from a fixed 65,536 ? 65,536 Hilbert curve to `(x,y)`. Category: inverse spatial-key mapping for tiled rasters, sensor grids, and spatially ordered storage. Stateless and table-free with 16 iterations; output pointers must be non-null and distinct.

## Device evidence

- 1,200,007 checks passed: all first 100,000 ordinals round-tripped through the #515 encoder and checked Manhattan-adjacent; orientation points, `UINT32_MAX`, null/alias failure; 100,000 seeded full-width ordinals; and one million additional full-width decodes.
- Independent Python d?xy and separately implemented xy?d recurrences agreed on 1,024 streamed random ordinals and coordinates from the device.
- Five runs of 100,000 calls at 240 MHz averaged 301.44 cycles/call. The equivalent row-major inverse (`x=index&65535`, `y=index>>16`) averaged 38.19 cycles/call, about 7.89? faster.
- Three pytest tests and strict GCC C11 production-style regression passed. Sanitizers not run on this device build.

## Use and limitations

Useful for random access into storage already ordered by this exact Hilbert curve when measured locality gains justify the decode cost. For row-major arrays, use the cheaper bit/division mapping; for a lower-cost spatial key, Morton decode is an alternative. Fixed square and curve orientation are API constraints; the MCU timing confirms this is unsuitable for a tight per-sample path absent a demonstrated locality benefit.

## Result

The ESP32-S3 outputs matched both Python Hilbert recurrences. Prefix adjacency, inverse round trips, boundaries and million-call stability passed. The 7.89? row-major cost and narrow locality use support **SPECIALIZED**; retained as an isolated experiment, not integrated into public API.
