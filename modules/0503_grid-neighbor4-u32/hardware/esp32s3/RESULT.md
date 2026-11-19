# ESP32-S3 device result: rm_grid_neighbor4_u32

## Disposition and purpose

`ACCEPTED`, integrated in production. Returns valid non-wrapping north/east/south/west neighbor indices and a bitmask for a cell in a row-major rectangular grid. Category: occupancy maps, grid navigation, cellular simulation, tile maps and sensor arrays.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10; standalone sketch compiles the production source/header.
- esptool verified image; 311,380 bytes flash and 22,184 bytes global/static data. Candidate is stateless, with no heap or tables.

## Device tests

PASS: `RMDEVICE|PASS|checks=578788|exhaustive_dims=32|random=300000|reciprocal=50000|replay=30000x2`.

An independent uint64 coordinate/index oracle checked every cell for dimension pairs 1..32 (278,784 cases), exact 2^32-cell capacity, wide rectangular cases, invalid dimensions/coordinates/capacity and output preservation, and 300,000 seeded valid/invalid full-width inputs. Fifty thousand valid neighbor links were checked for reciprocal opposite-direction links. Thirty thousand seeded neighbor results replayed identically twice. Edge masks, N/E/S/W order and `UINT32_MAX` absent-index sentinels were compared exactly.

## Runtime and embedded fit

Varied dimension and cell queries averaged 238.84 cycles/call (0.995 us) at 240 MHz. Firmware used 311,380 bytes flash and 22,184 bytes global/static data. Work is constant, regardless of grid dimensions.

Useful when a constrained grid-based firmware needs all four orthogonal non-wrapping neighbors and consistent boundary masks. For diagonal movement, use the separate 8-neighbor contract; for tiny fixed grids, caller-local conditionals may be simpler. It validates representable grid capacity but not the actual backing buffer allocation.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud.
