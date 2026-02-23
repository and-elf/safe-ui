cmake_minimum_required(VERSION 3.14)
project(safe_ui CXX)

enable_testing()
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Option to enable coverage instrumentation and reporting via gcovr
option(ENABLE_COVERAGE "Enable coverage instrumentation and gcovr reporting" OFF)
if(ENABLE_COVERAGE)
  if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
  endif()
  if(MSVC)
    message(WARNING "Code coverage with gcov/gcovr is not supported on MSVC.")
  else()
    message(STATUS "Enabling coverage instrumentation (gcov/gcovr)")
    # Add coverage compile and link flags for GCC/Clang
    add_compile_options(--coverage -O0 -g)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --coverage")
    set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} --coverage")
  endif()
  find_program(GCOVR_EXECUTABLE gcovr)
  if(NOT GCOVR_EXECUTABLE)
    message(WARNING "gcovr not found; the 'coverage' target will require gcovr to be installed.")
  endif()
endif()

# Adopt recommended compiler flags inspired by cpp-best-practices (cmake_template)
# Create an INTERFACE target so warnings/options propagate to consumers.
set(CMAKE_CXX_EXTENSIONS OFF)
add_library(project_warnings INTERFACE)

target_compile_features(project_warnings INTERFACE cxx_std_11)

# MSVC warning level and stricter mode
target_compile_options(project_warnings INTERFACE
  $<$<CXX_COMPILER_ID:MSVC>:/W4;/permissive->
)

# Common GCC/Clang warning flags (try to be reasonably strict)
target_compile_options(project_warnings INTERFACE
  $<$<OR:$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>>:
    -Wall;-Wextra;-Wpedantic;-Wshadow;-Wold-style-cast;-Wnon-virtual-dtor;-Wcast-align;
    -Wformat=2;-Wdouble-promotion;-Wlogical-op;-Wnull-dereference;-Wduplicated-cond;
    -Wunreachable-code;-Wuseless-cast;-Wconversion;-Wsign-conversion
  >
)

# Optionally treat warnings as errors (on by default)
option(WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
if(WARNINGS_AS_ERRORS)
  target_compile_options(project_warnings INTERFACE
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/WX>
  )
endif()

find_package(GTest QUIET)
if(NOT GTest_FOUND)
  include(FetchContent)
  FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG release-1.12.1
  )
  # For Windows: prevent overriding the parent project's compiler/linker settings
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)
else()
  message(STATUS "Found system GTest")
endif()

option(BUILD_CONSOLE_RENDERER "Build console renderer" ON)
option(BUILD_KEYBOARD_INPUT "Build keyboard input" ON)
option(BUILD_NATIVE_NVM_BACKEND "Build native NVM backend" ON)
option(BUILD_EXAMPLES "Build safe-ui examples" ON)

set(MAIN_PROJECT_DIR ${CMAKE_SOURCE_DIR})

add_subdirectory(include/safe-ui)

add_library(safe_ui INTERFACE)
target_include_directories(safe_ui INTERFACE
  ${CMAKE_SOURCE_DIR}/include
  ${CMAKE_SOURCE_DIR}/src/include
)
target_link_libraries(safe_ui INTERFACE project_warnings
  $<$<BOOL:${BUILD_CONSOLE_RENDERER}>:ConsoleRenderer>
  $<$<BOOL:${BUILD_KEYBOARD_INPUT}>:KeyboardInput>
  $<$<BOOL:${BUILD_NATIVE_NVM_BACKEND}>:NativeNvm>
)

# Backwards-compatible target name used by examples (`safe-ui` with a dash)
add_library("safe-ui" INTERFACE)
target_link_libraries("safe-ui" INTERFACE safe_ui)

enable_testing()
add_subdirectory(tests)

if(BUILD_EXAMPLES)
  add_subdirectory(examples)
endif()

if(ENABLE_COVERAGE)
  find_program(GCOVR_EXECUTABLE gcovr)
  add_custom_target(coverage
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
    COMMAND ${GCOVR_EXECUTABLE} -r ${CMAKE_SOURCE_DIR} --html --html-details -o ${CMAKE_BINARY_DIR}/coverage.html
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Run tests and generate coverage report (coverage.html)"
  )
  # Ensure the tests are built when requesting the coverage target
  add_dependencies(coverage safe_ui_tests)
endif()
