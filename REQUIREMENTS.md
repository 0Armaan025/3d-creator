# 3D Creator — Requirements

## Overview

`3d-creator` is a command-line project generator for creating minimal C++ 3D game projects using:

- SDL2
- OpenGL 3.3+
- GLAD
- GLM
- G++
- Make

The goal is to provide a simple experience similar to:

```bash
npx create-next-app@latest my-app
```

but for small C++ OpenGL projects.

---

## 1. System Requirements

### Operating System

Primary target:

- Ubuntu / Debian-based Linux

Future support may include:

- Arch Linux
- Fedora
- Other Linux distributions
- Windows
- macOS

---

## 2. Required Development Tools

The system should have:

### C++ Compiler

G++ with C++17 support.

Check:

```bash
g++ --version
```

The project should compile using:

```bash
-std=c++17
```

---

### Make

Required for building generated projects.

Check:

```bash
make --version
```

---

### SDL2

SDL2 development libraries are required.

Ubuntu/Debian:

```bash
sudo apt install libsdl2-dev
```

Check:

```bash
sdl2-config --version
```

---

### OpenGL

OpenGL development libraries are required.

Ubuntu/Debian:

```bash
sudo apt install libgl1-mesa-dev
```

The generated project targets:

```text
OpenGL 3.3 Core
```

---

### GLM

GLM provides vector and matrix mathematics.

Ubuntu/Debian:

```bash
sudo apt install libglm-dev
```

The generated project uses:

```cpp
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
```

---

## 3. GLAD

GLAD is used to load modern OpenGL functions.

The generated project should contain:

```text
include/
├── glad/
│   └── glad.h
└── KHR/
    └── ...
```

and:

```text
src/
└── glad.c
```

GLAD must be initialized **after** creating the SDL OpenGL context:

```cpp
gladLoadGLLoader(
    (GLADloadproc)SDL_GL_GetProcAddress
);
```

---

# 4. Generated Project Structure

Running:

```bash
3d-creator my-game
```

should generate:

```text
my-game/
├── include/
│   ├── glad/
│   │   └── glad.h
│   └── KHR/
│       └── ...
│
├── src/
│   ├── glad.c
│   └── main.cpp
│
├── build/
│
├── Makefile
└── README.md
```

---

# 5. Default Example

The generated project should contain a working rotating 3D cube.

The example should demonstrate:

- SDL2 window creation
- OpenGL context creation
- GLAD initialization
- VAO
- VBO
- Vertex shaders
- Fragment shaders
- Shader compilation
- Shader linking
- Vertex attributes
- Model matrix
- View matrix
- Projection matrix
- Depth testing
- Delta time
- Object rotation
- OpenGL cleanup

The generated program should run immediately after:

```bash
make run
```

---

# 6. OpenGL Configuration

The generated project should request:

```text
OpenGL 3.3
Core Profile
```

Using SDL:

```cpp
SDL_GL_SetAttribute(
    SDL_GL_CONTEXT_MAJOR_VERSION,
    3
);

SDL_GL_SetAttribute(
    SDL_GL_CONTEXT_MINOR_VERSION,
    3
);

SDL_GL_SetAttribute(
    SDL_GL_CONTEXT_PROFILE_MASK,
    SDL_GL_CONTEXT_PROFILE_CORE
);
```

---

# 7. Build System

Generated projects should use a `Makefile`.

Required commands:

```bash
make
```

Build the project.

```bash
make run
```

Build and execute the project.

```bash
make clean
```

Remove build artifacts.

The compiled executable should be placed inside:

```text
build/
```

---

# 8. CLI Requirements

The main command should be:

```bash
3d-creator <project-name>
```

Example:

```bash
3d-creator my-game
```

The command should:

1. Validate the project name.
2. Check whether the destination already exists.
3. Locate the built-in template.
4. Copy the template.
5. Create a ready-to-build project.
6. Display the next steps.

Example output:

```text
Creating 3D project 'my-game'...

Project created successfully!

Next:

  cd my-game
  make
  make run
```

---

# 9. Error Handling

The CLI should fail gracefully.

### Missing project name

```bash
3d-creator
```

Output:

```text
Usage: 3d-creator <project-name>
```

### Existing directory

```bash
3d-creator my-game
```

when `my-game` already exists:

```text
Error: 'my-game' already exists.
```

### Missing template

If the template cannot be found:

```text
Error: template not found:
<template-path>
```

The CLI must not report successful project creation when a required operation fails.

---

# 10. Template System

Templates should be stored separately from the CLI logic.

Current structure:

```text
templates/
└── basic/
    ├── include/
    ├── src/
    ├── Makefile
    └── README.md
```

Future templates may include:

```text
templates/
├── basic/
├── empty/
├── fps/
└── engine/
```

The CLI should be designed so additional templates can be added without rewriting the entire program generator.

---

# 11. Future Features

Potential future commands:

```bash
3d-creator my-game
```

```bash
3d-creator my-game --template fps
```

```bash
3d-creator my-game --template empty
```

```bash
3d-creator --list-templates
```

```bash
3d-creator --version
```

```bash
3d-creator --help
```

---

## 12. Future Generated Engine Structure

Eventually, a more advanced template may generate:

```text
my-game/
├── assets/
│   ├── textures/
│   ├── models/
│   └── shaders/
│
├── include/
│   ├── glad/
│   ├── Camera.h
│   ├── Shader.h
│   └── ...
│
├── src/
│   ├── glad.c
│   ├── Camera.cpp
│   ├── Shader.cpp
│   └── main.cpp
│
├── build/
│
├── Makefile
└── README.md
```

Possible engine features:

- FPS camera
- WASD movement
- Mouse look
- Shader abstraction
- Model loading
- Texture loading
- Lighting
- Materials
- Entity system
- Input system
- Audio
- Asset management
- Scene management

---

# 13. Design Philosophy

`3d-creator` should prioritize:

### Simplicity

A beginner should be able to create a project with one command.

### Transparency

Generated code should be understandable and editable.

### Minimal Dependencies

Only introduce dependencies when they provide meaningful functionality.

### Linux First

The initial implementation targets Linux and should work cleanly with standard development tools.

### Expandability

The template system should allow increasingly sophisticated projects without breaking basic projects.

---

# 14. Current Status

### Implemented

- [x] Global `3d-creator` command
- [x] Project name argument
- [x] Project existence validation
- [x] Template-based project generation
- [x] SDL2 setup
- [x] OpenGL 3.3 setup
- [x] GLAD setup
- [x] GLM setup
- [x] Makefile
- [x] Rotating 3D cube example
- [x] Depth testing
- [x] Basic shader system

### In Progress

- [ ] Better CLI output
- [ ] Dependency detection
- [ ] `--help`
- [ ] `--version`
- [ ] Template selection
- [ ] Project-name validation

### Planned

- [ ] FPS template
- [ ] Camera template
- [ ] Mouse input
- [ ] Asset directories
- [ ] Shader templates
- [ ] Cross-platform support
- [ ] Automatic dependency installation/help
- [ ] Configuration file
- [ ] Project metadata

---

# 15. Goal

The final goal is to make:

```bash
3d-creator my-game
```

feel like:

```bash
create-next-app my-game
```

but generate a clean, understandable C++/SDL2/OpenGL project ready for experimentation and game development.
