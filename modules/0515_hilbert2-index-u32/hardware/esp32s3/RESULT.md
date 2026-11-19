# rm_hilbert2_index_u32 ? ESP32-S3

## Device and build

- ESP32-S3 Dongle v0.2 at 240 MHz, COM36; Arduino ESP32 core 3.3.10.
- Sketch: 310,644 bytes flash (23% of 1,310,720); globals 22,184 bytes (6% of 327,680). Upload and flash verification passed.

## Function and embedded category

Maps `(x,y)` in a fixed 65,536 ? 65,536 square to a 32-bit discrete Hilbert curve ordinal. Category: spatial ordering for raster tiles, sensor maps, and storage traversal when locality patterns are valuable. Stateless and table-free; exactly 16 curve rotations per call.

## Device evidence

- 1,165,546 checks passed: exhaustive 256?256 sub-square (65,536 points), the first four orientation points, maximum/boundary points, invalid coordinates/null output, 100,000 seeded full-domain points, and one million further points.
- Independent Python d?xy Hilbert recurrence mapped all 1,024 streamed `(x,y,index)` rows back to the exact original coordinate.
- Five runs of 100,000 calls at 240 MHz averaged 396.85 cycles/call for Hilbert indexing and 58.29 cycles/call for row-major (`y*65536+x`), about 6.81? slower. This measures indexing cost only; it does not establish application-level locality gains.
- Three pytest tests and strict GCC C11 production-style test passed. Sanitizers not run on device.

## Use and limits

Use only when downstream traversal/storage has a measured benefit from Hilbert spatial ordering. It is much slower than row-major on this MCU and does not directly serve as the ordinary row-major array address. The fixed square, 16-bit axes, and one orientation are part of the API. Morton order is cheaper and simpler where Hilbert-specific locality is unnecessary.

## Result

Physical device matched the independent inverse oracle; reduced exhaustive, boundary and million-call tests passed. The cost measurement supports retaining this as a niche locality option, not a general indexing primitive. **SPECIALIZED**, isolated experiment (not integrated into the public API).
