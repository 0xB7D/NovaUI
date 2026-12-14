# Nova UI · v1.26.0-rc.1

Nova UI is a standalone C++17 core widget library (C++20 for extras and showcase) for Dear ImGui. It comes with native Windows (Win32/DX11) and Linux (SDL2/OpenGL3) showcase applications. The core uses Dear ImGui 1.92.9b and its internal widget APIs. Retest before upgrading ImGui.

The v1.20 base brought the reusable UI from BasicGraphicsHook v1.20.0-rc.1 into Nova UI. Existing projects can keep including `<nova/nova.hpp>`. If you list sources manually, add `advanced.cpp`, `components.cpp`, `inputs.cpp`, `layout.cpp`, `structure.cpp`, `workspace.cpp`, `forms.cpp` and `collection.cpp`. The build scripts already include them.

## v1.26 ListView

A reusable file-list / asset-browser widget, inspired by Nova Explorer's improved
file list. It does not replace or change the existing `DataTable` API.

- Rounded, full-width hover and selection, theme-aware panel and keyboard focus.
- Aligned, clickable sort headings, icon padding and UTF-8-safe ellipsis (including
  literal `##` in filenames). Fixed widths shrink in narrow views; zero widths stretch.
- Optional vector/texture icons using `Nova::Icon`, disabled rows, empty states,
  caller-owned sort state, and fixed-height virtualization for large lists.
- Single click selects, double click or focused Enter activates. Sort and selection
  are caller-owned, so sorting does not invalidate a stable row key.

```cpp
static Nova::ListViewState sort{0, false};
static std::string selection = "notes";
const Nova::ListViewColumn columns[] = {{"Name", 0}, {"Type", 100}};
const char* cells[] = {"Notes.md", "Document"};
const Nova::ListViewRow rows[] = {
    {"notes", cells, 2, Nova::Icons::Image(Nova::Icons::Type)}
};
auto result = Nova::ListView("files", columns, 2, rows, 1, selection.c_str(), sort);
if (result.Clicked >= 0) selection = rows[result.Clicked].Key;
if (result.Activated >= 0) { /* open caller-owned resource */ }
if (result.SortChanged) { /* sort rows next frame using sort.SortColumn/Descending */ }
```

All keys must be unique and stable; cells and keys are borrowed during the call.
Use `ListViewOptions` for row/header sizes, spacing, height, optional header,
reserved icon space, disabled state and empty text. The Structure showcase
demonstrates sorting and selection next to the original table.

## v1.25 image and icon system

The **Icons** showcase demonstrates the shared `Nova::Icon` representation:
vector painters and borrowed renderer textures (including atlas regions with
custom UVs and preserved source aspect ratio). No decoding, GPU allocation or
file I/O is performed in the core.

- `TextureImage` wraps a texture reference, source dimensions, optional UVs and tint.
- `Image` draws a static aspect-fit preview; optional stretch, border, tooltip.
- `IconButton` draws a compact icon-only themed button with a stable caller ID.
- `ImageButton` fills a padded button with a texture or painter. Clicks return
  true just like `Button`; the caller owns selection and actions.
- `ButtonOptions` adds `ImagePosition`, `ImageSize`, `ImageSpacing`,
  `HorizontalPadding` without changing previous aggregate field order.
- `ToggleOptions` adds label images on either side, plus `OnImage` and
  `OffImage` in the animated thumb. `ThumbImageSize` is bounded by the actual
  theme thumb geometry; use a larger track for legible symbols. Vector thumb icons
  get automatic contrast by default; disable `AutoThumbTint` to preserve an explicit tint.
  Raster textures always retain their own tint.
- 20 new original built-in vector painters (32 total); no icon font dependency.

```cpp
#include <nova/nova.hpp>
#include <nova/icons.hpp>
Nova::ButtonOptions button;
button.Image = Nova::Icons::Image(Nova::Icons::Folder);
button.ImagePosition = Nova::IconPosition::Right;
if (Nova::Button("Open", button)) { /* caller action */ }

Nova::ToggleOptions toggle;
toggle.Image = Nova::Icons::Image(Nova::Icons::Volume);
toggle.OnImage = Nova::Icons::Image(Nova::Icons::Check, IM_COL32(20,20,20,255));
toggle.OffImage = Nova::Icons::Image(Nova::Icons::Cross, IM_COL32(20,20,20,255));
toggle.Width = 58; toggle.Height = 30;
Nova::Toggle("Audio", &enabled, toggle);

// Host decodes/uploads its own image. Keep the texture alive through rendering.
auto image = Nova::TextureImage(textureRef, {1920,1080});
Nova::Image(image, {{160,90}});
Nova::ImageButton("preview", image);
```

