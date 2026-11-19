# ESP32-S3 device result: rm_tile_neighbor6_3d_u32

## Disposition and purpose

`ACCEPTED`, integrated into RoundMath. Category: checked 3D grid topology for voxel neighborhoods, cellular automata, and volumetric stencil processing. Returns six row-major face-neighbor indexes in fixed `-X,+X,-Y,+Y,-Z,+Z` order, a validity mask, and `UINT32_MAX` for missing neighbors. No wrapping occurs.

## Device and build

ESP32-S3 dongle v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 built the production C function in an isolated sketch; esptool verified the image. Firmware: 311,272 bytes flash, 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|DONE|checks=121175|exhaustive=21168|random=100000|capacity_cases=7|oracle_vectors=3000`.

The device checked all 21,168 cells across dimensions width 1..8, height 1..7, depth 1..6; 100,000 seeded valid random cells; and seven volume/capacity/invalid-coordinate cases, including exactly 2^32 cells, the last valid uint32 index, a volume above capacity, and a uint64-stressing invalid dimension triple. Output preservation on invalid calls was checked. The host independently recomputed coordinate-based indexes and masks for every board-emitted oracle row; all received rows matched. This verifies mask direction ordering and that no edge wraps into an adjacent row/plane.

## Runtime and embedded fit

Varying valid grids averaged 318.49 cycles/call (1.327 us) over five 100,000-call runs; range 318.47–318.56 cycles. Runtime includes uint64 capacity checks and fixed six-direction assignments. No allocation or hidden state. Firmware used 311,272 bytes flash and 22,184 bytes global/static data.

Useful when a shared 3D face-neighbor contract and input validation matter across callers. Not useful in a hot stencil kernel whose dimensions and coordinates are already proven; direct neighbor offsets are faster and smaller. The API does not support diagonals, wrapping, sparse volumes, or irregular strides.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; compare emitted `T6|` rows using the independent coordinate formula in `oracle/models.py`.
