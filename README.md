# retronomicon

Backend-neutral core library for the Retronomicon workspace.

## Current Status

This repository is on the `remove_sdl` branch and is being shaped into the
engine core that graphics, audio, and gameplay modules plug into. The active
CMake target builds the modern core modules under `src/`:

- `entity`
- `component`
- `system`
- `manager`
- `animation`
- `input`
- `engine`
- `scene`

The workspace's `docs/status.md` lists the last revisions with the old
physics, scripting, menu and character code. Some legacy modules still
include headers under `include/retronomicon/lib/`. Use the active module
headers for new code.

## Foundation library

`Retronomicon::Core` provides math, the base asset and font types, and binary,
text, and image loading. Its headers live in `core/include/retronomicon/`.
Keep using includes such as `retronomicon/math/rect.h`. The old `include/`
paths forward to the same definitions.

Build only this C++17 library from the engine repository with the following commands.

```sh
git submodule update --init external/stb
cmake -S core -B build-core
cmake --build build-core --target retronomicon-core
```

The full engine also requires the workspace's `retronomicon-graphics/`
directory. Set `RETRONOMICON_GRAPHICS_SOURCE_DIR` if it is outside the
default sibling location.

## Backend Contracts

Concrete backend modules must implement these core interfaces:

- `retronomicon::graphics::renderer::IRenderer`
- `retronomicon::graphics::IWindow`
- `retronomicon::manager::TextureManager`
- `retronomicon::input::RawInput`
- `retronomicon::audio::IAudioPlayer`

Core code should not include SDL, OpenGL, Vulkan, DirectX, OpenAL, or platform
headers. Those belong in sibling backend repositories.

## GameEngine Contract

`GameEngine` coordinates injected systems. It does not create platform windows
or devices. Backend setup should happen outside core, then be injected through:

- `RenderManager`
- `SceneManager`
- `setInputModule(...)`
- `setAudioPlayer(...)`

`GameEngine::init(...)` currently validates that required injected systems are
available. `GameEngine::tick(dt)` advances one frame and exists so tests and
tools can verify loop behavior without entering `run()`.

## Build And Test

```sh
git submodule update --init --recursive
cmake -S . -B build
cmake --build build
```

The `engine_tests` target runs after build. Current coverage includes math and
basic engine coordination with fake renderer/input/scene test doubles.

## Continuation Checklist

1. Keep growing tests around backend contracts before large refactors.
2. Keep platform-specific behavior in graphics and audio drivers.
3. Add fake `TextureManager` tests for sprite/text rendering paths.
4. Add a backend-neutral example scene in the workspace, then migrate
   conversation/card/platformer examples to use the same pattern.

## Notes For Future Codex Sessions

Start by running the core tests and reading `tests/test_game_engine.cpp`. That
file defines the current expected contract for injected backends. Avoid changing
backend APIs without updating both the fake test doubles and the SDL/OpenGL/
Vulkan backend implementations in the workspace.