The standalone uses an ImGui-owned RGBA atlas region for its custom raster
preview (refreshes UVs when drawing). Native host resource loading remains
the application's responsibility; PNG/JPEG decoding is not bundled.
Existing vector icon, tab, titlebar and textbox APIs remain source-compatible.

## v1.24 collections and feedback (phase four)

The **Gallery** showcase completes the original widget roadmap. All components
are opt-in and use caller-owned data.
- `ImageGallery`: selectable responsive grid, borrowed ImGui textures with
  aspect-fit and UVs, optional custom preview painter. No file decoding or
  texture ownership in the core. The sample uses original procedural artwork.
- `Pagination`: zero-based page, previous/next, nearby pages and first/last
  shortcuts when space permits, compact display on narrow layouts.
- `FloatingActionButton`: anchors to the visible bottom-right corner of its
  window or child. Draw after the content; reserve that corner from other inputs.
  Supports an optional icon and tooltip (default is a plus).
- `EditableList`: select, edit, add, remove and reorder caller-owned strings
  using a 127-byte UTF-8 draft buffer. Configure the item limit.
- `Rating`: integer zero-to-maximum rating with hover preview and optional clear.
- `Skeleton`: animated shimmer placeholders with theme reduced-motion support.
- `Scrollbar`: horizontal or vertical track with proportional thumb, drag,
  track click and focused keyboard adjustment. Caller supplies content/viewport
  extents and applies the returned offset to their scrollable content. This
  is standalone, not a global override of Dear ImGui scrollbars.

Add `src/collection.cpp` to manual source lists. No new dependencies.

## v1.23 navigation and forms (phase three)

The **Forms** showcase adds reusable C++17 components:
- `Breadcrumbs`: clickable ancestors, current item, wrapping on narrow layouts.
- `StatusBar`: a full-width status strip with neutral/success/warning/error accents.
  Draw it in normal flow or in a host-reserved footer; does not pin itself.
- `TagInput`: caller-owned UTF-8 strings and draft, add with Enter or +, remove
  by clicking a chip. Trims ASCII whitespace, rejects empty/duplicate tags
  (case-sensitive), preserves rejected text, supports a caller-set tag limit.
- `RadioButton` / `RadioGroup`: single-selection choice, using caller-owned integer.
- `DatePicker`: inline Gregorian calendar, Monday-first, range 0001–9999,
  browse months (Shift-click arrows browses years), choose a day to commit and
  close. `DaysInMonth`, `IsValidDate` and `Weekday` are independent helpers.
- `TimePicker`: two bounded 24-hour numeric steppers (hours/minutes), no
  timezone or scheduling side effects.

Add `src/forms.cpp` to manual source lists. No new dependencies.

## v1.22 interactive studio widgets (phase two)

The **Studio** showcase page demonstrates three more opt-in C++17 components:

- `Chart`: read-only line, area and grouped-bar plots, multi-series colors, optional
  sample labels, automatic/manual range, hover tooltips and returned clicked sample.
  Dense lines/areas retain bucket extrema and gaps; dense bars are sampled for drawing.
- `CommandPalette`: searchable labels, details and keywords, Up/Down selection,
  Enter/click activation and Escape dismissal. It returns an original item index;
  the caller runs the action. The showcase opens it with Ctrl+K.
- `FileDropZone`: accepts native host-provided UTF-8 paths at client coordinates
  and in-app ImGui payloads named NOVA_FILE_PATH. It does not open or read any file.
  Feed `FileDropQueue::Push(path,position)` from the host, draw the zone, then clear
  any remaining events at frame end. Native SDL2/Win32 showcase adapters are included;
  SDL2 uses the current mouse position because its drop events lack coordinates.

Add `src/workspace.cpp` to manual source lists. The standalone host adapters are
separate from the renderer-independent core. Native OS drag/drop requires platform
runtime testing.

## v1.21 structural widgets (phase one)

Five opt-in components are now available in the C++17 core, with examples on the
standalone showcase's **Structure** page:

