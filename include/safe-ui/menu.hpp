#pragma once
#include <safe-ui/safe_ui.hpp>

// Simple DSL macro to declare a static MenuItem array from a list of MenuItem
// expressions. Use like:
//   UI_MENU(main_menu,
//     submenu("Settings"),
//     param("Brightness", &Config::brightness, ParamRange{0,100,5})
//   );

#define UI_MENU(name, ...) \
    static const ::safe_ui::MenuItem name[] = { __VA_ARGS__ }; \
    static constexpr size_t name##_count = sizeof(name) / sizeof(name[0]);
