<div align="center">

# 🧊 3d-creator

**A `create-next-app`-style project generator for C++ / SDL2 / OpenGL games**

Spin up a working, rotating 3D cube in one command — then start building your gam

</div>

---

## What is this?

`3d-creator` is a command-line tool that scaffolds a minimal, ready-to-build **C++ 3D game project** using **SDL2** for windowing/input and **OpenGL 3.3 Core** for rendering. Run one command, `cd` into the folder it creates, and you already have a rotating 3D cube on screen — real code you can read, edit, and build on, not a black-box engine. Basically, it gives you a boilerplate code to setup opengl with sdl2, coz doing it manually is really brain-wrecking if that's a word.

and doing this was a pain, so the website will be handled by claude ;-;

https://3d-creator-site.vercel.app

```bash
3d-creator my-game
cd my-game
make run
```

That's it. No project setup, no boilerplate hunting, no wrestling with GLAD headers — just a clean starting point for OpenGL game development.

---

## ✨ Features

| | |
|---|---|
| 🚀 | **One-command scaffolding** — `3d-creator my-game` and you're building |
| 🧱 | **Modern OpenGL 3.3 Core** context, set up correctly via SDL2 |
| ⚙️ | **GLAD** pre-configured to load OpenGL function pointers |
| 📐 | **GLM** wired in for vector/matrix math (model, view, projection) |
| 🎲 | **Working example** — a shaded, rotating 3D cube with depth testing and delta-time-based animation |
| 🛠️ | **Simple Makefile** — `make`, `make run`, `make clean` |
| 📖 | **Transparent, editable code** — nothing hidden behind a framework |
| 🧩 | **Template-based** design, built to support more templates over time |

---

## 📋 Requirements

`3d-creator` currently targets **Ubuntu / Debian-based Linux** as the primary platform (other distros, Windows, and macOS are on the roadmap).

You'll need the following installed before generating or building a project:

| Tool | Purpose | Check | Install (Debian/Ubuntu) |
|---|---|---|---|
| **G++** (C++17) | Compiles the generated project | `g++ --version` | `sudo apt install g++` |
| **Make** | Builds the generated project | `make --version` | `sudo apt install make` |
| **SDL2** (dev libs) | Window creation, input, GL context | `sdl2-config --version` | `sudo apt install libsdl2-dev` |
| **OpenGL** (dev libs) | 3.3 Core rendering | — | `sudo apt install libgl1-mesa-dev` |
| **GLM** | Vector/matrix math header library | — | `sudo apt install libglm-dev` |
| **curl** & **tar** | Needed by the installer script | — | usually preinstalled |

> GLAD is bundled directly into every generated project (`include/glad/`, `src/glad.c`) — no separate install needed.

---

## 📦 Installation

Install `3d-creator` with a single command:

```bash
curl -fsSL https://raw.githubusercontent.com/0Armaan025/3d-creator/main/install.sh | bash
```

This will:

1. Download the latest version of the repo
2. Install the `3d-creator` executable to `~/.local/bin`
3. Install the built-in project template(s) to `~/.local/share/3d-creator`

If `~/.local/bin` isn't already on your `PATH`, the installer will tell you to add:

```bash
export PATH="$HOME/.local/bin:$PATH"
```

to your shell config (`.bashrc`, `.zshrc`, etc.).

---

## 🚀 Usage

Generate a new project:

```bash
3d-creator my-game
```

Then build and run it:

```bash
cd my-game
make run
```

Other Makefile commands:

```bash
make        # build only
make run    # build and execute
make clean  # remove build artifacts
```

### Example output

```
Creating 3D project 'my-game'...

Project created successfully!

Next:

  cd my-game
  make
  make run
```

### Error handling

`3d-creator` fails gracefully and never claims success when something goes wrong:

```bash
$ 3d-creator
Usage: 3d-creator <project-name>

$ 3d-creator my-game     # when ./my-game already exists
Error: 'my-game' already exists.
```

---

## ⚙️ How it works

Running `3d-creator <project-name>` does roughly the following:

1. **Validates** the project name you provided.
2. **Checks** whether a directory with that name already exists (and refuses to overwrite it).
3. **Locates** the built-in template (installed alongside the CLI in `~/.local/share/3d-creator/templates`).
4. **Copies** the template into a new folder named after your project.
5. **Hands you a ready-to-build project** — no further setup required.
6. **Prints next steps** so you know exactly what to run.

Under the hood, the generated project:

- Creates an **SDL2 window** and requests an **OpenGL 3.3 Core** context:
  ```cpp
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
  ```
- Initializes **GLAD** immediately after the context is created:
  ```cpp
  gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress);
  ```
- Sets up a **VAO/VBO**, compiles and links **vertex + fragment shaders**, and wires up vertex attributes.
- Builds **model / view / projection matrices** with GLM and animates the cube's rotation using **delta time**.
- Enables **depth testing**, renders the cube every frame, and **cleans up** OpenGL resources on exit.

Everything is plain, readable C++ — the point is for you to open `src/main.cpp` and understand (and change) every line.

---

## 🗂️ Generated project structure

```
my-game/
├── include/
│   ├── glad/
│   │   └── glad.h
│   └── KHR/
│       └── ...
├── src/
│   ├── glad.c
│   └── main.cpp
├── build/
├── Makefile
└── README.md
```

## 🗂️ CLI / repo structure

```
3d-creator/
├── 3d-creator            # the CLI script itself
├── install.sh            # one-line installer
├── templates/
│   └── basic/            # default project template
│       ├── include/
│       ├── src/
│       ├── Makefile
│       └── README.md
└── README.md
```

---

## 🧭 Roadmap

**In progress**
- [ ] Richer CLI output
- [ ] Dependency detection before generation
- [ ] `--help` / `--version` flags
- [ ] Template selection flag
- [ ] Stricter project-name validation

**Planned**
- [ ] `--template fps`, `--template empty`, `--list-templates`
- [ ] FPS-style camera template with WASD + mouse look
- [ ] Asset directories (`textures/`, `models/`, `shaders/`)
- [ ] Shader abstraction, model & texture loading
- [ ] Cross-platform support (Windows, macOS, more Linux distros)
- [ ] Automatic dependency installation/help
- [ ] Project configuration file & metadata

```
3d-creator my-game --template fps
3d-creator --list-templates
```

---

## 🎯 Design philosophy

- **Simplicity** — a beginner should be able to create a project with one command.
- **Transparency** — generated code should be understandable and editable, not hidden behind a framework.
- **Minimal dependencies** — only introduce a dependency when it earns its place.
- **Linux first** — the initial implementation targets Linux and standard dev tools, with other platforms to follow.
- **Expandability** — the template system grows without breaking the basics.

The long-term goal: make `3d-creator my-game` feel as effortless as `create-next-app`, while generating a clean, understandable C++/SDL2/OpenGL project ready for real experimentation and game development.

---

## 🤝 Contributing

Issues and pull requests are welcome — whether it's a new template, platform support, or a fix to the generated example. Since the project is still early-stage, opening an issue to discuss bigger changes first is appreciated.

## 📄 License

MIT — see [`LICENSE`](LICENSE) for details.

---

<div align="center">

Made by [**0Armaan025**](https://github.com/0Armaan025) & Website by Claude :D

</div>
