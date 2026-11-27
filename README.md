# LearnOpenGL Exercises in C

Solutions to the exercises from [LearnOpenGL](https://learnopengl.com) by Joey de Vries, written in C instead of C++. This repository contains only the exercise solutions, not the book's tutorial code.

## Requirements

- A C compiler (GCC or Clang)
- CMake 3.15 or newer
- GLFW 3.3 or newer
- A GPU and driver with OpenGL 3.3 core profile support
- glad, generated for OpenGL 3.3 core (in `lib/glad`)

On Debian or Ubuntu:

```bash
sudo apt install build-essential cmake libglfw3-dev libgl-dev
```

On Fedora:

```bash
sudo dnf install gcc cmake glfw-devel mesa-libGL-devel
```

On macOS with Homebrew:

```bash
brew install cmake glfw
```

## Building

```bash
cmake -B build
cmake --build build
```

Each exercise is built as its own program in `build/`. To build a single exercise:

```bash
cmake --build build --target getting_started_exercise_1
```

Target names follow the pattern `<chapter>_exercise_<n>`.

## Running

```bash
./build/getting_started_exercise_1
```

Programs read their shaders through the `PROJECT_ROOT` compile definition, which `CMakeLists.txt` sets to the project root. They therefore work from any directory.

## Project layout

```
.
├── CMakeLists.txt
├── lib/
│   └── glad/                     # glad loader (glad.h, glad.c)
├── src/
│   ├── getting_started/
│   │   ├── exercise_1.c
│   │   └── exercise_2.c
│   ├── lighting/
│   ├── model_loading/
│   ├── advanced_opengl/
│   ├── advanced_lighting/
│   ├── pbr/
│   └── in_practice/
├── shaders/
│   ├── common/                   # shaders shared by several exercises
│   └── getting_started/
│       ├── exercise_1.vert
│       ├── exercise_1.frag
│       ├── exercise_2.vert
│       └── exercise_2.frag
└── README.md
```

Each exercise has one source file in `src/<chapter>/` and one shader pair in `shaders/<chapter>/` with the same name. Shaders that more than one exercise uses go in `shaders/common/`.

Adding a new `exercise_N.c` file is enough for CMake to pick it up on the next build.

## Exercises

| Chapter           | Topic                                                                                                                                          | Status      |
| ----------------- | ---------------------------------------------------------------------------------------------------------------------------------------------- | ----------- |
| Getting started   | Hello Window, Hello Triangle, Shaders, Textures, Transformations, Coordinate Systems, Camera                                                   | In Progress |
| Lighting          | Colors, Basic Lighting, Materials, Lighting Maps, Light Casters, Multiple Lights                                                               | Not started |
| Model loading     | Mesh, Model                                                                                                                                    | Not started |
| Advanced OpenGL   | Depth and stencil testing, Blending, Face culling, Framebuffers, Cubemaps, Advanced data and GLSL, Geometry shaders, Instancing, Anti-aliasing | Not started |
| Advanced lighting | Advanced lighting, Gamma correction, Shadows, Normal mapping, Parallax mapping, HDR, Bloom, Deferred shading, SSAO                             | Not started |
| PBR               | Theory, lighting, IBL                                                                                                                          | Not started |
| In practice       | Debugging, Text rendering, Breakout                                                                                                            | Not started |

Each solution is marked with a comment at the top of its exercise section, for example:

```c
/* Exercise 2: move the triangle with the keyboard */
```

## Conventions

- **OpenGL:** 3.3 core profile, unless an exercise needs a newer version
- **Errors:** Shader and program compile errors are printed to `stderr`. Programs exit with a non-zero status when a resource fails to load.

## Troubleshooting

- **`Could not open ... .vert` or `.frag`:** Check that the shader exists under `shaders/<chapter>/` with the same name as the exercise. Then rerun `cmake -B build` so `PROJECT_ROOT` is set correctly.
- **`#error OpenGL header already included`:** Include `<glad/glad.h>` before `<GLFW/glfw3.h>`, and define `GLFW_INCLUDE_NONE` before the GLFW include.
- **Black window or crash on startup:** Call `gladLoadGLLoader` only after `glfwMakeContextCurrent`. Check driver support for OpenGL 3.3 with `glxinfo -B` on Linux.
- **`find_package(glfw3)` fails:** Install the GLFW development package for your system (see Requirements).

## Credits

The exercises and original C++ code come from [LearnOpenGL](https://learnopengl.com) by Joey de Vries, licensed under [CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/). This repository is an unofficial C port for learning purposes.