- `SplitPanel`: caller-owned ratio, horizontal/vertical orientation, per-pane minimum sizes, draggable divider and keyboard adjustment.
- `BeginTreeNode` / `EndTreeNode` and `TreeLeaf`: nested animated, clipped branches and caller-controlled leaf selection.
- `BeginDataTable` / `EndDataTable`: sortable/resizable columns, optional striped rows and a scrolling frozen header. Read `GetDataTableSort()` and sort your own model.
- `BeginAccordionItem` / `EndAccordionItem`: sections sharing one caller-owned active index; -1 closes all.
- `StepperInt` and `StepperFloat`: editable, bounded values and repeatable increment/decrement controls. Enter commits typed values.

Node and accordion body heights are explicit logical-pixel budgets; call matching End
only when Begin returns true. All components can be used independently and follow the
current Nova theme. Add `src/structure.cpp` if listing source files manually.

### Widget roadmap

All four planned phases are implemented as of v1.24. Further platform validation and stabilization are recommended before a stable release.

## Slate experimental understated gaming theme

Use `Nova::Theme theme = Nova::SlateTheme();` followed by `Nova::ApplyTheme(theme);`.
Slate offers matte charcoal surfaces, cool blue accents, outlined circular slider
handles, softly rounded controls and discreet navigation indicators, without
ambient lighting or gradients. The showcase starts in Slate for this experiment.
All seven styles remain selectable in Appearance. Classic remains the core default.

## Ember experimental compact gaming theme

Use `Nova::Theme theme = Nova::EmberTheme();` followed by `Nova::ApplyTheme(theme);`.
Ember pairs steel-blue surfaces with coral accents, compact control spacing,
rectangular inset controls and distinctive section header strips. Its layout,
icons and interaction behavior belong to Nova UI. Ember remains selectable alongside the other styles in Appearance. Classic remains the core default.

## Mono experimental ultra-minimal theme

Use `Nova::Theme theme = Nova::MonoTheme();` followed by `Nova::ApplyTheme(theme);`.
Mono removes atmospheric effects, filled card backgrounds, glowing edges and decorative
navigation containers. A grayscale palette, slim underlined controls, generous spacing,
and a typography-led hierarchy distinguish it from the other themes.
Use `Nova::ThemeForStyle(style)` to construct any of the built-in visual styles.
Mono remains selectable in Appearance.

## Vanguard experimental gaming theme

Use `Nova::Theme theme = Nova::VanguardTheme();` followed by `Nova::ApplyTheme(theme);`.
Vanguard uses angular controls, crisp cyan selection indicators, technical edge lighting,
and dark blue graphite panels. Appearance lets you switch between all seven themes. The core library default remains Classic.

## Nebula experimental theme

Use `Nova::Theme theme = Nova::NebulaTheme();` followed by `Nova::ApplyTheme(theme);`.
Call `Nova::DrawAtmosphere(theme)` before window content if ambient lighting is desired.
Nebula combines neutral graphite surfaces, restrained lilac lighting, borderless floating
controls, pale action buttons, refined text hierarchy and compact pill navigation.
Classic and Eclipse / Orbit remain selectable from the Appearance page. Nebula remains available alongside Vanguard; the library default remains Classic.

## Eclipse / Orbit experimental theme

Opt into the midnight violet theme and floating capsule widget geometry with
`Nova::Theme theme = Nova::EclipseOrbitTheme();` and `Nova::ApplyTheme(theme);`.
`Nova::DrawAtmosphere(theme)` is an optional window-local ambient-light pass; call
it before drawing controls in a window. The unchanged default is Classic.
The extended demo offers Classic, Eclipse / Orbit, Nebula, Vanguard, Mono, Ember and Slate in Appearance.
This is a local visual experiment, not an upstream release.

## Extended component showcase (local demo)

The standalone showcase uses C++20 to expose optional modules. The reusable core remains C++17.
Three pages have been added alongside the original four: Widgets (advanced controls and indicators), Effects (interactive live drawing effects), and Tools (notifications, console, vector icons and a demo hotkey). Settings are in memory for this demo. This is a local showcase variant, not a new upstream library release.

## What's new

The core adds responsive columns, cards, searchable dropdowns, multi-select, range sliders, knobs, progress indicators and animated confirmation dialogs. Call only the controls you need. Appearance panels, consoles, notifications and advanced visual effects stay off the screen until your code requests them.

Optional headers live in `include/nova/`. Use C++20 for the complete set via `<nova/extras.hpp>`, or include individual headers.

