# ESP32-S3 validation: `rm_grid_spiral_index_u32`

## Result and category

PASS on the RoundMath ESP32-S3 dongle v0.2 at 240 MHz, COM36 (USB-Serial/JTAG). Category: grid ordering / expanding square spiral. The stateless function assigns an exact ordinal to signed coordinates and rejects ordinals that do not fit uint32.

```text
RMDEVICE|DONE|checks=133299|reduced_exhaustive=16641|unique_indices=16641|explicit=17|invalid=4|random_fullrange=100000|oracle_rows=1024
```

## Coverage

- All 16,641 coordinates in `[-64,64]^2`, with a bitset proving all generated indices are distinct.
- 17 explicit cases for the origin, initial spiral turns, radius-32768 ring start and outer boundary, `INT32_MIN`/`INT32_MAX`, and unrepresentable regions.
- Four failures: null output and three unrepresentable signed-coordinate pairs; output sentinels remain unchanged.
- 100,000 deterministic full-int32 pairs checked against the spiral ring formula and output-preservation behavior.
- 1,024 streamed pairs, including full-range edges and random coordinates, checked by Python arbitrary-precision arithmetic.
- Candidate pytest suite: 3 passed. Candidate is specialized and isolated; production regression does not apply.

## Runtime and footprint

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. esptool verified upload. Firmware used 311,648 bytes flash and 24,272 bytes global/static RAM, including a 2,081-byte uniqueness bitset.

Five 100,000-call runs over coordinates in `[-32768,32768]` averaged 140.33 cycles/call (0.585 us at 240 MHz) through the API and 135.54 cycles/call (0.565 us) for the direct expression, a 1.04x ratio. Both loops use identical input generation and checksum work.

## Reproduction

Build and upload with the FQBN above, then run:

```powershell
python research/batch_0001_1000/0509_rm_grid_spiral_index_u32/embedded/esp32s3/verify_device.py
```

The verifier computes exact ring ordinals using unbounded Python integers and checks all 1,024 streamed records. Seed: `0x5091CAFE`.
