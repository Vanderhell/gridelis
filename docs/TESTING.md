# Gridelis Testing

## Current local evidence

The implemented API inventory contains 20 callable functions. A direct-call scan of enabled root CTest sources finds calls to all **20/20**. The eight APIs previously lacking direct calls now have explicit cases in `tests/missing_api_coverage.c`.

That test uses a fixed xorshift seed and 100,000 checks per applicable family: Chebyshev and Manhattan distances against independent absolute-difference formulas; 2D index/coordinate inversion; spiral index/coordinate round trips; Hilbert index/coordinate round trips; and grid span partition boundaries. It also checks invalid 2D index inputs and preservation of outputs, the spiral maximum index, aliased spiral outputs, and layout cell overflow/output preservation. This is not an exhaustive proof of every contract.

Current local validation on MSVC 19.42.34444.0, Windows x64, strict warnings:

- Debug: **25/25 CTest entries PASS**.
- Release: **25/25 CTest entries PASS**; checks in the new test use explicit `CHECK`, not `assert`.
- Installed CMake package consumer: **PASS**, using `find_package(Gridelis CONFIG REQUIRED)` and `Gridelis::Gridelis`.
- GCC/Clang and sanitizers on the post-change source: **NOT RUN** in this local validation pass.
- GitHub Actions run [45691185049](https://github.com/Vanderhell/gridelis/actions/runs/45691185049) on `15be22639f85d51e1d89b52db07bc5a7c0ab8004`: **BLOCKED BEFORE JOB START**. GitHub annotations cite failed recent account payments or a spending limit; no CI test steps executed.
- ESP32-S3 per-API validation and current cycles/footprint: **HW NOT VERIFIED / NOT MEASURED**.

Older recorded compiler and hardware results in repository history refer to earlier source revisions. The historical 2026-11-19 project test marker `GRIDELIS_ALL12_PASS` was a suite-level test-program marker, not complete per-API hardware coverage.

## Reproduce

```sh
cmake -S . -B build -DGRIDELIS_BUILD_TESTS=ON -DGRIDELIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
cmake -S . -B build-release -DGRIDELIS_BUILD_TESTS=ON -DGRIDELIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-release --config Release
ctest --test-dir build-release -C Release --output-on-failure
```
