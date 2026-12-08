# Performance and memory

## ESP32-S3 validation firmware

The validation firmware was built with ESP-IDF v5.5.1, Xtensa GCC 14.2.0, `-O3`, for an ESP32-S3 revision v0.2 at 240 MHz. The complete app image was 208,048 bytes (0x32cb0), including ESP-IDF runtime, test harness and linked Gridelis code. This is not an isolated library flash measurement.

Per-API cycle counts, isolated library flash contribution, static RAM contribution and measured stack high-water usage were not collected. The test runner was configured with a 16,384-byte main task stack and completed without a stack overflow; this allocation is not a measured stack-usage bound.