| Header | Features |
| --- | --- |
| `elements.hpp`, `console.hpp` | Toasts, key capture, RGB accent editing and a filterable log |
| `drawing.hpp`, `effects.hpp` | Background and foreground layers, gradients, shadows and glows |
| `animation.hpp`, `timeline.hpp` | Typed tweens, keyframes, playback and looping |
| `window.hpp` | Embedded panel minimize and restore, optional shadow and smooth scrolling |
| `fonts.hpp`, `icons.hpp` | Named fonts, scoped font changes and vector icons |
| `input.hpp`, `profiles.hpp` | Shortcuts, conflict detection and named settings profiles |

For example, call this each frame between `ImGui::NewFrame()` and `ImGui::Render()`. The notification finishes even when the panel closes.

```cpp
#include <nova/extras.hpp>

void DrawSettings(bool& visible)
{
    Nova::Input::SetVisible(visible);
    if (visible)
    {
        if (ImGui::Begin("Settings", &visible))
        {
            if (ImGui::Button("Test notification"))
                Nova::Log::Info("Hello from Nova UI", true);
            Nova::Console("Events");
        }
        ImGui::End();
    }
    Nova::DrawNotifications();
}
```

You can also call `Nova::Draw::Background()` and `Nova::Draw::Foreground()` outside the visibility check. Use the UI thread for all ImGui calls. Keep one `Nova::WindowMotion` per embedded window and enable `WindowOptions::AnimateWindow` explicitly. OS window transitions remain under the control of the desktop.

Profiles use an application name and a separate Nova UI directory under LOCALAPPDATA on Windows or XDG_CONFIG_HOME (default ~/.config) on Linux. No settings are written automatically. See [the optional module tests](tests/test_extras.cpp) for a settings example.

## Quick start — Zorin OS / Ubuntu / Debian

Install build dependencies once:

```sh
sudo apt update
sudo apt install build-essential pkg-config libsdl2-dev libgl1-mesa-dev libx11-dev libxext-dev
```

Extract the source archive, open a terminal in the extracted `NovaUI` directory, and run:

```sh
sh build.sh
sh run.sh
```

The Linux executable is `build/NovaShowcase` (not a Windows EXE). The scripts use GCC by default and require SDL2 2.0.18 or newer and an OpenGL 3.2-capable driver. Override the compiler with `CXX=clang++ sh build.sh` if desired. No Wine, Proton, or Windows SDK is needed.

- SDL2 provides native windows, keyboard, mouse, clipboard, and compositor integration. The renderer is Dear ImGui's OpenGL3 backend.
- The custom title bar calls native minimize, maximize/restore, and close operations. Caption dragging and edge/corner resizing use SDL's platform hit-testing when the active video driver supports it. A native decorated frame is used automatically when hit-testing is unavailable; specify `sh run.sh --native-titlebar` to force this fallback if your compositor handles borderless windows poorly. The original controls remain visible in fallback mode.
- The OS/compositor controls native minimize and maximize animations. The same Nova startup and optional reverse-close effects from v0.2.0 are retained. Use `sh run.sh --no-animations` to start with animations disabled.
- X11/Wayland window-manager behavior (especially double-click caption maximize, maximize-state flags, snapping and native corners) depends on the SDL driver and compositor. Native X11 rounded corners are enabled by default in the Linux showcase; snap-layout behavior still depends on the compositor. Display scaling is handled separately from OpenGL framebuffer scaling. On Linux, SDL's DPI estimates may vary across displays.
- No system files or desktop settings are modified. This is a standalone native application, not a replacement for Zorin's desktop shell.

Optional CMake workflow:

```sh
sudo apt install cmake
cmake -S . -B build-cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build-cmake -j
ctest --test-dir build-cmake --output-on-failure
./build-cmake/NovaShowcase
```

Run the headless core tests with `sh test.sh`. The Linux showcase also offers a finite render smoke test:

```sh
sh run.sh --smoke-test
# Optional: use SDL's offscreen driver and Mesa software rendering on a headless machine:
SDL_VIDEODRIVER=offscreen LIBGL_ALWAYS_SOFTWARE=1 sh run.sh --smoke-test
```

The smoke test checks actual nonuniform framebuffer pixels and OpenGL errors across all nine showcase pages in both orientations, plus the host's caption drag/control/resize hit-test routing. Offscreen rendering cannot test real window-manager actions.

## Quick start — Windows

Requirements: Visual Studio 2022 / MSVC Build Tools with **Desktop development with C++** and a Windows SDK. The scripts automatically try to locate the x64 MSVC environment if you aren't already in a developer prompt.

1. Extract the ZIP.
2. Run `build.bat`.
3. Run `run.bat` or open `build\NovaShowcase.exe`.

