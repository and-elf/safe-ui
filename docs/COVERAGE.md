Code coverage (gcovr)

This project can generate code-coverage reports using gcov/gcovr (GCC/Clang toolchain).

CLI (recommended)

1. Install gcovr (Python):

```bash
pip install gcovr
```

2. Configure CMake with coverage enabled and build:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON
cmake --build build -- -j
```

3. Run the coverage target (this runs tests and generates `coverage.html` in the build dir):

```bash
cmake --build build --target coverage
# or from the build dir:
# ctest --output-on-failure && gcovr -r .. --html --html-details -o coverage.html
```

4. Open `build/coverage.html` in your browser.

Notes

- Coverage instrumentation uses `--coverage` and disables optimizations (`-O0`) to get accurate results.
- This approach works with GCC and Clang; MSVC is not supported for gcov/gcovr coverage.
- If `gcovr` is not found, the `coverage` target will warn but still exist; install `gcovr` to generate the report.
 
Important note about clean builds

- When toggling `-DENABLE_COVERAGE` you must perform a clean build so all sources are recompiled with the coverage flags. E.g. remove the `build/` directory and re-run CMake, or run from the build directory:

```bash
# remove previous build artifacts
rm -rf build
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON
cmake --build build
```

VS Code integration

Two simple approaches:

- Use the CMake Tools extension and set configure args to enable coverage:

  1. Open Command Palette → `CMake: Configure` and add `-DENABLE_COVERAGE=ON`, or add to your workspace settings:

  ```json
  {
    "cmake.configureArgs": ["-DENABLE_COVERAGE=ON"]
  }
  ```

  2. Build the project (`CMake: Build`) and run the `coverage` target (`CMake: Run Target` → `coverage`).

- Use a VS Code task / terminal to run the same CLI commands above and open `build/coverage.html` after generation.

Troubleshooting

- Ensure `gcovr` is on your PATH (run `gcovr --version`).
- For accurate coverage, prefer a Debug build with optimizations off.
- If coverage output is unexpectedly low, check that tests exercise the code paths and that sources were compiled with the coverage flags.
