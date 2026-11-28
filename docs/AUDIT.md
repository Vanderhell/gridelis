# Audit status

## Verified scope

The current product exports **20 public callable functions** through 20 self-contained C99 headers and 20 explicit implementation files. All public names use the Gridelis namespace. No production algorithm was changed as part of this product API migration; implementation statements were mechanically renamed and headers reorganized by function.

## Checks completed locally

- Direct enabled call coverage: **20/20 APIs**.
- CTest: 34 entries (13 behavior programs, 20 isolated C header builds, and one aggregate C++ header/link smoke).
- GCC 16.1.0 Debug/Release: 34/34 each.
- MSVC 19.42.34444 Debug/Release: 34/34 each.
- `Gridelis::Gridelis` static target and optional C99 example build.
- Original source, header, module, and test trees were copied and SHA-256 checked before removing duplicated archival files from the product tree.

## Outstanding evidence

Clang, ClangCL, ASan, and UBSan passed locally. The GitHub Actions run for the source commit was blocked before job start (8 jobs, no steps executed). Current ESP32-S3 execution remains unverified. Per-API cycles, isolated flash/static RAM, and stack use are not measured. Randomized/property tests are finite samples and are not proof over every input domain. See [Testing](TESTING.md), [Performance](PERFORMANCE.md), and the per-function [API reference](API_REFERENCE.md).
