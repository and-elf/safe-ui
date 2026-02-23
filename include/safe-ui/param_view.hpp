#pragma once
#include <cstring>
#include <string>
#include <safe-ui/safe_ui.hpp>
#include <safe-ui/widgets.hpp>
#include <safe-ui/events.hpp>
#include <safe-ui/event_sink.hpp>

namespace safe_ui {

// ParamView: renderer-independent view for editing a single parameter described
// by an offset/size and optional ParamRange. Uses widgets (Label, Button, Rect)
// to draw a consistent layout; renderers decide how to map coordinates to pixels.
struct ParamView {
    void* base = nullptr;      // pointer to config instance
    size_t offset = 0;         // byte offset of member
    size_t size = 0;           // size of member in bytes
    ParamRange range;          // numeric range (optional)
    const char* label = "";  // label to show

    // Internal candidate value stored as int64 for numeric types; bool uses candidate_bool.
    int64_t candidate = 0;
    bool candidate_bool = false;

    // Initialize from base member value.
    void begin_edit(void* base_ptr, size_t member_offset, size_t member_size, ParamRange r = ParamRange(), const char* lbl = "") {
        base = base_ptr; offset = member_offset; size = member_size; range = r; label = lbl;
        if (size == sizeof(bool)) {
            candidate_bool = read_member<bool>(base, offset);
        } else if (size == sizeof(uint8_t)) {
            candidate = static_cast<int64_t>(read_member<uint8_t>(base, offset));
        } else if (size == sizeof(uint16_t)) {
            candidate = static_cast<int64_t>(read_member<uint16_t>(base, offset));
        } else if (size == sizeof(uint32_t)) {
            candidate = static_cast<int64_t>(read_member<uint32_t>(base, offset));
        } else if (size == sizeof(uint64_t)) {
            candidate = static_cast<int64_t>(read_member<uint64_t>(base, offset));
        } else {
            // fallback: zero
            candidate = 0;
        }
    }

    // Handle input events (increase/decrease/accept/back)
    void on_event(event::EventType ev) {
        using namespace event;
        if (size == sizeof(bool)) {
            if (ev == EventType::Increase || ev == EventType::Accept) candidate_bool = !candidate_bool;
            return;
        }

        int64_t step = (range.step != 0) ? range.step : 1;
        if (ev == EventType::Increase) {
            candidate += step;
            if (range.max && candidate > range.max) candidate = range.max;
        } else if (ev == EventType::Decrease) {
            candidate -= step;
            if (range.min && candidate < range.min) candidate = range.min;
        }
    }

    // Render using widget primitives. Layout is logical coordinates; renderers may
    // map/scale them to actual pixels.
    template<typename Renderer>
    void render(Renderer& r) const {
        using namespace widget;
        // Logical layout constants (renderer may choose how to map them):
        // label at (1,1), value at (1,3), controls at y=6
        Label lbl{1,1,label};
        lbl.render(r);

        char valbuf[64] = {0};
        if (size == sizeof(bool)) {
            std::snprintf(valbuf, sizeof(valbuf), "%s", candidate_bool ? "true" : "false");
        } else {
            std::snprintf(valbuf, sizeof(valbuf), "%lld", static_cast<long long>(candidate));
        }
        Label val{1,3,valbuf};
        val.render(r);

        // Draw a surrounding rect for the value area.
        Rect box{0,2,20,3};
        box.render(r);

        // OK and Back buttons
        OKButton ok{1,6,6,1};
        BackButton back{9,6,8,1};
        ok.render(r);
        back.render(r);
    }
};

} // namespace safe_ui
