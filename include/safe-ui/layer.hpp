#pragma once
#include <safe-ui/events.hpp>

namespace safe_ui {

// Lightweight, type-erased Layer description.
// No virtuals, no heap — runtime holds an array of these.
struct Layer {
    void* ctx = nullptr;
    void (*on_event)(void* ctx, event::EventType ev) = nullptr;
    void (*render)(void* ctx, void* renderer) = nullptr; // renderer is passed opaquely
    void (*on_enter)(void* ctx) = nullptr;
    void (*on_exit)(void* ctx) = nullptr;
};

// Trampoline used to call a typed LayerType::render(Renderer&)
template<typename LayerType, typename Renderer>
inline void render_trampoline(void* ctx, void* renderer) {
    LayerType* lt = static_cast<LayerType*>(ctx);
    Renderer* r = static_cast<Renderer*>(renderer);
    lt->render(*r);
}

// Create a Layer instance for a typed layer that implements:
//   void on_event(void* ctx, event::EventType ev);
//   template<typename Renderer> void render(Renderer& r);
template<typename LayerType, typename Renderer>
inline Layer make_layer(LayerType* ctx,
                        void (*on_event)(void* ctx, event::EventType) = nullptr,
                        void (*on_enter)(void* ctx) = nullptr,
                        void (*on_exit)(void* ctx) = nullptr)
{
    Layer l;
    l.ctx = ctx;
    l.on_event = on_event;
    l.render = &render_trampoline<LayerType, Renderer>;
    l.on_enter = on_enter;
    l.on_exit = on_exit;
    return l;
}

} // namespace safe_ui
