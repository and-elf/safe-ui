#pragma once
#include <safe-ui/safe_ui.hpp>
#include <safe-ui/layer.hpp>
#include <safe-ui/param_layer_factory.hpp>
#include <safe-ui/event_sink.hpp>

namespace safe_ui {

// Simple MenuView templated on Renderer so it can create parameter layers
// using the same Renderer type.
template<typename Renderer>
struct MenuView {
    const MenuItem* items = nullptr;
    size_t count = 0;
    size_t selected = 0;
    void* base = nullptr; // pointer to config instance for param views
    size_t viewport_start = 0;
    size_t viewport_height = 6;

    // Scroll viewport
    void on_event(event::EventType ev) {
        using namespace event;
        if (ev == EventType::Increase) {
            if (selected + 1 < count) {
                ++selected;
                if (selected >= viewport_start + this->viewport_height) viewport_start = selected - this->viewport_height + 1;
            }
        } else if (ev == EventType::Decrease) {
            if (selected > 0) {
                --selected;
                if (selected < viewport_start) viewport_start = selected;
            }
        } else if (ev == EventType::Accept) {
            if (count == 0) return;
            const MenuItem& it = items[selected];
            if (it.kind == ItemKind::Param) {
                Layer l = make_param_layer<Renderer>(base, it);
                if (l.ctx) {
                    // request runtime to push the new layer
                    push_layer(l);
                }
            }
        }
    }

    template<typename R>
    void render(R& r) const {
        // Ask renderer for viewport height
        size_t visible = get_viewport_height(r);
        size_t start = viewport_start;
        if (start >= count) start = 0;
        if (start + visible > count) visible = (count - start);
        // Call renderer with selected index relative to window
        r.render_menu(items + start, visible, base, (selected >= start) ? (selected - start) : SIZE_MAX);
    }
};

// Factory to create a Layer wrapping a MenuView from a static slot.
template<typename Renderer>
    inline Layer make_menu_layer(const MenuItem* items, size_t count, void* base, size_t viewport_height = 6) {
    static MenuView<Renderer> mv;
    mv.items = items;
    mv.count = count;
    mv.selected = 0;
    mv.base = base;
    mv.viewport_start = 0;
        mv.viewport_height = viewport_height;

    auto on_event = +[](void* ctx, event::EventType ev) {
        static_cast<MenuView<Renderer>*>(ctx)->on_event(ev);
    };

    auto on_exit = [](void* ctx) {
        // noop
        (void)ctx;
    };

    return make_layer<MenuView<Renderer>, Renderer>(&mv, on_event, nullptr, on_exit);
}

} // namespace safe_ui
