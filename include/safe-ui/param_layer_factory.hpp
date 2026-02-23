#pragma once
#include <safe-ui/param_view.hpp>
#include <safe-ui/layer.hpp>

namespace safe_ui {

// Factory that creates a Layer wrapping a ParamView from a small static pool.
// Uses function-local static storage to avoid dynamic allocation while keeping
// a header-only implementation compatible with C++11.
template<typename Renderer, size_t PoolSize = 4>
inline Layer make_param_layer(void* base_config,
                              const MenuItem& item)
{
    // Simple static pool
    static ParamView pool[PoolSize];
    static bool used[PoolSize] = {false};

    // find free slot
    size_t idx = PoolSize;
    for (size_t i = 0; i < PoolSize; ++i) {
        if (!used[i]) { idx = i; break; }
    }
    if (idx == PoolSize) return Layer{}; // no free slot: return empty layer

    ParamView& pv = pool[idx];
    used[idx] = true;

    pv.begin_edit(base_config, item.offset, item.size, item.range, item.label);

    // on_event trampoline
    auto param_on_event = [](void* ctx, event::EventType ev) {
        ParamView* p = static_cast<ParamView*>(ctx);
        p->on_event(ev);
    };

    // on_exit trampoline to free the pool slot
    auto on_exit = [](void* ctx) {
        ParamView* p = static_cast<ParamView*>(ctx);
        // compute index in pool
        ParamView* base = &pool[0];
        size_t idx = static_cast<size_t>(p - base);
        if (idx < PoolSize) used[idx] = false;
    };

    // Note: captureless function pointers are required; create wrappers with static linkage
    // We'll create small static functions that forward to the lambdas above by storing them in the pv context.

    // Store the trampolines in the ParamView instance via its on_commit/on_cancel fields temporarily.
    // Instead, provide plain function pointers with the expected signatures below.

    // Plain function pointers
    auto plain_on_event = +[](void* ctx, event::EventType ev) {
        static_cast<ParamView*>(ctx)->on_event(ev);
    };

    auto plain_on_exit = +[](void* ctx) {
        ParamView* p = static_cast<ParamView*>(ctx);
        ParamView* base = &pool[0];
        size_t idx = static_cast<size_t>(p - base);
        if (idx < PoolSize) used[idx] = false;
    };

    Layer l = make_layer<ParamView, Renderer>(&pv, plain_on_event, nullptr, plain_on_exit);
    return l;
}

} // namespace safe_ui
