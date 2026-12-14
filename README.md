# Nova UI

A customizable, native C++ UI framework built on Dear ImGui, with its own
widgets, animations and visual styles.

**Version:** 1.26.0-rc.1 · C++17 core / C++20 extras · Windows & Linux

![Nova UI component showcase in the Nebula theme](docs/previews/showcase.png)

<details>
<summary>Preview gallery — all seven themes and standalone demos</summary>

**Themes**

![Classic, Eclipse / Orbit, Nebula, Vanguard, Mono, Ember and Slate](docs/previews/themes.png)

**Nova Explorer** — example file browser built with Nova UI.

![Nova Explorer](docs/previews/explorer.png)

**Nova Bone Studio** — fictional 3D rig visualization built with Nova UI.

![Nova Bone Studio in the Ember theme](docs/previews/bone-studio.png)

</details>

## Features

- Seven themes: Classic, Eclipse / Orbit, Nebula, Vanguard, Mono, Ember and Slate.
- Animated controls, horizontal and vertical navigation, inline color pickers and responsive layouts.
- Tables, virtualized ListView, forms, galleries, command palette, custom icons and images.
- Optional drawing effects, timelines, notifications, console and settings profiles.

## Quick start

**Windows** — Visual Studio 2022 or MSVC Build Tools with Desktop development with C++:

```bat
build.bat
run.bat
```

**Linux** — install SDL2, OpenGL and X11 development dependencies:

```sh
sudo apt install build-essential pkg-config libsdl2-dev libgl1-mesa-dev libx11-dev libxext-dev
sh build.sh
sh run.sh
```

The standalone showcase uses Win32/DX11 or SDL2/OpenGL3. Switch themes in Appearance.

## Use Nova UI in your project

Include [nova/nova.hpp](include/nova/nova.hpp) in your existing ImGui application.
With CMake, add Nova UI as a subdirectory and link `Nova::UI`.
The core uses Dear ImGui 1.92.9b; do not link a second ImGui copy.

## Documentation

- [Developer guide](docs/Guide.md) — integration, build options, widgets and tests.
- [Themes](docs/Themes.md) — visual styles and customization.
- [Release notes](docs/Release-notes.md) — feature details and examples.
- [BasicGraphicsHook](https://github.com/0xB7D/BasicGraphicsHook) — graphics overlay framework with Nova UI bundled.

**Status:** Source release candidate. 1,676 headless widget checks passed;
native Windows and desktop compositor validation remain pending.

[Dear ImGui license](third_party/LICENSE.txt)
