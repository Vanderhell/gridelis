# ESP32-S3 validation: `rm_grid_octile_distance_q`

## Result and category

PASS on the RoundMath ESP32-S3 dongle v0.2 at 240 MHz, COM36 (USB-Serial/JTAG). Category: grid pathfinding / integer-only octile metric. It returns nearest-even Q16.16 for `major + minor * round((sqrt(2)-1)*2^32)/2^32`.

```text
RMDEVICE|DONE|checks=365572|reduced_exhaustive=65536|extremes=36|random_fullrange=100000|properties=200000|oracle_rows=1024
```

## Coverage

- Exhaustive 16x16 grid endpoint pairs: all 65,536 coordinate tuples with coordinates 0..15.
- 36 additional selected boundary combinations, including zero, `UINT32_MAX`, and mixed endpoint values.
- 100,000 deterministic full-width random tuples checked against a separately written uint64 Q16.16 reference; symmetry and zero-to-self properties add 200,000 checks.
- 1,024 streamed full-range records compared to Python exact integer multiplication, quotient/remainder and nearest-even rounding.
- Candidate pytest suite: 4 passed. The candidate is specialized and isolated; production API regression does not apply.

## Runtime and footprint

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. esptool verified upload. Validation firmware used 311,152 bytes flash and 22,184 bytes global/static RAM.

Five runs of 100,000 calls averaged 159.81 cycles/call (0.666 us at 240 MHz) for the API and 154.77 cycles/call (0.645 us) for an equivalent direct expression, a 1.03x ratio. Both loops use identical full-width inputs and checksum work.

The coefficient and output rounding give a total error below 0.048 coordinate units over the full uint32 domain. No float or lookup table is used.

## Reproduction

Build and upload with the FQBN above, then run:

```powershell
python research/batch_0001_1000/0507_rm_grid_octile_distance_q/embedded/esp32s3/verify_device.py
```

The verifier checks all 1,024 transmitted full-range tuples against the exact integer oracle. Seed: `0x5071CAFE`.
