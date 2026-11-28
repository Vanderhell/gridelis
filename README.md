<p align="center"><img src="assets/banner.svg" alt="Gridelis — bounded grid and spatial indexing primitives"></p>

# Gridelis

Gridelis is a small C99 library for bounded grid and voxel indexing, neighborhood lookup, curve-based coordinate mapping, hierarchical paths, and integer layout partitioning.

[![C99 CI](https://github.com/Vanderhell/gridelis/actions/workflows/ci.yml/badge.svg)](https://github.com/Vanderhell/gridelis/actions/workflows/ci.yml)

## What it provides

- Row-major 2D grid index/coordinate conversion and checked grid capacities.
- Four-way, eight-way, and six-face voxel neighbors with explicit validity masks.
- Manhattan, Chebyshev, and Q16.16 octile distances.
- Signed coordinate wrapping and nearest-even grid snapping.
- Square-spiral and fixed 16-bit-per-axis Hilbert mappings.
- Quadtree and octree path encoders/decoders.
- Integer layout cells and contiguous span partitioning.

The library is deterministic and uses caller-owned data. It requires C99, does not require dynamic allocation or an operating system, and has no mandatory third-party dependencies. Public headers support C++ inclusion through C linkage.

## Quick start

```c
#include <gridelis/grid/index_2d_u32.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint32_t index;
    if (!gridelis_grid_index_2d_u32(16u, 12u, 3u, 4u, &index)) {
        return 1;
    }
    printf("cell index: %u\n", (unsigned)index);
    return 0;
}
```

## Build and test

```sh
cmake -S . -B build -DGRIDELIS_BUILD_TESTS=ON -DGRIDELIS_BUILD_EXAMPLES=ON -DGRIDELIS_STRICT_WARNINGS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Tests and examples are opt-in and remain disabled when Gridelis is consumed as a dependency.

## CMake integration

With an installed package:

```cmake
find_package(Gridelis CONFIG REQUIRED)
target_link_libraries(application PRIVATE Gridelis::Gridelis)
```

Or add the source directory to your project:

```cmake
add_subdirectory(external/gridelis)
target_link_libraries(application PRIVATE Gridelis::Gridelis)
```

## Direct source integration

Add `include/` to the compiler include path and compile only the implementation files needed by your application. For example, the row-major grid index API uses:

- `include/gridelis/grid/index_2d_u32.h`
- `src/gridelis_grid_index_2d_u32.c`

Each implementation includes its own public header. See [Architecture](docs/ARCHITECTURE.md) for integration details.

## Validation

The current local matrix covers all 20 callable APIs, Debug/Release GCC and MSVC builds, isolated public-header compilation, and an aggregate C++ inclusion/link check. Current Clang, sanitizer, remote CI, and ESP32-S3 results are listed accurately in [Testing](docs/TESTING.md). Current board status: **HW NOT VERIFIED**. Per-API timing and isolated memory measurements have not been made; see [Performance](docs/PERFORMANCE.md).

## Documentation

- [API reference](docs/API_REFERENCE.md)
- [Functional guide](docs/FAMILY_GUIDE.md)
- [Architecture and integration](docs/ARCHITECTURE.md)
- [Testing and validation](docs/TESTING.md)
- [Performance and memory](docs/PERFORMANCE.md)
- [Audit status](docs/AUDIT.md)

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