The demo is a standalone resizable Win32 app using DirectX 11. It supports native minimize/maximize/restore/close, caption dragging, double-click maximize when enabled, and DPI changes. The startup effect fades and scales ImGui client content within the fixed-size native window, and honors the Windows client-animation preference at launch. Minimize/maximize/restore are native system commands, so Windows controls their timing and visuals. An optional custom reverse close effect is off by default. Its native window uses the Windows 11 DWM corner hint (the OS chooses the actual native corner radius). Windows 11's native maximize-button snap-layout hover menu isn't implemented by the custom control; native keyboard/drag snapping remains an OS capability. Hiding a control only hides the UI button, not native keyboard or system-menu operations.

The **General**, **Inputs**, **Appearance**, and **Title bar** pages showcase the components. General includes the global animation toggle. Appearance includes startup/close options and a Replay startup button. Appearance lets you switch between horizontal/vertical tabs and customize the radius and accent. The Title bar page lets you try every combination of the controls and optional icon / centered title.

Alternatively, with CMake:

```bat
cmake -S . -B build-cmake
cmake --build build-cmake --config Release
ctest --test-dir build-cmake -C Release --output-on-failure
```

## Use in an existing ImGui application

Add `include/` to your include paths and compile all nine C++ files in `src/` (plus your existing matching ImGui sources). Do not compile a second copy of ImGui if your project already links it. All core components operate in your current ImGui context, use ImGui's own input/layout system, and don't call Win32 or DirectX. Renderer compatibility depends on the ImGui backend you are using; Win32/DX11 and SDL2/OpenGL3 hosts are provided here. No native changes are required merely to use the widgets.

```cpp
#include "nova/nova.hpp"

Nova::Theme theme;
bool enabled = true;
float volume = 0.65f;
char name[128] = "Guest";
int selected = 0;

// Call once after ImGui::CreateContext(), outside a frame,
// or again between frames when the theme or DPI changes:
Nova::ApplyTheme(theme);

// In your normal ImGui frame:
if (ImGui::Begin("Settings"))
{
    Nova::Toggle("Enable feature", &enabled, {}, theme);

    Nova::SliderOptions slider;
    slider.Style = Nova::SliderStyle::Integrated;
    slider.Format = "%.2f";
    Nova::SliderFloat("Volume", &volume, 0.0f, 1.0f, slider, theme);

    Nova::TextBox("Username", name, sizeof(name), {}, theme);

    Nova::ButtonOptions button;
    button.Accent = true;
    if (Nova::Button("Save", button, theme))
    {
        // Save settings here.
    }
}
ImGui::End();
```

Using CMake in another project: `add_subdirectory(NovaUI)`, then link `Nova::UI`. An existing target named `imgui` can be reused. Set `NOVA_BUILD_DEMO=OFF` and `NOVA_BUILD_TESTS=OFF` if you only want the library.

## Components

### Title bar

```cpp
Nova::TitleBarConfig config;
config.Title = "My Application";
config.CenterTitle = true;
config.ShowIcon = true;
config.ShowMinimize = true;
config.ShowMaximize = false;
config.ShowClose = true;

Nova::TitleBarResult bar = Nova::TitleBar("my_caption", config, theme);
```

All three controls are independent. Visible controls pack rightward in minimize/maximize/close order. Centering uses the entire bar, with symmetric title clipping so it can't collide with controls. Height, diameter, spacing, padding, and colors are configurable. Symbols are hidden by default. Enable `ShowSymbols` or `ShowSymbolsOnHover` to display them. Omitting the call gives no custom title bar. Use `ImGuiWindowFlags_NoTitleBar` (or a full-client undecorated ImGui root window) when drawing your own bar.

The result contains a `WindowAction` and a screen-space draggable rectangle. Your platform host must implement the action and use the rectangle for dragging. In a single-viewport Win32 host with ImGui client coordinates starting at (0,0), convert screen coordinates to client coordinates for `ContainsDragPoint`. See `demo/main_win32.cpp` for the native adapter. For an ordinary movable ImGui window, handle the result yourself (e.g. closing a panel rather than the OS window). The title bar is a draw-and-input component, not an OS window manager.

`ShowIcon=true` displays a small built-in Nova mark if no texture is supplied. Assign `ApplicationIcon.Texture` to a valid ImGui texture reference to display your own icon. The caller owns textures and their lifetime.

### Buttons

```cpp
Nova::ButtonOptions o;
o.Size = ImVec2(120, 36);
o.Accent = true;
o.Enabled = true;
Nova::Button("Apply", o, theme);
```

