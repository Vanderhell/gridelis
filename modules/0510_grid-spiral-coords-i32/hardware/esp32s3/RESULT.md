# ESP32-S3 validation: `rm_grid_spiral_coords_i32`

## Result and category

PASS on the RoundMath ESP32-S3 dongle v0.2 at 240 MHz, COM36 (USB-Serial/JTAG). Category: grid ordering / square-spiral ordinal decoder. Every uint32 ordinal maps to one signed coordinate pair using bounded binary search over ring start values.

```text
RMDEVICE|DONE|checks=329389|reduced_exhaustive=65536|unique_coordinates=65536|ring_boundaries=32768|invalid=3|random_fullrange=100000|oracle_rows=1024
```

## Coverage

- Ordinals 0..65,535 compared with a separately written linear ring search; all 65,536 output coordinates were unique.
- Ring start/end boundaries checked through every radius 1..32,768.
- 100,000 deterministic full-range ordinals decoded and re-encoded through #509 to confirm exact inverse behavior.
- Three invalid cases: null x pointer, null y pointer and aliased outputs; outputs remain unchanged.
- 1,024 full-range ordinal results matched Python's independent integer-square-root and perimeter-offset oracle.
- Candidate pytest suite: 3 passed. Candidate is specialized and isolated; no production regression applies.

## Runtime and footprint

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. esptool verified upload. Firmware used 311,672 bytes flash and 34,544 bytes global/static RAM, including the 8,257-byte uniqueness bitset and 4,096-byte benchmark vector array.

Across three runs of 1,024 calls, binary search averaged 472.16 cycles/call (1.97 us at 240 MHz). Linear ring search on the same random indices averaged 444,555.15 cycles/call (1.85 ms), about 942x slower. Both loops include a checksum of decoded coordinates.

## Reproduction

Build and upload with the FQBN above, then run:

```powershell
python research/batch_0001_1000/0510_rm_grid_spiral_coords_i32/embedded/esp32s3/verify_device.py
```

The verifier checks 1,024 streamed uint32 ordinals against Python integer square root and exact side decoding. Seed: `0x5101CAFE`.
