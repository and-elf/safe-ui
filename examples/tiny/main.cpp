#include <cstdio>
#include <cstdlib>
#include <safe-ui/safe_ui.hpp>
#include <safe-ui/backends/renderers/console/ConsoleRenderer.hpp>
#include <safe-ui/backends/input/keyboard/keyboard_input.hpp>
#include <safe-ui/backends/nvm/native/NativeNvm.hpp>
#include <safe-ui/param_view.hpp>
#include <safe-ui/menu_layer_factory.hpp>
#include <safe-ui/runtime.hpp>
#include <sstream>

using namespace safe_ui;


int main() {
    // Config instance (global/static in many embedded setups)
    struct Config { uint8_t brightness; uint16_t timeout; bool logging; } config{50, 1000, false};

    // Build a static flat menu array using the DSL helpers (MenuItem PODs)
    static const MenuItem items[] = {
        menu("Settings"),
        param("Brightness", &Config::brightness, ParamRange{0,100,5}),
        param("Timeout", &Config::timeout, ParamRange{0,5000,100}),
        menu("System"),
        param("Logging", &Config::logging)
    };

    ConsoleRenderer renderer;
    KeyboardInput input;
    std::stringstream nvm_file; // In-memory "file" for demo; replace with fstream for real file I/O
    NativeNvm<Config> nvm(nvm_file);

    // Create runtime and register handlers (use the ctor that registers handlers)
    Runtime<ConsoleRenderer, KeyboardInput, NativeNvm<Config>, Config> rt(renderer, input, nvm, config, 0);

    // Create menu layer from static items and push
    rt.push(make_menu_layer<ConsoleRenderer>(items, sizeof(items)/sizeof(items[0]), &config));

    // Run: press + / - to change, a/Enter to accept, b to back, q to quit.
    std::printf("Starting demo. Keys: + - a(accept) b(back) q(quit)\n");
    rt.run();

    return 0;
}
