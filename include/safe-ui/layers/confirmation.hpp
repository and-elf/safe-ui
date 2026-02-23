#pragma once
#include <cstdio>
#include <safe-ui/layer.hpp>

namespace safe_ui {

// Confirmation layer: simple title + label + OK/Back callbacks.
struct Confirmation {
    const char* title = nullptr;
    const char* label = nullptr;
    void (*ok_cb)(void* ctx) = nullptr;
    void* ok_ctx = nullptr;
    void (*back_cb)(void* ctx) = nullptr;
    void* back_ctx = nullptr;

    template<typename Renderer>
    void render(Renderer& r) const {
        // Small, generic render that prints title and label using renderer's `render_text`.
        // Renderer is expected to implement `void render_text(const char*)` (see ConsoleRenderer).
        char buf[256];
        if (title && label) {
            std::snprintf(buf, sizeof(buf), "%s\n%s", title, label);
        } else if (title) {
            std::snprintf(buf, sizeof(buf), "%s", title);
        } else if (label) {
            std::snprintf(buf, sizeof(buf), "%s", label);
        } else {
            std::snprintf(buf, sizeof(buf), "(confirm)");
        }
        r.render_text(buf);
    }
};

inline void confirmation_on_event(void* ctx, event::EventType ev) {
    Confirmation* c = static_cast<Confirmation*>(ctx);
    using namespace event;
    if (ev == EventType::Accept) {
        if (c->ok_cb) c->ok_cb(c->ok_ctx);
    } else if (ev == EventType::Back) {
        if (c->back_cb) c->back_cb(c->back_ctx);
    }
}

} // namespace safe_ui
