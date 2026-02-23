# safe-ui

A small, layered, pluggable, event-based, statically-allocated settings / UI framework for safety-critical embedded systems (C++11).

This project targets tiny graphical displays (e.g. 128×64) with simple inputs (buttons, rotary encoders). It uses templates and compile-time configuration to avoid dynamic allocation, virtual calls, and RTTI.

**Goals and Constraints**

- Deterministic, static memory usage (no heap allocation at runtime).
- No virtual interfaces — pluggable modules are provided via templates.
- Simple, testable event model: `Increase`, `Decrease`, `Accept`, `Back`, etc.
- Small renderer targets (text, simple glyphs, underline/box indicators).
- Safety-focused: minimal runtime complexity, easy to audit.

Core Concepts

- `Runtime<Input, Renderer, Nvm>`: polls input, dispatches events, runs `LayerManager` and modules.
- `Layer`: a statically allocated UI layer (menu, confirmation, standby, etc.). Layers are stacked and receive events from `Runtime`.
- `LayerManager`: manages focus, stacking, and event routing between layers.
- `SettingsView` / `ParamView`: views representing a single configuration parameter generated from a C++ struct description.
- Events: lightweight POD enums/structs (e.g. `Event::Increase`, `Event::Decrease`, `Event::Accept`, `Event::Back`, plus framework-specific like `ConfigurationRequest`).
- Pluggable modules: `Input`, `Renderer`, `Nvm` (non-volatile storage) provided via templates to `Runtime` to avoid virtual dispatch.

Example configuration struct and DSL

```cpp
struct Config {
    uint8_t brightness;
    uint16_t timeout;
    bool logging;
};

inline Config config{};
```

A DSL-like menu declaration (compile-time, templates) — concise and expressive:

```cpp
// Using the new static-array DSL helper
UI_MENU(main_menu,
    submenu("Settings"),
    param("Brightness", &Config::brightness, ParamRange{0, 100, 5}),
    param("Timeout",    &Config::timeout,    ParamRange{0, 5000, 100}),
    submenu("System"),
    param("Logging", &Config::logging)
);
```

How the `ParamView` accesses the underlying value

Internally the framework can be given a pointer to the base config instance and compute a typed pointer to the member offset. Example pattern:

```cpp
void* base = &config; // points to Config instance
// item.param.offset is computed at compile-time or stored as a byte offset
auto* value_ptr = reinterpret_cast<uint8_t*>(base) + item.param.offset;
// cast again to the member type when reading/writing
```

Design notes: prefer computing member offsets at compile-time (e.g. using `offsetof`) and storing typed accessors where possible. The framework will provide safe typed wrappers for read/write.

Runtime sketch

```cpp
template<typename Input, typename Renderer, typename Nvm>
struct Runtime {
    Input input;
    Renderer renderer;
    LayerManager layers;
    Nvm nvm;

    void poll() {
        auto ev = input.poll();          // non-blocking
        layers.dispatch(ev);             // route to focused layer
        renderer.render(layers);         // repaint as needed
    }
};
```

Event flow example

- `ParamView` receives `Increase`/`Decrease` events and updates a local candidate value.
- When the user `Accept`s, `ParamView` emits `ConfigurationRequest{member_offset, new_value}`.
- The `Runtime` (or `LayerManager`) may push a confirmation `Layer` on top.
- If confirmed, `ParamView` writes to the `Config` instance (and asks `Nvm` to persist).

Styling and Focus

A small `Style` config struct is passed to the framework at compile or link time:

```cpp
struct Style {
    enum Indicator { Underline, Box, Arrow } indicator;
    bool show_cursor;
    // fonts, paddings, color indices, etc.
};
```

The framework uses the `Style` to draw focus (underline, box, arrow). Focus is handled automatically by the `LayerManager` — only the focused item receives input-related events.

API sketches (suggested)

- `auto menu(title, items...)` — build a `Menu` node.
- `auto submenu(title, items...)` — build a nested `Menu` node.
- `auto param(label, &T::member, ParamRange opt)` — create a `ParamView` node; `ParamRange` optional for numeric types.
- `Runtime<Input, Renderer, Nvm>::poll()` — called from main loop.
- `Nvm` should implement `save(const void* data, size_t size)` / `load(void* dst, size_t size)` or similar — templated into `Runtime`.