Neutral, selected or accented surfaces, shared corner rounding, hover/press feedback, disabled state, optional texture icon and sizing.

### Toggle

```cpp
Nova::ToggleOptions o;
o.AlignRight = true;
Nova::Toggle("Automatic updates", &enabled, o, theme);
```

Pill-shaped track and round handle. Adjust width, height, label visibility, label placement and right alignment. The track always rounds to half of its height. Changes return true; the caller owns the boolean.

### Float slider

```cpp
Nova::SliderOptions o;
o.Style = Nova::SliderStyle::Classic;  // alternative: Integrated
o.Step = 0.05f;                       // 0 = continuous
o.Format = "%.2f";
o.ShowLabel = true;
o.ShowValue = true;
o.DirectInput = true;
Nova::SliderFloat("Speed", &volume, 0.0f, 1.0f, o, theme);
```

Set `theme.DefaultSliderStyle` to Classic or Integrated; individual sliders override it with their Style option. Classic: rounded track, white circular handle, external value display. Integrated: rounded container, accent fill, centered value and no visible handle. Drag/click for adjustment; Ctrl+click or keyboard navigation input to type a number. Manual input clamps to the range; step snapping is anchored to the minimum with endpoints accessible. Use finite ordered bounds and a valid printf-style floating-point format; the format controls precision (e.g. `"%.3f"`, `"%.1f%%"`). Direct entry is independent of value-display visibility. Set `Enabled=false` to disable editing. 

### Text boxes

```cpp
Nova::TextBoxOptions o;
o.Placeholder = "Search something...";
o.ClearButton = true;
Nova::TextBox("Search", name, sizeof(name), o, theme);
```

Single-line, multiline, password, numeric (decimal text filtering), read-only and disabled input; optional left/right texture icon, placeholder and clear control. Numeric mode filters characters; it is not a numeric parser or validator. Supply a writable null-terminated buffer of the specified capacity. For advanced ImGui callback-based input, call native ImGui InputText directly. The flags option is for flags not requiring callbacks.

### Inline color picker

```cpp
ImVec4 color{0.23f,0.43f,0.77f,1.f};
Nova::ColorPickerOptions picker;
picker.Alpha = true;
Nova::ColorPicker("Color",&color,picker,theme);
```

The persistent swatch expands and collapses compact RGBA fields with a height/fade animation. Drag any channel or Ctrl+click it to type a value from 0 to 255. No popup, duplicated swatches or HSV/hex inputs. Set `Alpha=false` for RGB-only editing, `Width=0` for the available width, or `Duration=0` to skip the animation. State is local to the ImGui window and ID; the color remains caller-owned. The Appearance demo and optional AccentPicker helper use this component.

### Tab navigation

```cpp
Nova::TabItem pages[] = {{"General"}, {"Appearance"}, {"Settings"}};
Nova::TabOptions o;
o.Orientation = Nova::TabOrientation::Horizontal;
o.Dock = true;
o.CenterDock = true;
o.StretchDock = true;
o.Height = 26.0f;
Nova::Tabs("navigation", pages, 3, &selected, o, theme);
```

Set `Dock = true` for a floating rounded navigation island sized to its compact tabs (Width is an optional maximum). The dock is centered in the available content region by default; set `CenterDock = false` for a left-aligned island. Set `StretchDock = true` to extend the rounded background to Width (or the available width) while retaining the compact centered tab group. Tab order remains left to right. For vertical navigation, set `StretchDock = true` with `Container = true` to extend the sidebar to the remaining content height while keeping its tabs compact and top aligned. Dock overrides MenuBar for horizontal tabs. Set `MenuBar = true` instead for a full-width horizontal navigation bar with a subtle bottom divider. Draw it immediately after your title bar, before a scrollable page child, to keep it pinned. The original rounded tab group remains available (`Dock = false`, `MenuBar = false`). Horizontal or vertical, optional container / labels / icons, equal or natural-width horizontal tabs, disabled tabs and neutral selected styling. The active page index is caller-owned. Draw the page after the tabs; for vertical layout use `ImGui::SameLine()` and a child region. For many tabs use a broader/scrollable container; NovaUI does not auto-wrap or scroll tab rows. Each widget label supports ImGui's `##unique_id` convention.

## Theme and layout

