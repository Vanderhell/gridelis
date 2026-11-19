# ESP32-S3 device result: rm_grid_manhattan_distance_u32

## Disposition and purpose

`ACCEPTED`, integrated in production. Returns exact Manhattan/taxicab distance `|ax-bx|+|ay-by|` across the full uint32 coordinate domain. Category: grid path costs, motion planning lower bounds, occupancy maps and taxicab sensor/position geometry.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10; standalone sketch compiles production source/header.
- esptool verified image; 310,528 bytes flash and 22,184 bytes global/static data. Candidate has no state or allocation.

## Device tests

PASS: `RMDEVICE|PASS|checks=565540|exhaustive_points=16x16|random=500000|properties=50000|replay=50000x2`.

The independent oracle widens each coordinate to int64 before subtracting and summing magnitudes into uint64. Tests compared every ordered pair of points on a 16x16 grid (65,536 cases), all full-range extreme arrangements including the exact 8,589,934,590 maximum, and 500,000 seeded uint32 quadruples. Another 50,000 triples checked symmetry, zero self-distance and triangle inequality; 50,000 seeded pairs replayed identically twice.

## Runtime and embedded fit

Full-width varied coordinate pairs averaged 141.69 cycles/call (0.590 us) at 240 MHz. Firmware used 310,528 bytes flash and 22,184 bytes global/static data. The implementation has constant bounded arithmetic and returns uint64 because the maximum distance needs 33 bits.

Useful for taxicab grid movement and pathfinding when diagonal moves are excluded. Not a Euclidean distance and does not consider obstacles or grid bounds. For coordinates known to share narrow limits, a smaller local type may be enough; for Euclidean geometry, use a different metric contract.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud.
