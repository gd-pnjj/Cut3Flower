# Flower3D Tutorial

## 1. Introduction

Flower3D is a lightweight desktop application that renders an interactive, rotating 3D flower with OpenGL. By the end of this tutorial you will have built the project, launched the viewer, and learned how to interact with the scene.

## 2. Prerequisites

- A C++17 compiler (GCC, Clang, or MSVC)
- CMake 3.16 or newer
- Git
- OpenGL-capable graphics drivers

## 3. Getting the code

```bash
git clone https://github.com/gd-pnjj/Cut3Flower.git
cd Cut3Flower
```

## 4. Building

```bash
cmake -S . -B build
cmake --build build
```

Dependencies (GLFW, GLM, spdlog) are downloaded automatically by CMake `FetchContent` on the first configure (network access required once).

## 5. Running

```bash
./build/flower3d
```

You should see a window titled `Flower3D v1.1.3` displaying a 3D flower that slowly rotates. Run the command from the project root so the relative `shaders/` directory can be resolved.

## 6. Interacting

- **Left drag** — orbit the camera around the flower.
- **Shift + left drag** — orbit around the current view target.
- **Scroll** — zoom in and out.
- **Esc** — quit the application.

A screenshot or GIF of the running app helps a lot here (see `g_evolution.gif` in the repository root).

## 7. Running the tests

```bash
ctest --test-dir build --output-on-failure
```

This runs the GoogleTest suite (46 unit tests across the Flower, Camera, Logger, Shader, and Renderer modules). Tests that need a display auto-skip when none is available.

## 8. Troubleshooting

- **Problem:** window does not open → **Solution:** update your graphics drivers and confirm OpenGL is available on your system.
- **Problem:** CMake cannot find OpenGL → **Solution:** install the OpenGL development files (e.g. `libgl1-mesa-dev` on Debian/Ubuntu, or the Xcode command line tools on macOS) and re-run `cmake -S . -B build`.
- **Problem:** shaders fail to load at runtime → **Solution:** run the binary from the project root, or copy the `shaders/` folder next to the executable.

## 9. Going further

- [README](../README.md) — full build, packaging, and static-analysis instructions.
- Generated API documentation — run `doxygen Doxyfile` and open `docs/html/index.html`.