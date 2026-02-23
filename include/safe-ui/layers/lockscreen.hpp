#pragma once
#include <cstdio>
#include <safe-ui/layer.hpp>

namespace safe_ui {

// LockScreen: shows system info (time, warnings, errors). The layer holds a small
// provider pointer that the embedding system can use to supply status text.
struct LockScreen {
    // If non-null, this provider will be called to fill a status string.
    // Signature: void (*)(void* provider_ctx, char* out, size_t len)
    void (*fill_status)(void* provider_ctx, char* out, size_t len) = nullptr;
    void* provider_ctx = nullptr;

    template<typename Renderer>
    void render(Renderer& r) const {
        char buf[256] = {0};
        if (fill_status) {
            fill_status(provider_ctx, buf, sizeof(buf));
        } else {
            std::snprintf(buf, sizeof(buf), "Locked\n---");
        }
        r.render_text(buf);
    }
};

inline void lockscreen_on_event(void* ctx, event::EventType ev) {
    // LockScreen is typically passive; respond to Accept as an unlock request by
    // generating an application-specific callback (not implemented here).
    (void)ctx; (void)ev;
}

} // namespace safe_ui
