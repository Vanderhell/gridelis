# ESP32-S3 device result: rm_octree_path_decode_u32

## Disposition and purpose

`SPECIALIZED`; isolated from the public API. Category: decoding compact bounded-depth 3D octree keys to leaf coordinates. It consumes three-bit octants in root-to-leaf order; caller stores depth separately.

## Device and build

ESP32-S3 dongle v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 compiled the isolated implementation; esptool verified firmware. Image: 310,604 bytes flash and 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|DONE|checks=137455|exhaustive_paths=37449|random=100000|oracle_vectors=3000`.

The board exhaustively checked all 37,449 paths at depths 0..5 and tested depth zero, maximum 30-bit path at depth 10, stray high bits, depth 11, null pointers, aliased outputs, and preservation of all output sentinels on failure. It also checked 100,000 seeded valid paths across depths 0..10. Host independently decoded each board-emitted path by extracting octant triples; all received rows matched x/y/z.

## Runtime and embedded fit

Depth-10 varied paths averaged 272.38 cycles/call (1.135 us) over five 100,000-call runs; range 272.37–272.40 cycles. Runtime is bounded to ten iterations. No allocation or hidden state. Firmware used 310,604 bytes flash and 22,184 bytes global/static.

Useful for recovering voxel coordinates from compact octree path keys. Not useful when depth exceeds ten, coordinates already exist, or a fixed 10-bit-per-axis Morton code is the intended order. Explicit depth and root-to-leaf octant ordering are required parts of this specialized representation.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; compare `OD|` rows with the arbitrary-precision decoder in `oracle/models.py`.
