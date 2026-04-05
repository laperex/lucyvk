# LucyVK

An experimental Vulkan rendering engine written in C++20, built as a personal deep-dive into low-level GPU programming. LucyVK wraps the Vulkan API with a clean abstraction layer while preserving direct control over the graphics pipeline.

## About

LucyVK is a from-scratch Vulkan engine, not a tutorial port. It explores the full modern Vulkan feature surface — including the traditional rasterization pipeline, mesh shading, and ray tracing. The engine is a work in progress and is primarily a learning and research vehicle for GPU-side rendering techniques.

## Dependencies

| Dependency | Purpose |
|---|---|
| [Vulkan SDK](https://vulkan.lunarg.com/) | Core graphics API + `glslc` shader compiler |
| [SDL2](https://www.libsdl.org/) | Window creation and input handling |
| CMake 3.7+ | Build system |
| C++20 compiler | GCC, Clang, or MSVC |

## Building

```bash
git clone https://github.com/laperex/LucyVK.git
cd LucyVK
mkdir build && cd build
cmake ..
make
```

Shaders are compiled automatically to SPIR-V during the build step via `glslc`. Compiled `.spv` files are placed in the `build/shaders/` directory.

## Project Structure

```
LucyVK/
├── include/        # Public headers
├── src/
│   ├── shaders/    # GLSL shader sources (auto-compiled to SPIR-V)
│   └── ...         # Engine source files
├── CMakeLists.txt
└── LICENSE
```

## What's Implemented

**Core Vulkan**
- Instance, physical device selection, logical device, and surface initialization
- Swapchain creation and management
- SDL2 window and event loop integration

**Shader Pipeline**

The build system supports the full modern Vulkan shader pipeline, compiled automatically via `glslc`:

| Stage | Extension | Pipeline |
|---|---|---|
| Vertex | `.vert` | Rasterization |
| Fragment | `.frag` | Rasterization |
| Geometry | `.geom` | Rasterization |
| Tessellation Control | `.tesc` | Rasterization |
| Tessellation Evaluation | `.tese` | Rasterization |
| Compute | `.comp` | Compute |
| Task | `.task` | Mesh Shading |
| Mesh | `.mesh` | Mesh Shading |
| Ray Generation | `.rgen` | Ray Tracing |
| Closest Hit | `.rchit` | Ray Tracing |
| Miss | `.rmiss` | Ray Tracing |

## Roadmap

- [ ] Vulkan Memory Allocator (VMA) integration for robust GPU memory management
- [ ] Render graph / frame graph abstraction
- [ ] Physically-based rendering (PBR) material system
- [ ] glTF 2.0 model loading
- [ ] Depth buffering and MSAA
- [ ] Bindless descriptor model
- [ ] ImGui integration for runtime debug UI
- [ ] Ray traced shadows and reflections
- [ ] Mesh shader-driven GPU culling
- [ ] Cross-platform support (Linux / Windows)

## License

[MIT](LICENSE)
