project(NativeNvm CXX)

# Header-only backend: expose as INTERFACE library so no linker language is required
add_library(NativeNvm INTERFACE)
target_include_directories(NativeNvm INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})