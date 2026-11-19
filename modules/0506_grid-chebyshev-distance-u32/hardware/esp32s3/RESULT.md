# ESP32-S3 device result: rm_grid_chebyshev_distance_u32

## Disposition and purpose

`ACCEPTED`, integrated in production. Computes the Chebyshev/L-infinity grid distance `max(|ax-bx|,|ay-by|)` for full uint32 coordinates. Category: minimum move count on an unobstructed 8-connected grid when diagonal steps cost one.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10; standalone sketch compiles production source/header.
- esptool verified image; 310,424 bytes flash and 22,184 bytes global/static data. No candidate state or allocation.

## Device tests

PASS: `RMDEVICE|PASS|checks=565540|exhaustive_points=16x16|random=500000|properties=50000|replay=50000x2`.

An independent int64 coordinate-difference oracle checked all 65,536 ordered pairs on a 16x16 grid, full-width endpoint arrangements, and 500,000 seeded uint32 quadruples. Another 50,000 triples checked symmetry, zero self-distance, triangle inequality, and `Chebyshev <= Manhattan <= 2*Chebyshev`; 50,000 seeded pairs replayed identically twice.

## Runtime and embedded fit

Varied full-width calls averaged 114.57 cycles (0.477 us) at 240 MHz. Firmware used 310,424 bytes flash and 22,184 bytes global/static data. This is a constant-time two-axis metric with no arithmetic accumulation.

Useful for unobstructed 8-way grid movement when diagonal and orthogonal moves have equal cost. It is not Euclidean distance and does not account for obstacles; Manhattan distance is the right metric for 4-way movement. Coordinates are treated numerically without validating membership in a particular grid.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud.
