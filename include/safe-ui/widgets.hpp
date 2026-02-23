#pragma once
#include <cstddef>
#include <cstdint>
#include <safe-ui/renderer.hpp>
#include <safe-ui/events.hpp>
#include <safe-ui/event_sink.hpp>

namespace safe_ui {

// Simple renderer-independent widget primitives.
// Widgets are lightweight PODs with `render(Renderer&) const` and
// `on_event(void*, event::EventType)` free functions where appropriate.
namespace widget {

struct Label {
    int x = 0;
    int y = 0;
    const char* text = "";

    constexpr Label() = default;
    constexpr Label(int x_, int y_, const char* t) : x(x_), y(y_), text(t) {}

    template<typename Renderer>
    void render(Renderer& r) const {
        // renderer is expected to implement draw_text
        // Most simple backends ignore x/y; more advanced renderers can honor them.
        draw_text(r, text);
    }
};

struct Line {
    int x1 = 0, y1 = 0, x2 = 0, y2 = 0;

    template<typename Renderer>
    void render(Renderer& r) const {
        draw_line(r, x1, y1, x2, y2);
    }
};

struct Rect {
    int x = 0, y = 0, w = 0, h = 0;

    constexpr Rect() = default;
    constexpr Rect(int x_, int y_, int w_, int h_) : x(x_), y(y_), w(w_), h(h_) {}

    template<typename Renderer>
    void render(Renderer& r) const {
        draw_rect(r, x, y, w, h);
    }
};

struct Icon {
    const uint8_t* bitmap = nullptr;
    size_t w = 0, h = 0;

    template<typename Renderer>
    void render(Renderer& r) const {
        draw_icon(r, bitmap, w, h);
    }
};

// Button: holds label, bounds, and a simple callback. Focused state is a UI
// concern but we include a `focused` flag to allow renderers to show focus.
struct Button {
    int x = 0, y = 0, w = 0, h = 0;
    const char* label = "";
    const event::EventType on_click_event = event::EventType::None; // Event to post on click
    bool focused = false;

    constexpr Button() = default;
    constexpr Button(int x_, int y_, int w_, int h_, const char* lbl, event::EventType ev)
        : x(x_), y(y_), w(w_), h(h_), label(lbl), on_click_event(ev), focused(false) {}

    template<typename Renderer>
    void render(Renderer& r) const {
        // Draw button frame then label.
        draw_rect(r, x, y, w, h);
        draw_text(r, label);
        if (focused) {
            // Indicate focus; some renderers might choose a different API.
            // Draw an inner highlight rectangle if space permits.
            if (w > 2 && h > 2) draw_rect(r, x+1, y+1, w-2, h-2);
        }
    }

    // Handle input events. Accept triggers the callback; Back/Cancel ignored here.
    void handle_event(event::EventType ev) const {
        if (ev == event::EventType::Accept) {
            post_event(on_click_event);
        }
    }
};

struct OKButton : Button {
    OKButton(int x, int y, int w, int h) : Button(x, y, w, h, "OK", event::EventType::Accept) {}
};

struct BackButton : Button {
    BackButton(int x, int y, int w, int h) : Button(x, y, w, h, "Back", event::EventType::Back) { }
};

// Free helper functions for using widgets with the type-erased Layer.
template<typename Renderer>
inline void render_widget(const Label& w, Renderer& r) { w.render(r); }
template<typename Renderer>
inline void render_widget(const Line& w, Renderer& r) { w.render(r); }
template<typename Renderer>
inline void render_widget(const Rect& w, Renderer& r) { w.render(r); }
template<typename Renderer>
inline void render_widget(const Icon& w, Renderer& r) { w.render(r); }
template<typename Renderer>
inline void render_widget(const Button& w, Renderer& r) { w.render(r); }

} // namespace widget

} // namespace safe_ui
