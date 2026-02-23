#include <cstdint>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <math.h>

namespace safe_ui {
class ConsoleRenderer {
public:
    ConsoleRenderer() {}

    void clear() {
        // ANSI clear screen
        std::printf("\x1b[2J\x1b[H");
    }

    void render_menu(const MenuItem* items, size_t count, void* base, size_t selected = SIZE_MAX) {
        clear();
        for (size_t i = 0; i < count; ++i) {
            const MenuItem& it = items[i];
            const char marker = (i == selected) ? '>' : ' ';
            if (it.kind == ItemKind::Param) {
                std::printf("%c %02zu: %s = ", marker, i, it.label);
                print_member_value(base, it.offset, it.size);
                std::printf("\n");
            } else {
                std::printf("%c %02zu: %s\n", marker, i, it.label);
            }
        }
        std::fflush(stdout);
    }

    void render_text(const char* text) {
        clear();
        std::printf("%s\n", text);
        std::fflush(stdout);
    }

    // Backwards-compatible method names expected by framework helper functions
    void draw_text(const char* text) { render_text(text); }
    void draw_line(int x1, int y1, int x2, int y2) { render_line(x1,y1,x2,y2); }
    void draw_rect(int x, int y, int w, int h) { render_rect(x,y,w,h); }
    void draw_icon(const uint8_t* bitmap, size_t w, size_t h) { draw_icon_ascii(bitmap,w,h); }

    // Draw into a small ASCII canvas and print it. Coordinates are relative to the
    // canvas origin (0,0). Canvas size is fixed for simplicity.
    void render_line(int x1, int y1, int x2, int y2) {
        const int W = 40, H = 12;
        char buf[H][W+1];
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) buf[y][x] = ' ';
            buf[y][W] = '\0';
        }

        // Bresenham's line algorithm
        int dx = std::abs(x2 - x1), sx = x1 < x2 ? 1 : -1;
        int dy = -std::abs(y2 - y1), sy = y1 < y2 ? 1 : -1;
        int err = dx + dy, e2;
        int cx = x1, cy = y1;
        while (true) {
            if (cx >= 0 && cx < W && cy >= 0 && cy < H) buf[cy][cx] = '*';
            if (cx == x2 && cy == y2) break;
            e2 = 2 * err;
            if (e2 >= dy) { err += dy; cx += sx; }
            if (e2 <= dx) { err += dx; cy += sy; }
        }

        clear();
        for (int y = 0; y < H; ++y) std::printf("%s\n", buf[y]);
        std::fflush(stdout);
    }

    void render_rect(int x, int y, int w, int h) {
        const int W = 40, H = 12;
        char buf[H][W+1];
        for (int yy = 0; yy < H; ++yy) {
            for (int xx = 0; xx < W; ++xx) buf[yy][xx] = ' ';
            buf[yy][W] = '\0';
        }

        int x0 = x, y0 = y, x1 = x + w - 1, y1 = y + h - 1;
        // Draw horizontal
        for (int xx = x0; xx <= x1; ++xx) {
            if (xx >= 0 && xx < W) {
                if (y0 >= 0 && y0 < H) buf[y0][xx] = '-';
                if (y1 >= 0 && y1 < H) buf[y1][xx] = '-';
            }
        }
        // Draw vertical
        for (int yy = y0; yy <= y1; ++yy) {
            if (yy >= 0 && yy < H) {
                if (x0 >= 0 && x0 < W) buf[yy][x0] = '|';
                if (x1 >= 0 && x1 < W) buf[yy][x1] = '|';
            }
        }
        // Corners
        if (x0 >= 0 && x0 < W && y0 >= 0 && y0 < H) buf[y0][x0] = '+';
        if (x1 >= 0 && x1 < W && y0 >= 0 && y0 < H) buf[y0][x1] = '+';
        if (x0 >= 0 && x0 < W && y1 >= 0 && y1 < H) buf[y1][x0] = '+';
        if (x1 >= 0 && x1 < W && y1 >= 0 && y1 < H) buf[y1][x1] = '+';

        clear();
        for (int yy = 0; yy < H; ++yy) std::printf("%s\n", buf[yy]);
        std::fflush(stdout);
    }

    void draw_icon_ascii(const uint8_t* bitmap, size_t w, size_t h) {
        clear();
        for (size_t yy = 0; yy < h; ++yy) {
            for (size_t xx = 0; xx < w; ++xx) {
                size_t idx = yy * w + xx;
                uint8_t b = bitmap ? bitmap[idx] : 0;
                std::putchar(b ? '#' : '.');
            }
            std::putchar('\n');
        }
        std::fflush(stdout);
    }

private:
    static void print_member_value(void* base, size_t offset, size_t size) {
        uint8_t* ptr = reinterpret_cast<uint8_t*>(base) + offset;
        if (size == sizeof(uint8_t)) {
            uint8_t v = *reinterpret_cast<uint8_t*>(ptr);
            std::printf("%u", static_cast<unsigned>(v));
            return;
        }
        if (size == sizeof(uint16_t)) {
            uint16_t v;
            std::memcpy(&v, ptr, sizeof(v));
            std::printf("%u", static_cast<unsigned>(v));
            return;
        }
        if (size == sizeof(uint32_t)) {
            uint32_t v;
            std::memcpy(&v, ptr, sizeof(v));
            std::printf("%u", static_cast<unsigned>(v));
            return;
        }
        if (size == sizeof(bool)) {
            bool b = *reinterpret_cast<bool*>(ptr);
            std::printf("%s", b ? "true" : "false");
            return;
        }
        // fallback: print hex bytes
        std::printf("0x");
        for (size_t i = 0; i < size; ++i) {
            std::printf("%02x", ptr[i]);
        }
    }
};

// Renderer-specific viewport height for console output
inline size_t get_viewport_height(ConsoleRenderer& /*r*/) {
    return 12;
}

} // namespace safe_ui