# Gridelis Audit and Validation

Implemented public API count: **20**. Direct enabled call-site coverage: **20/20**.

The current MSVC 19.42.34444.0 Windows x64 runs with strict warnings passed **25/25 CTest entries in Debug** and **25/25 in Release**. This includes original root tests, enabled preserved module tests, and the added direct-coverage test. An installed-package CMake consumer using `find_package(Gridelis CONFIG REQUIRED)` and `Gridelis::Gridelis` also built and ran successfully.

The available record does not establish current GCC/Clang/sanitizer or remote Actions results for these latest changes. Current ESP32-S3 API-level validation is **HW NOT VERIFIED**; per-API cycles and isolated flash, static RAM, and stack are **NOT MEASURED**. Historical suite-level hardware evidence is explicitly separated in `PERFORMANCE.md`.

API contracts, oracle independence and full functional ownership review remain in progress. See `TESTING.md` and `API_REFERENCE.md` for per-function evidence.
