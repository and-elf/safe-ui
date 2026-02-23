#pragma once
#include <safe-ui/events.hpp>
#include <safe-ui/layer.hpp>

namespace safe_ui {

// Simple single-producer event sink for in-process event notifications.
// Designed to be minimal and deterministic (no allocations).

using PushLayerFn = void(*)(void* ctx, const Layer& l);
using PostEventFn = void(*)(void* ctx, event::EventType ev);

namespace {
    static event::EventType _event_queue[2] = {event::EventType::None, event::EventType::None};
    static PushLayerFn _push_layer_handler = nullptr;
    static void* _push_layer_ctx = nullptr;
    static PostEventFn _post_event_handler = nullptr;
    static void* _post_event_ctx = nullptr;
}

inline void set_push_layer_handler(PushLayerFn fn, void* ctx) {
    _push_layer_handler = fn;
    _push_layer_ctx = ctx;
}

inline void set_post_event_handler(PostEventFn fn, void* ctx) {
    _post_event_handler = fn;
    _post_event_ctx = ctx;
}

inline void push_layer(const Layer& l) {
    if (_push_layer_handler) _push_layer_handler(_push_layer_ctx, l);
}

inline void post_event(event::EventType ev) {
    // enqueue for consumers that poll, and also notify a handler if registered
    if (_event_queue[0] == event::EventType::None) {
        _event_queue[0] = ev;
    } else if (_event_queue[1] == event::EventType::None) {
        _event_queue[1] = ev;
    }
    if (_post_event_handler) _post_event_handler(_post_event_ctx, ev);
}

inline event::EventType pop_event() {
    event::EventType ev = _event_queue[0];
    _event_queue[0] = _event_queue[1];
    _event_queue[1] = event::EventType::None;
    return ev;
}

} // namespace safe_ui
