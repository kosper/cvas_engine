
---

# `README.md`

# Cvas Engine

A small experimental 3D engine written in C/C++ with a **no-libraries philosophy**:  
- No third-party libraries (except one temporary image loader header)  
- No reliance on the C standard library(except temporary string formatting function).  
- Direct use of platform APIs and graphics APIs. 

This project is a personal learning effort to understand low-level engine architecture, graphics APIs, and systems programming.

---

## Features

- **Renderer abstraction layer** with Direct3D 12 backend, for now
- **Shader pipeline** with vertex/pixel shaders and support for more
- **Custom OBJ loader and custom MTL Parser**
- **Camera system** which supports perspective and orthographic camera creation
- **Texture system** with temporary image loader (planned replacement with custom loader)
- **Material system** with basic properties such us shinyness and specular strength
- **Lighting** Implemented using the Phong lighting model for the time being

- **Platform layer** for:
  - **File I/O**
  - **Console logging**
  - **Window creation & event loop**
  - **Memory allocations**

- **Core utilities**: 
  - **math utilities** implemented sin, cos, tan from scratch
  - **matrices and vectors**
  - **Logging** supports console and file logging
  - **Event System** using the pub-sub architecture
  - **Assertions**
  - **String and memory utilities**
  - **Input system** supports keyboard and mouse(keycodes are cross-platform)

- **Data Structures**:
  - **Dynamic array implementation**
  - **Hashmap implementation** with collision handling

- **Test app** demonstrating:
  - Engine initialization
  - Window creation
  - OBJ mesh loading
  - Phong Lighting
  - Texture mapping
  - Camera movement
  - Rendering via D3D12

---

## Demo
![Demo Screenshot](docs/demo_screenshot.png)

---

## Design Philosophy

- **No external dependencies**  
  - No STL containers, smart pointers, or high-level frameworks  
  - No reliance on `libc` for runtime (custom string/IO/memory utilities instead)

- **Low-level focus**  
  - Directly manage GPU resources, command lists, and synchronization  
  - Explicit memory management and ownership rules

- **Educational**  
  - Project exists to learn the graphics pipeline, resource lifetimes, and platform APIs from first principles

---

## Roadmap / TODO

See [TODO.md](TODO.md) for future plans.

---

## Build Instructions

See [BUILD.md](BUILD.md) for step-by-step build & run guide.

---

## License

See [LICENSE](LICENSE).

---

## Assets

-Cottage model: https://free3d.com/3d-model/abandoned-cottage-house-825251.html
-Low poly tree model: https://free3d.com/3d-model/low-poly-dead-tree-16797.html
