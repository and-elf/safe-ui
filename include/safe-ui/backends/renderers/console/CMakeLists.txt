project(ConsoleRenderer CXX)

# Header-only backend: expose as INTERFACE library so no linker language is required
add_library(ConsoleRenderer INTERFACE)
target_include_directories(ConsoleRenderer INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})