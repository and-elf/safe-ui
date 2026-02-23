#pragma once
#include <cstddef>

namespace safe_ui {

// Minimal renderer helper functions. Renderers provided to the framework
// should implement these methods (no virtuals required):
//   void draw_text(const char* text);
//   void draw_line(int x1,int y1,int x2,int y2);
//   void draw_rect(int x,int y,int w,int h);
//   void draw_icon(const uint8_t* bitmap, size_t w, size_t h);
//   void draw_bmp(const void* data, size_t size);

// Convenience free functions that simply forward to the renderer's methods.
template<typename Renderer>
inline void draw_text(Renderer& r, const char* text) {
    r.draw_text(text);
}

template<typename Renderer>
inline void draw_line(Renderer& r, int x1, int y1, int x2, int y2) {
    r.draw_line(x1,y1,x2,y2);
}

template<typename Renderer>
inline void draw_rect(Renderer& r, int x, int y, int w, int h) {
    r.draw_rect(x,y,w,h);
}

template<typename Renderer>
inline void draw_icon(Renderer& r, const uint8_t* bitmap, size_t w, size_t h) {
    r.draw_icon(bitmap, w, h);
}

template<typename Renderer>
inline void draw_bmp(Renderer& r, const void* data, size_t size) {
    r.draw_bmp(data, size);
}

// Query viewport height; renderers may provide their own overloads or methods.
template<typename Renderer>
inline size_t get_viewport_height(Renderer& /*r*/) {
    return 6; // default visible rows
}

} // namespace safe_ui
