# ESP32-S3 device result: rm_quadtree_path_encode_u32

## Disposition and purpose

`SPECIALIZED`; isolated from the public API. Category: compact hierarchical 2D spatial indexing. Encodes a depth-bounded coordinate as a root-to-leaf sequence of quadrant pairs; depth remains separately required to preserve leading-zero quadrants.

## Device and build

ESP32-S3 dongle v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 compiled the isolated C implementation; esptool verified the image. Firmware: 310,412 bytes flash and 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|DONE|checks=105466|exhaustive_nodes=5461|random=100000|oracle_vectors=3000`.

The board exhaustively checked all 5,461 valid nodes at depths 0..6, including the single depth-zero root. It checked full-depth extremes, depth 17 and out-of-range coordinate rejection, output preservation, and 100,000 seeded valid full-width-depth inputs. The board emitted 3,000 seeded path cases; host recomputation by arbitrary-precision bit interleaving matched every received row. Depth-16 `(65535,65535)` reaches `UINT32_MAX` without overflow.

## Runtime and embedded fit

Depth-10 varied coordinate inputs averaged 268.37 cycles/call (1.118 us) across five 100,000-call runs; range 268.35–268.41 cycles. Cost scales with depth, bounded to 16 iterations. Firmware used 310,412 bytes flash and 22,184 bytes global/static data.

Useful when a compact root-to-leaf quadtree key is needed for bounded spatial indexes or tile LOD. Not useful when depth exceeds 16, coordinates plus depth are simpler, or a Morton layout is already the chosen index. The encoding does not provide spatial locality semantics equivalent to all Morton conventions and does not store depth itself.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; compare emitted `QT|` rows with the arbitrary-precision encoder in `oracle/models.py`.