`theme.Rounding` defaults to **8 logical pixels**. Pass the same theme into widgets and use `ApplyTheme` to style stock ImGui windows/widgets consistently. The pill switch and classic slider use geometry-specific roundness. `theme.Scale` sets logical pixel scaling, while `ApplyTheme` replaces the current ImGui style and configures font DPI scaling. Do not manually pre-scale widget sizes as well. Set `theme.Animations.Enabled=false` for instant transitions. Individual durations are also configurable. The legacy `AnimationSeconds` field defaults to -1 (use individual timings); a positive value globally overrides enabled widget/panel durations, while zero disables every Nova animation. Fonts are selected by the host; the Windows demo attempts Segoe UI, the Linux demo attempts Ubuntu or DejaVu Sans, and both fall back to ImGui's default vector font.

Icon textures use Dear ImGui 1.92's `ImTextureRef`; supply the proper renderer-owned ID, plus optional UV coordinates, and keep the texture alive until rendering has completed.

## Animations (v0.2.0)

Widget animations are frame-rate independent and stored per ImGui context/window/widget ID. Default durations:

| Motion | Default |
|---|---:|
| Button hover | 120 ms |
| Button press / release | 80 ms |
| Toggle handle and color | 180 ms |
| Float slider hover | 120 ms |
| Text focus | 150 ms |
| Dock selected highlight | 220 ms |
| Tab content entrance | 150 ms |
| Window control hover / press | 120 / 80 ms |
| Startup | 300 ms |
| Optional custom close | 150 ms |

The dock draws one moving neutral background underneath the selected tab. Its position and width interpolate independently but share the same easing curve. Tab clicks and keyboard focus stay tied to actual tab geometry, not the moving background. Toggle/button/slider actions remain immediate; only their presentation interpolates.

```cpp
Nova::Theme theme;
theme.Animations.Enabled = true;
theme.Animations.ButtonHover = 0.12f;
theme.Animations.Toggle = 0.18f;
theme.Animations.DockSelection = 0.22f;
theme.Animations.DockCurve = Nova::Easing::EaseOutCubic;

// Disable only the text-field focus animation:
theme.Animations.TextFocus = 0.0f;
Nova::ApplyTheme(theme);
```

Pass the same theme to the Nova widgets. The reusable caller-owned Tween supports Linear, EaseOutCubic and EaseInOutCubic. Target changes retarget from the current displayed value instead of jumping; no platform timer or hidden background thread is used.

### Tab content fade

```cpp
Nova::Tabs("navigation", pages, 3, &selected, options, theme);
Nova::BeginTabContent("page", selected, theme);
// Draw only the selected page here.
Nova::EndTabContent();
```

Pair the scope every frame. On selection change the newly selected page fades in; this is not a crossfade with an old page. The initial page is fully visible so it can participate in the separate startup animation. Use TabContentAlpha if you need the value without a style scope.

### Startup and optional close

```cpp
Nova::PresentationAnimation entrance;
// Once, after setting up your theme and before the first rendered frame.
entrance.Start(theme);

// Each frame, after your host updates DeltaTime and submits the UI:
Nova::PresentationFrame motion = entrance.Tick(ImGui::GetIO().DeltaTime);
ImGui::Render();
Nova::ApplyPresentation(ImGui::GetDrawData(), motion);
// Render the transformed draw data with your usual ImGui backend.
```

Defaults: 300 ms, fade-in, scale from 96% to 100%, ease-out cubic. Set `theme.Animations.Startup.Enabled=false` to skip launch motion, `Fade=false` for scale only, or `InitialScale=1.0f` for fade only. `BeginClose(theme)` returns true if a configured reverse animation should run; enable `ReverseOnClose` and set `CloseDuration` first. Wait for the returned frame's Finished flag before destroying the native window. The demo handles this automatically, including Alt+F4 and minimized/occluded-window close requests.

ApplyPresentation mutates **fresh ImGui draw data once per render**: it transforms vertices and clip rectangles and modulates vertex alpha. It is a backend-independent client-content effect, not native OS-window geometry or a composited desktop fade. During the brief transform, the host must map hit testing to the transformed geometry or finish the animation when input arrives. The included Win32 host finishes startup on mouse/keyboard input. Do not apply twice to the same frame. For a custom renderer callback that paints outside ImGui draw lists, handle its presentation independently.

### Embedded panel transitions

Native windows should use their platform's system minimize/maximize/restore behavior. For a panel that lives *inside* an ImGui application use caller-owned geometry animation:

