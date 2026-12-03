# Testing and validation

## Direct API coverage

All **20/20** callable APIs are directly invoked by enabled behavior tests. Thirteen behavior programs are registered: the aggregate API/property suite, plus focused tests for neighbors, octile distance, spiral mapping, wrapping, Hilbert mapping, tree paths, snapping, and 3D voxel neighbors. The deterministic suite includes 100,000 seeded cases for applicable distance, coordinate round-trip, curve, and layout properties. Grid neighbor4 and neighbor8 each receive 100,000 seeded checks against independently derived coordinate masks and indices. Eight focused tests now use explicit `CHECK` failures that work in Release independently of `NDEBUG`; the other assertion-based test targets keep `NDEBUG` undefined through target-local CMake settings.

CTest also compiles each public header independently as strict C99 and includes all headers in a C++ translation unit that links the C library. Total enabled CTest count: **34**.

## Local host matrix

Strict warnings were enabled (`-Wall -Wextra -Wpedantic -Werror`; MSVC/ClangCL `/W4 /WX`).

| Toolchain | Configuration | Result |
|---|---|---|
| GCC 16.1.0, WinLibs UCRT | Debug / Release | PASS, 34/34 each |
| GCC 13.3.0, Ubuntu 24.04 / WSL | Debug / Release | PASS, 34/34 each |
| Clang 18.1.3, Ubuntu 24.04 / WSL | Debug / Release | PASS, 34/34 each |
| ClangCL 19.1.5, Visual Studio 2022 | Debug / Release | PASS, 34/34 each |
| MSVC 19.42.34444.0 | Debug / Release | PASS, 34/34 each |
| GCC 13.3.0 AddressSanitizer, Ubuntu 24.04 / WSL | Debug | PASS, 34/34 |
| GCC 13.3.0 UndefinedBehaviorSanitizer, Ubuntu 24.04 / WSL | Debug | PASS, 34/34 |
| GitHub Actions for source commit `ad6971b56b6d6a0ec8b9e5888ef47c5a34df14e3` | - | BLOCKED BEFORE JOB START in [run 46092509121](https://github.com/Vanderhell/gridelis/actions/runs/46092509121); 8 jobs ended before any step ran, so no remote tests executed |

The optional minimal C99 example built with GCC, MSVC, and ClangCL. Installed `find_package(Gridelis CONFIG REQUIRED)` consumption passed with GCC; `add_subdirectory()` and direct strict-C99 source integration also passed with GCC. The consuming CMake target registered no tests by default.

## Reproduce

```sh
cmake -S . -B build -DGRIDELIS_BUILD_TESTS=ON -DGRIDELIS_BUILD_EXAMPLES=ON -DGRIDELIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Embedded validation

Current revision: **HW NOT VERIFIED**. Historical ESP32-S3 suite evidence is distinguished in [Performance](PERFORMANCE.md); it does not establish current revision or per-API coverage.

## Release assertion regression fix (2026-12-03)

The behavior-test targets explicitly undefine `NDEBUG` in all configurations. The generated GCC Release commands contain `-DNDEBUG ... -UNDEBUG`; the generated MSVC test project lists `NDEBUG` under `UndefinePreprocessorDefinitions`. The eight focused tests listed below now use explicit `CHECK` failures, so their validations remain active without depending on those compiler settings.

## Explicit-check test updates

The focused tests for octile distance, spiral indexing, Hilbert indexing, quadtree/octree encode/decode, and 3D six-neighbor lookup were converted from `assert()` to diagnostics plus process failure. Their existing boundary, invalid-input, differential and round-trip cases remain intact. MSVC 19.42 Debug and Release full CTest passed 34/34 in both configurations after the conversion. Other toolchain results in the matrix above predate this edit; GCC/Clang were not rerun here.

After the CMake change, strict GCC 16.1.0 and MSVC 19.42.34444.0 builds each passed 34/34 CTest tests in Debug and Release. The 34 entries are 13 behavior tests, 20 isolated C header builds, and one C++ header/link smoke test. Clang was not rerun for this change.
