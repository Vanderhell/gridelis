# ESP32-S3 device result: rm_octree_path_encode_u32

## Disposition and purpose

`SPECIALIZED`; isolated from the public API. Category: compact bounded-depth 3D spatial indexing. Encodes each level's x/y/z coordinate bits into an ordered three-bit root-to-leaf octant path. The caller must retain depth to distinguish leading-zero octants.

## Device and build

ESP32-S3 dongle v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 built the isolated implementation; esptool verified firmware. Image: 310,500 bytes flash and 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|DONE|checks=137454|exhaustive_nodes=37449|random=100000|oracle_vectors=3000`.

The board exhaustively checked all 37,449 valid nodes at depths 0..5, including the root, and checked depth-10 maximum coordinates, the 30-bit maximum path, out-of-range coordinates, depth 11, null output, and output preservation. It then checked 100,000 seeded valid coordinates across depths 0..10. Host recomputation of all received board-emitted path rows matched the documented most-significant-first octant-bit construction.

## Runtime and embedded fit

Depth-10 inputs averaged 327.65 cycles/call (1.365 us) over five 100,000-call runs; range 327.64–327.69 cycles. Work scales with depth, bounded to ten iterations. No allocation or persistent state. Firmware used 310,500 bytes flash and 22,184 bytes global/static data.

Useful for compact keys in bounded octree traversal and adaptive 3D meshes. Not useful when a low-bit-first Morton locality code is the desired representation, depth exceeds ten, or storing coordinates directly is simpler. This path's bit ordering and maximum depth are specialized contract choices.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; compare emitted `OT|` rows with the arbitrary-precision oracle in `oracle/models.py`.
