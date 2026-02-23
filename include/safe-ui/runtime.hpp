#pragma once
#include <array>
#include <safe-ui/safe_ui.hpp>
#include <safe-ui/layer.hpp>
#include <safe-ui/event_sink.hpp>

namespace safe_ui {

// Runtime: main entry point for the application. Manages the main loop, input and rendering.
template<typename Renderer, typename Input, typename Nvm, typename Config, size_t MaxLayers = 5>
class Runtime {
public:
    Runtime(Renderer& renderer, Input& input, Nvm& nvm, Config& config)
        : renderer_(renderer), input_(input), nvm_(nvm), config_(config), layer_count_(0) {}

    // Constructor that registers event sink handlers so views can post events and request layer pushes.
    Runtime(Renderer& renderer, Input& input, Nvm& nvm, Config& config, int /*register_handlers*/)
        : renderer_(renderer), input_(input), nvm_(nvm), config_(config), layer_count_(0) {
        set_push_layer_handler(&Runtime::push_layer_trampoline, this);
        set_post_event_handler(&Runtime::post_event_trampoline, this);
    }

    // Push a layer on top of the stack (calls on_enter if present)
    void push(const Layer& layer) {
        if (layer_count_ < MaxLayers) {
            layers_[layer_count_] = layer;
            if (layers_[layer_count_].on_enter) layers_[layer_count_].on_enter(layers_[layer_count_].ctx);
            ++layer_count_;
        }
    }

    // Pop the top layer (calls on_exit if present)
    void pop() {
        if (layer_count_ == 0) return;
        --layer_count_;
        if (layers_[layer_count_].on_exit) layers_[layer_count_].on_exit(layers_[layer_count_].ctx);
    }

    void run() {
        bool running = true;
        if (layer_count_ == 0) {
            running = false; // No layers to run
        }
        while (running) {
            // Prefer posted events first (from post_event); otherwise poll input
            auto ev = pop_event();
            if (ev == event::EventType::None) ev = input_.poll();

            using namespace event;
            if (EventType::Quit == ev) {
                running = false;
                break;
            }

            if (layer_count_ == 0) continue;
            auto &top = layers_[layer_count_ - 1];
            if (EventType::None != ev && top.on_event) {
                top.on_event(top.ctx, ev);
            }

            // Render topmost layer if present
            if (top.render) top.render(top.ctx, &renderer_);
        }
    }

    // Handle posted events forwarded from views via set_post_event_handler
    void handle_posted_event(event::EventType ev) {
        using namespace event;
        if (ev == EventType::SaveRequest) {
            // attempt to save config via NVM if supported
            nvm_.save(config_);
        }
    }

    static void post_event_trampoline(void* ctx, event::EventType ev) {
        Runtime* self = static_cast<Runtime*>(ctx);
        if (self) self->handle_posted_event(ev);
    }

    static void push_layer_trampoline(void* ctx, const Layer& l) {
        Runtime* self = static_cast<Runtime*>(ctx);
        if (self) self->push(l);
    }

private:
    Renderer& renderer_;
    Input& input_;
    Nvm& nvm_;
    Config& config_;
    std::array<Layer, MaxLayers> layers_{}; // Stack of active layers
    size_t layer_count_;
};

} // namespace safe_ui