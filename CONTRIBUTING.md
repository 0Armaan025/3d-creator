# Contributing to 3d-creator

Thanks for wanting to help out. This project is early-stage, so contributions
of any size are useful — typo fixes, template ideas, platform support,
bug reports, all of it.

## Before you start

For anything bigger than a small fix (new template, new flag, structural
changes to the CLI), please open an issue first to discuss it. Saves you
from writing a PR that doesn't fit the direction of the project.

For small stuff (typos, docs, obvious bugs) just send a PR directly.

## Getting set up

You'll need the same tools required to build a generated project:

- g++ with C++17 support
- make
- libsdl2-dev
- libgl1-mesa-dev
- libglm-dev

Clone the repo and try generating a project locally to make sure your
environment works before making changes:

```bash
git clone https://github.com/0Armaan025/3d-creator
cd 3d-creator
./3d-creator test-project
cd test-project
make run
```

If the cube spins, you're good to go.

## Project layout

```
3d-creator/
├── 3d-creator        # the CLI script
├── install.sh         # installer
├── templates/
│   └── basic/          # default generated project template
└── REQUIREMENTS.md     # spec / design doc for the project
```

Read `REQUIREMENTS.md` first — it lays out what the CLI is supposed to do,
current status, and what's planned. Most "is this in scope" questions are
answered there.

## Making changes

- **CLI changes** — edit the `3d-creator` script directly. Keep it simple
  and dependency-free where possible; this is meant to stay a small script,
  not grow into a framework.
- **Template changes** — edit files under `templates/basic/`. If you're
  adding a new template, put it in its own folder under `templates/` and
  don't touch `basic/` unless you have a reason to.
- **Generated code** — the example project should stay readable. Someone
  should be able to open `main.cpp` and understand what's happening without
  digging through abstractions. If you're adding a feature to the example
  (camera, lighting, whatever), make sure it doesn't turn the "minimal"
  template into something else — that belongs in a new template instead.

## Testing your change

There's no test suite yet. To check your change didn't break anything:

```bash
./3d-creator test-project
cd test-project
make
make run
make clean
```

Make sure all three commands work and the project still builds and runs.
If you touched `install.sh`, actually run it in a clean environment (a
docker container or VM) rather than assuming it works.

## Commit messages

Nothing fancy required, just make them describe what changed. `fix typo`,
`add fps template`, `handle existing directory error` — that kind of thing.

## Pull requests

- Keep PRs focused on one thing. A template PR and a CLI-flag PR should be
  two PRs, not one.
- Explain what the change does and why in the PR description.
- If it changes CLI output or generated files, paste before/after output
  if it's easy to.

## Reporting bugs

Open an issue with:

- what command you ran
- what you expected to happen
- what actually happened
- your OS / distro
- output of `g++ --version`, `make --version`, `sdl2-config --version`

## Code of conduct

Be reasonable. Disagree about code, not about people.