Minimal integration example (stubs)

```cpp
struct StubInput { Event poll() { return Event::None; } };
struct StubRenderer { void render(const LayerManager&) {} };
struct StubNvm { bool save(const void*, size_t){ return true; } };

int main() {
    Runtime<StubInput, StubRenderer, StubNvm> rt;
    rt.layers.push(main_menu);
    while (true) {
        rt.poll(); // run every main loop tick
    }
}
```

Safety-critical considerations

- Avoid exceptions: compile with exceptions disabled if required by project policies.
- Avoid dynamic allocation: all layers, views, and menus should be allocated statically (static arrays, fixed-size pools, or compile-time containers).
- Determinism: keep event handling and rendering bounded and predictable.
- Concurrency: if input is produced from ISRs, ensure event queueing is lock-free or interrupt-safe.
- Auditability: small header-only modules and simple POD events make formal review simpler.

Testing and verification

- Unit-test ParamView logic (value range handling, increment steps, wrap/clamp behavior).
- Integration test: fake `Input` that emits sequences and verify the expected sequence of `Nvm` calls and final `Config` state.
- Use static analysis tools to ensure no undefined behavior from pointer arithmetic and casting.

Next steps / Roadmap

- Implement compile-time DSL builder that produces static tables of menu items and offsets.
- Implement reference `Renderer` for common small displays (monochrome framebuffer, basic fonts).
- Provide `Input` adapters for typical encoder/button hardware with debouncing.
- Add example NVM backends (emulated memory, flash, EEPROM) and safe persist/callback patterns.

Widgets: renderer-independent UI primitives
-----------------------------------------

This framework now includes a small, renderer-independent widget library located in `include/safe-ui/widgets.hpp`.
Widgets are header-only POD types with a `render(Renderer&)` method and simple event handling conventions. Because
everything is templated and uses the lightweight renderer helpers (`include/safe-ui/renderer.hpp`), widgets work with
any renderer that implements the minimal drawing primitives (`draw_text`, `draw_line`, `draw_rect`, `draw_icon`, `draw_bmp`).

ParamView
---------

`ParamView` is a renderer-independent view for editing a single parameter. It uses the widget primitives
(`Label`, `Rect`, `Button`) to present a consistent layout: a label, a value area, and `OK` / `Back`
controls. The view reads/writes the underlying configuration member using the framework's `read_member` /
`write_member` helpers and supports numeric ranges (`ParamRange`) and boolean toggles. Renderers simply
implement the minimal draw primitives and are responsible for mapping the logical coordinates used by
`ParamView` into pixels/characters appropriate for the display.

Conceptual usage:

```cpp
safe_ui::ParamView pv;
pv.begin_edit(&config, offsetof(Config, brightness), sizeof(config.brightness), ParamRange{0,100,5}, "Brightness");
pv.on_commit = [](void*) { nvm.save(&config, sizeof(config)); };

// In the runtime loop:
pv.on_event(ev);   // route input events to the view
pv.render(console_renderer);
```

Provided widgets
- `Label` — simple text label.
- `Line` — drawable line segment.
- `Rect` — rectangle outline.
- `Icon` — small bitmap icon (monochrome).
- `Button` — label + rectangular bounds + an `Accept` event; includes a `focused` flag for view focus.

Usage example (conceptual)

```cpp
// ConsoleRenderer implements the minimal draw_* API and can be used directly.
ConsoleRenderer cr;
safe_ui::Label l{0,0,"Hello"};
safe_ui::Button b{0,2,12,3,"OK", safe_ui::event::EventType::Accept};

// Render using the concrete renderer
l.render(cr);
b.render(cr);

// Event dispatch: when a button is focused and `Accept` arrives
b.handle_event(safe_ui::event::EventType::Accept);
```

Notes
- Widgets are intentionally minimal and renderer-agnostic; richer layout, text wrapping, and hit-testing
    can be built on top of these primitives.


License

