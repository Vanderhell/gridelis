# ESP32-S3 device result: rm_grid_coords_2d_u32

## Disposition and purpose

`ACCEPTED`, integrated in production. Decodes a checked linear row-major index into `(x,y)` coordinates for a rectangular uint32 grid. Category: inverse indexing for raster/image buffers, occupancy grids, tile maps, and row-major sensor arrays.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10; standalone sketch compiles production source/header.
- esptool verified image; flash 310,776 bytes and globals/statics 22,184 bytes. Candidate is stateless and allocation-free.

## Device tests

PASS: `RMDEVICE|PASS|checks=578792|exhaustive_dims=32|random=300000|roundtrip=50000|replay=50000x2`.

The independent uint64 reference checks nonzero dimensions, capacity at most 2^32 cells, index bounds, then computes `x=index%width`, `y=index/width`. The suite exhausted every cell for dimension pairs 1..32 (278,784 cases), included exact-capacity decoding of `UINT32_MAX`, rectangular extremes, oversized grids, invalid indices and atomic null/alias behavior, and compared 300,000 seeded full-width valid/invalid inputs. Fifty thousand decoded coordinates round-tripped through `y*width+x`; another 50,000 seeded valid decodes replayed identically twice.

## Runtime and embedded fit

Varied dimension/index cases averaged 261.56 cycles/call (1.09 us) at 240 MHz. Firmware used 310,776 bytes flash and 22,184 bytes global/static data. The decoder has constant bounded work and no state.

Useful for walking row-major buffers when starting from a linear cell index. It validates arithmetic capacity and index range but cannot confirm the caller's actual allocation length. Use a coordinate-aware API or caller-side bounds where that information matters; for fixed tiny arrays, a local division/modulo may suffice.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud.
