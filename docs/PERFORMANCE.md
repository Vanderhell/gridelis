# Gridelis Performance and Memory

## Current revision

- Per-API cycle counts (minimum/median/maximum): **NOT MEASURED**.
- Isolated library flash contribution: **NOT MEASURED**.
- Isolated static RAM contribution: **NOT MEASURED**.
- Stack consumption: **NOT MEASURED**.
- Current ESP32-S3 API-level validation: **HW NOT VERIFIED**.

## Historical project-level evidence

A project validation record dated 2026-11-19 reports the marker `GRIDELIS_ALL12_PASS`, a complete test firmware image of 324,784 bytes, and toolchain-reported static RAM of 22,184 bytes for the `WHOLE_SKETCH` scope. These totals include firmware, harness, and runtime; they are not library-only measurements and do not constitute current per-API validation.

No per-operation timing or memory guarantee is claimed.
