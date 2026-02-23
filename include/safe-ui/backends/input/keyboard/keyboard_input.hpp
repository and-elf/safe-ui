#ifndef SAFE_UI_KEYBOARD_INPUT_HPP
#define SAFE_UI_KEYBOARD_INPUT_HPP

#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/select.h>
#include <safe-ui/events.hpp>

namespace safe_ui {

// KeyboardInput: non-blocking, simple key -> Event mapper.
// Usage: call poll() each tick. If stdin is not a tty, poll() will always return Event::None.
class KeyboardInput {
public:
    KeyboardInput() : enabled_(false) {
        if (!isatty(STDIN_FILENO)) return;
        if (tcgetattr(STDIN_FILENO, &orig_) == -1) return;
        struct termios t = orig_;
        t.c_lflag &= ~(ICANON | ECHO);
        t.c_cc[VMIN] = 0;
        t.c_cc[VTIME] = 0;
        if (tcsetattr(STDIN_FILENO, TCSANOW, &t) == -1) return;
        int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
        fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
        enabled_ = true;
    }

    ~KeyboardInput() {
        if (!enabled_) return;
        fcntl(STDIN_FILENO, F_SETFL, fcntl(STDIN_FILENO, F_GETFL, 0) & ~O_NONBLOCK);
        tcsetattr(STDIN_FILENO, TCSANOW, &orig_);
    }

    event::EventType poll() {
        using namespace event;
        if (!enabled_) return EventType::None;
        fd_set rfds;
        FD_ZERO(&rfds);
        FD_SET(STDIN_FILENO, &rfds);
        struct timeval tv{0, 0};
        int rv = select(STDIN_FILENO+1, &rfds, NULL, NULL, &tv);
        if (rv <= 0) return EventType::None;
        char c = 0;
        ssize_t r = ::read(STDIN_FILENO, &c, 1);
        if (r <= 0) return EventType::None;
        switch (c) {
            case '+': case 'k': case 'K': case 'w': case 'W': return EventType::Increase;
            case '-': case 'j': case 'J': case 's': case 'S': return EventType::Decrease;
            case '\n': case 'd': case 'D': case ' ': return EventType::Accept;
            case 'b': case 'B': case 'a': case 'A': return EventType::Back;
            case 'q': case 'Q': return EventType::Quit;
            default: return EventType::None;
        }
    }

private:
    bool enabled_;
    struct termios orig_;
};

} // namespace safe_ui

#endif // SAFE_UI_KEYBOARD_INPUT_HPP
