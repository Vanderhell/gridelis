# ESP32-S3 device validation — rm_layout_grid_span_i32

Board: ESP32-S3 v0.2, 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated C implementation was compiled and uploaded. Arduino reported 278,579 bytes of program storage and 21,436 bytes of global/static RAM. A binary serial harness measures `ESP.getCycleCount()` around the function call and verifies both output values or preserved sentinels on failure.

## Differential test

Three seeded runs were compared with the independent Python arbitrary-precision integer oracle (`floor(index*total/count)` and the next boundary). Each run covers all 8,840 valid partitions for totals 0..64 and counts 1..16, directed invalid/max-int32/null/aliased-output cases, and 25,000 seeded full-width tuples. Randomized output modes include null and aliased output pointers; these must fail transactionally.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3653c0de | 33,852 | 0 | 231.06 | 4,940 |
| 0x3653c0df | 33,852 | 0 | 218.56 | 4,602 |
| 0x3653c0e0 | 33,852 | 0 | 173.96 | 5,156 |
| Total | 101,556 | 0 | — | 5,156 |

Mean latency was 0.725–0.963 microseconds at 240 MHz. The observed maximum is not a WCET guarantee; asynchronous interrupts can produce outliers. All checked valid outputs and invalid-output sentinels matched exactly.

## Embedded use

Suitable for a display/LED matrix row or column span, or a DMA stripe, where callers need only one deterministic slice of an evenly divided extent. It is specialized: `rm_layout_grid_cell_i32` can provide both axes and absolute position when the complete cell is needed. No heap, table, or persistent state is used; two integer divisions dominate the operation. For a one-off fixed geometry, direct local arithmetic or precomputed spans can reduce cost.
