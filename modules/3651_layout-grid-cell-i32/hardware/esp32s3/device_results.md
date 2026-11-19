# ESP32-S3 device validation — rm_layout_grid_cell_i32

Board: ESP32-S3 v0.2, 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated C implementation was compiled and uploaded to the board. Arduino reported 278,859 bytes of program storage and 21,436 bytes of global/static RAM. The sketch includes the candidate implementation and a binary serial harness; its output contains the Boolean result, four output fields, and cycle count.

## Differential test

Three deterministic runs were checked against a Python arbitrary-precision integer oracle implementing the floor-boundary definition independently. Each run contained 374,544 small-grid exhaustive tuples (width and height 0..16, columns and rows 1..8, every valid cell), ten directed invalid/extreme cases, and 25,000 seeded full-int32 tuples. Invalid cases also checked that failure preserved the output sentinel.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3651c0de | 399,554 | 0 | 587.60 | 5,099 |
| 0x3651c0df | 399,554 | 0 | 540.61 | 5,113 |
| 0x3651c0e0 | 399,554 | 0 | 592.82 | 5,099 |
| Total | 1,198,662 | 0 | — | 5,113 |

At 240 MHz the mean results correspond to 2.253–2.470 microseconds per call. The maximum is an observed test maximum, not a WCET guarantee; interrupts and serial harness activity may affect outliers. The repeated exhaustive portion plus randomized full-width inputs found no oracle mismatch.

## Embedded use

This offers deterministic partitioning for display tiles, dashboards, and pixel grids where every pixel must belong to exactly one cell, including uneven dimensions. It is a specialized UI geometry helper; callers with logical grid coordinates alone should use existing grid indexing/coordinate operations. It uses no heap or persistent state. The per-call integer divisions are the main cost; for fixed dimensions, precomputed boundaries or direct application-specific arithmetic can be cheaper.
