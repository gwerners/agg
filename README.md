# AGG - Anti-Grain Geometry 2.4

This repository contains a copy of the **Anti-Grain Geometry (AGG) 2.4** library
by **Maxim Shemanarev** (1966-2013), preserved here to serve as a dependency for
the [TEXGEN](https://github.com/gwerners/TEXGEN) procedural texture generator.

AGG is a high-quality, high-performance 2D vector graphics library written in
C++. It produces pixel images in memory from vectorial data and excels at
sub-pixel anti-aliased rendering with no dependencies on any particular graphics
API or hardware acceleration.

## Origin

The original AGG library was developed by Maxim Shemanarev and hosted at
[www.antigrain.com](http://www.antigrain.com). The source code used here
corresponds to **AGG version 2.4**, the last release by the original author.

This is not a fork with modifications to the library itself. The AGG source code
under `agg_lib/` is kept as-is from the original distribution. The surrounding
build files and platform integration code (raylib backend, CMake) are additions
to facilitate building and testing.

## License

AGG 2.4 is distributed under a permissive free software license. See
[LICENSE](LICENSE) for the full text.

In summary: you may copy, use, modify, sell and distribute this software provided
the original copyright notice appears in all copies.

## Repository structure

```
agg_lib/          AGG 2.4 library (original source)
  include/        Public headers (130+ files)
  src/            Implementation files
  src/ctrl/       Interactive control widgets
  examples/       Original AGG demo source files
  CMakeLists.txt  Builds AGG as a static library

work/             Platform integration (raylib backend, launcher)
cmake/            CMake helper modules and dependency fetching
res/              Test images and resources
```

## Building

Requires CMake 3.23+ and a C++17 compiler.

```bash
./build.bash        # Configure and build
./run.bash          # Run the launcher
```

Dependencies (fetched automatically by CMake):
- [raylib](https://github.com/raysan5/raylib) 5.5 - windowing and rendering backend
- [Dear ImGui](https://github.com/ocornut/imgui) - UI for the example launcher

## Using AGG as a library

To use only the AGG static library in another project (e.g. via CMake
`add_subdirectory` or `FetchContent`), point to the `agg_lib/` directory:

```cmake
add_subdirectory(path/to/agg/agg_lib)
target_link_libraries(your_target PRIVATE agg)
```

This gives you access to all AGG headers and links the static library. No
external dependencies are required for the library itself.

## Acknowledgments

This library is the work of **Maxim Shemanarev** (1966-2013), who dedicated years
to creating one of the finest software rasterization engines ever written. His
contributions to computer graphics are preserved here with respect and gratitude.
