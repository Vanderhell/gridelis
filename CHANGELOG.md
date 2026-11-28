# Changelog

## 0.2.0

- Introduced the `gridelis_` public symbol namespace and categorized public headers under `include/gridelis/`.
- Added the `Gridelis::Gridelis` CMake target, install/export package support, and opt-in test/example builds.
- Added independent public-header and aggregate C++ integration checks.
- No production algorithm was changed during the namespace and layout migration.
- **Breaking API change:** applications using the legacy project-prefixed function names or old header paths must migrate to the Gridelis names and new include paths.
