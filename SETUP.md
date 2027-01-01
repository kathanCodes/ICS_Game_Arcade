# Setup and running

## Prerequisites

| Requirement | Version | Notes |
|-------------|---------|-------|
| C++ compiler | C++17 (GCC 9+, Clang 10+, MSVC 2019+) | |
| CMake | 3.22+ | `pip install cmake` also works |
| SQLite 3 | 3.24+ (for UPSERT) | `libsqlite3-dev`, or built into the macOS SDK |
| SFML | 3.0 | Optional to install: CMake downloads and builds SFML 3.0.2 if it is missing |

### Linux

```bash
# Ubuntu 25.04+ / Debian 13+: SFML 3 is packaged
sudo apt install build-essential cmake libsfml-dev libsqlite3-dev fonts-dejavu-core

# Ubuntu 24.04 and older ship SFML 2.6, so let CMake fetch SFML 3. That needs:
sudo apt install build-essential cmake git libsqlite3-dev libx11-dev libxrandr-dev libxcursor-dev \
  libxi-dev libudev-dev libgl1-mesa-dev libegl1-mesa-dev libfreetype-dev fonts-dejavu-core
```

### macOS

```bash
xcode-select --install
brew install cmake sfml      # Homebrew's sfml is 3.x; SQLite comes with the SDK
```

### Windows

Install Visual Studio 2022 (with "Desktop development with C++") and [vcpkg](https://vcpkg.io), then:

```powershell
vcpkg install sfml sqlite3
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=<vcpkg-root>/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Release
```

## Build and run

```bash
make                 # = cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j
make test            # ctest: unit tests and menu smoke tests
make run             # ./build/arcade
make core            # rules and tests only, no SFML needed (build-core/)
```

Or with CMake directly:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
./build/arcade
```

| CMake option | Default | Meaning |
|--------------|---------|---------|
| `ARCADE_BUILD_UI` | `ON` | Build the SFML executable `arcade` |
| `ARCADE_BUILD_TESTS` | `ON` | Build `arcade_tests` and register the CTest tests |
| `ARCADE_FETCH_SFML` | `ON` | Download SFML 3.0.2 if `find_package(SFML 3)` fails |

## Using the arcade

```text
arcade [--db PATH] [--screenshot DIR] [--version] [--help]
```

- Choose a game from the console menu (1–3), or 4 to exit.
- **Controls:** arrow keys or WASD. Esc (or closing the window) returns to the menu. The score is saved either way.
- **High scores** are stored in `highscores.db` in the current directory, or wherever `--db` points. Delete the file to reset them.
- **Fonts (2048):** the first file found is used: `$ARCADE_FONT`, `./arial.ttf`, then DejaVu Sans, Liberation Sans or Ubuntu on Linux, and Arial on macOS or Windows. If none is found, the game still runs, without tile numbers.
- `--screenshot DIR` renders one frame of each game to PNG files without opening a window. On a headless machine, run it as `xvfb-run -a ./build/arcade --screenshot DIR`.

## Troubleshooting

| Symptom | Fix |
|---------|-----|
| `SFML 3 not found: fetching…`, then X11/udev/GL errors | Install the development packages listed for Ubuntu 24.04 above, or install SFML 3 itself |
| `Could NOT find SQLite3` | `sudo apt install libsqlite3-dev` (Linux) or `vcpkg install sqlite3` (Windows) |
| Compile errors in SFML headers about `VideoMode` or `pollEvent` | An SFML 2 installation was found first. Remove it, or point `SFML_DIR` at SFML 3 |
| 2048 tiles show no numbers | No font found: `export ARCADE_FONT=/path/to/font.ttf` |
| `cannot open score database` | The `--db` directory doesn't exist or isn't writable |
