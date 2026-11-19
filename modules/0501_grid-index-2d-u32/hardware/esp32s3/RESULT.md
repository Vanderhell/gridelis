# ESP32-S3 device result: rm_grid_index_2d_u32

## Disposition and purpose

`ACCEPTED`, integrated in production. Converts a bounded `(x,y)` coordinate into a checked row-major index for a rectangular uint32 grid. Category: embedded raster/image buffers, occupancy grids, tile maps, lookup tables and row-major sensor arrays.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10; standalone sketch compiles production source/header.
- esptool verified image; 310,696 bytes flash and 22,184 bytes globals/statics. Candidate is stateless and allocation-free.

## Device tests

PASS: `RMDEVICE|PASS|checks=578793|exhaustive_dims=32|random=300000|roundtrip=50000|replay=50000x2`.

The independent uint64 oracle checks nonzero dimensions, coordinate bounds, total capacity `width*height <= 2^32`, and computes `y*width+x`. Coverage includes every cell for all widths/heights 1..32 (278,784 checks), exact 2^32-cell capacity and `UINT32_MAX` index, over-capacity and coordinate boundaries, and 300,000 seeded random combinations spanning valid and invalid inputs. Fifty thousand cells passed index-to-coordinate round trips and 50,000 seeded valid cases replayed identically twice. Invalid calls preserved the output.

## Runtime and embedded fit

Varied dimensions/coordinates averaged 213.25 cycles/call (0.889 us) at 240 MHz. Firmware used 310,696 bytes flash and 22,184 bytes global/static data. The operation has constant bounded work and no candidate state.

Useful whenever firmware flattens a 2D grid into a row-major buffer and needs checked arithmetic over the full uint32 range. It does not check the actual allocation size; the caller must ensure the buffer has at least `width*height` cells. For known tiny dimensions a local expression may be smaller, but it loses overflow and range checks unless carefully reproduced.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud.
