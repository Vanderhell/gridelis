# ESP32-S3 device result: rm_grid_neighbor8_u32

## Disposition and purpose

`ACCEPTED`, integrated in production. Returns valid non-wrapping eight-connected neighbors in N, NE, E, SE, S, SW, W, NW order, with a bitmask and `UINT32_MAX` sentinels. Category: embedded occupancy grids, pathfinding, tile maps and cellular simulations needing diagonal adjacency.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10; standalone sketch compiles production source/header.
- esptool verified image; 311,496 bytes flash and 22,184 bytes global/static data. No heap or candidate state.

## Device tests

PASS: `RMDEVICE|PASS|checks=578788|exhaustive_dims=32|random=300000|reciprocal=50000|replay=30000x2`.

An independent coordinate-offset oracle checked every cell for dimension pairs 1..32 (278,784 cases), exact 2^32-cell capacity and thin/wide grids, invalid capacity/coordinates and unchanged output, plus 300,000 seeded full-width valid/invalid combinations. Fifty thousand cases verified every returned neighbor has the matching reciprocal opposite direction. Thirty thousand seeded query results replayed identically twice. All eight mask bits, direction ordering, non-wrapping edges and absent-index sentinels were compared.

## Runtime and embedded fit

Varied dimensions and cells averaged 337.31 cycles/query (1.41 us) at 240 MHz. Firmware used 311,496 bytes flash and 22,184 bytes global/static data. Work is constant and independent of grid dimensions.

Useful for diagonal as well as orthogonal grid movement. Use the 4-neighbor API when diagonal moves would change connectivity semantics. The function checks mathematical grid capacity, not allocated buffer size; the caller owns storage and should bound grid dimensions for application memory and timing budgets.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud.
