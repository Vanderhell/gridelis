# Performance and memory

## Current revision

- Per-API execution cycles: **NOT MEASURED**.
- Isolated library flash contribution: **NOT MEASURED**.
- Isolated static RAM: **NOT MEASURED**.
- Stack usage: **NOT MEASURED**.
- Current ESP32-S3 API validation: **HW NOT VERIFIED**.

## Historical board evidence

A project-level validation record from 2026-11-19 reports `GRIDELIS_ALL12_PASS`, whole-sketch program storage of 324,784 bytes, and 22,184 bytes of static RAM at the toolchain level. These measurements include the firmware, harness, and runtime; they are not isolated library footprint or per-function performance. The historical marker does not establish that every current public API was exercised.

No cycles, worst-case timing, stack bounds, or footprint guarantees are claimed.
