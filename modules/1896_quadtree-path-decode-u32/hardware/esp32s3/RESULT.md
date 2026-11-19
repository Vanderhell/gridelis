# ESP32-S3 device result: rm_quadtree_path_decode_u32

## Disposition and purpose

`SPECIALIZED`; isolated from the public API. Category: decode compact depth-bounded 2D quadtree keys into leaf coordinates. Each 2-bit quadrant contributes one x and one y bit; caller must retain the explicit depth.

## Device and build

ESP32-S3 dongle v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 compiled the isolated C implementation; esptool verified firmware. Image: 310,468 bytes flash and 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|DONE|checks=105466|exhaustive_codes=5461|random=100000|oracle_vectors=3000`.

The device checked all 5,461 paths at depths 0..6, including depth-zero code 0, and tested maximum depth/full uint32 path, stray high bits, depth 17, null outputs, and aliased outputs with output-preservation checks. A further 100,000 seeded paths across depths 0..16 matched a separate coordinate-accumulator reference. The board emitted 3,000 path/depth/result tuples; independent host bit decoding matched every received row.

## Runtime and embedded fit

Depth-15 calls averaged 132.06 cycles (0.550 us) across five 100,000-call runs; range 131.65–132.36 cycles. Execution is bounded by depth, at most 16 iterations. No heap, tables, or hidden state. Firmware used 310,468 bytes flash and 22,184 bytes global/static data.

Useful when compact quadtree paths must be decoded at bounded depth. Not useful when depth exceeds 16, the path is already stored alongside coordinates, or a Morton encoding is the required ordering. Caller must persist depth because leading-zero quadrants are significant.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; compare `QD|` rows with the independent decoder in `oracle/models.py`.
