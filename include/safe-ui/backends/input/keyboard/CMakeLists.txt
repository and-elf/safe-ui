project(KeyboardRenderer CXX)

# Header-only backend: expose as INTERFACE library so no linker language is required
add_library(KeyboardInput INTERFACE)
target_include_directories(KeyboardInput INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})