```cpp
Nova::PanelAnimation panel;
panel.Reset({ImVec2(100,100), ImVec2(400,300), 1.0f, true});
panel.TransitionTo({ImVec2(0,0), ImVec2(800,600), 1.0f, true},
                   Nova::PanelTransitionKind::Maximize, theme);

// Every frame, before ImGui::Begin():
const Nova::PanelFrame frame = panel.Tick(ImGui::GetIO().DeltaTime);
ImGui::SetNextWindowPos(frame.Position);
ImGui::SetNextWindowSize(frame.Size);
ImGui::PushStyleVar(ImGuiStyleVar_Alpha, frame.Opacity);
// ImGui::Begin / draw / ImGui::End
ImGui::PopStyleVar();
```

PanelTransitionKind supports Minimize (200 ms), Maximize (220 ms), Restore (220 ms) and Close (150 ms). The caller chooses the destination rectangle/opacity, stores restore geometry, and hides the panel once a close transition finishes. The core does not assume an in-app taskbar or manage native window lifetimes.

## Tests

`test.bat` runs headless C++ tests on Windows using MSVC. On Linux or another POSIX machine with a C++20 compiler, run `sh test.sh`. CMake registers the suite with CTest. Add `-DNOVA_BUILD_EXTRAS_TESTS=ON` to include the C++20 tests. For headless builds use `-DNOVA_BUILD_DEMO=OFF -DNOVA_BUILD_LINUX_HOST=OFF`.

The tests simulate ImGui frames and actual input events without needing a GPU or window. Tests cover title bar visibility combinations and actions, enabled/disabled controls, slider dragging/steps/direct input, text editing and clear, horizontal/vertical navigation and compact menu-bar and dock interaction, DPI-style reapplication, tween retargeting and timing, dock highlight motion, press shrink, symbol-free title controls, presentation transforms, panel transitions, page fades, and rendering the showcase's pages. Native Windows/DX11 execution needs a Windows machine, and real Linux compositor behavior needs a graphical desktop session.

## Layout

```
include/nova/nova.hpp   Public API
src/animation.cpp      Tween, page fades, startup and panel animations
src/theme.cpp          Theme and shared style
src/titlebar.cpp       Configurable circular controls
src/widgets.cpp        Button, toggle, slider, tabs
src/textbox.cpp        Text input wrapper
src/advanced.cpp       Advanced controls and indicators
src/components.cpp     Components and navigation
src/inputs.cpp         Selection and confirmation dialogs
src/layout.cpp         Responsive columns and spacing
src/detail.hpp         Private drawing/animation helpers
demo/                  Win32/DX11 host, SDL2/OpenGL3 host, and shared showcase
tests/                 Headless interaction tests
third_party/           Dear ImGui core, Win32/DX11, SDL2/OpenGL3 backends
```

Third-party Dear ImGui is MIT-licensed; its original copyright and license are in `third_party/LICENSE.txt`. The core slider interaction pattern is adapted from Dear ImGui's MIT-licensed SliderScalar. No system fonts are redistributed. SDL2 is a system dependency, not redistributed in this archive. Linux backends are from the Dear ImGui v1.92.9b tag and use its MIT license.

## Native rounded Linux windows (v0.3.1)

The optional SDL2/X11 helper is separate from the portable ImGui core. Add
`platform/linux/rounded_window.cpp` to a Linux host and link SDL2, X11 and Xext,
or set `NOVA_BUILD_LINUX_HOST=ON` and link `Nova::Linux` in CMake.

```cpp
#include <SDL.h>
#include <nova/rounded_window.hpp>

// Keep one instance per SDL window, after creating the window.
Nova::RoundedWindow corners;

// Each frame, after processing window events:
const bool maximized = SDL_GetWindowFlags(window) &
    (SDL_WINDOW_MAXIMIZED | SDL_WINDOW_FULLSCREEN);
corners.Update(window, maximized ? 0 : int(theme.Rounding * theme.Scale));
```

The helper updates the mask only when size or radius changes; zero resets the
native shape. Use it for borderless windows only, and make the outer ImGui
window square so there is no duplicate painted corner. Regular widget rounding
is unchanged. On X11 or XWayland, the X server clips the actual window.
The showcase prefers XWayland when available on a Wayland desktop unless
the SDL driver is explicitly selected. Direct Wayland and unsupported X11
servers fall back to rectangular native windows. Use `--square-corners` to opt
out, or `--native-titlebar` to request native decorations.

Core-only consumers can set both `NOVA_BUILD_DEMO=OFF` and
`NOVA_BUILD_LINUX_HOST=OFF` and need no SDL/X11 dependencies.
Windows host behavior remains unchanged.
