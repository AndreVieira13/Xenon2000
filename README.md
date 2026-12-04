# 2D Game Engine & Xenon 2000 Clone

Common Project 1 for **Advanced Game Programming Topics (ATGP)** and **Computer Graphics (CG)** — 2026/27.

## Project Structure

The repository is split into two independent CMake targets so the engine can be reused for any 2D game (e.g., a 2D platformer). The engine owns `main()` (`engine/src/EntryPoint.cpp`) and calls each game via the `engine::Game` interface (`engine/include/engine/Game.h`):

```text
.
├── CMakeLists.txt           # Root CMake setup (C++20, vcpkg find_package, warnings, ASan)
├── CMakePresets.json        # Presets wired to $env{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake
├── vcpkg.json               # vcpkg manifest (sdl3, box2d, glm, glad[gl-api-33])
├── .gitignore
├── .github/workflows/build.yml
├── engine/                  # Target 1: 'Engine' static library (game-agnostic)
│   ├── CMakeLists.txt
│   ├── include/engine/      # Public headers (zero SDL3/OpenGL/Box2D/GLM includes)
│   ├── src/                 # Private implementation (EntryPoint.cpp, SDL3, OpenGL 3.3 Core, Box2D, GLM)
│   └── shaders/             # GLSL vertex & fragment shaders (sprite.vert, sprite.frag)
└── game/                    # Target 2: 'Xenon2000' executable (links only Engine)
    ├── CMakeLists.txt
    ├── src/                 # XenonGame.cpp, XenonLevel, actors (no main())
    └── assets/graphics/     # Xenon 2000 BMP sprite sheets and parallax backgrounds
```

## Building from a Clean Clone

### Prerequisites
- CMake 3.25+
- C++20 compiler (Visual Studio 2022+ on Windows, Xcode on macOS, or GCC/Clang on Linux)
- [vcpkg](https://github.com/microsoft/vcpkg) with the `VCPKG_ROOT` environment variable set to your vcpkg directory:
  ```powershell
  # Windows (PowerShell - one-time setup)
  cd C:\
  git clone https://github.com/microsoft/vcpkg.git
  .\vcpkg\bootstrap-vcpkg.bat
  setx VCPKG_ROOT "C:\vcpkg"        # then reopen your terminal / Visual Studio
  ```
  ```bash
  # macOS / Linux (one-time setup; install cmake, pkg-config, autoconf, automake, libtool first)
  cd ~ && git clone https://github.com/microsoft/vcpkg.git && ./vcpkg/bootstrap-vcpkg.sh
  echo 'export VCPKG_ROOT="$HOME/vcpkg"' >> ~/.zshrc   # ~/.bashrc on Linux
  ```

### Clone, Configure & Build (using CMake Presets)
vcpkg automatically reads `vcpkg.json` and installs `sdl3`, `box2d`, `glm`, and `glad` (`gl-api-33`) during configure:

```bash
# Clone the repository
git clone https://github.com/AndreVieira13/Xenon2000.git
cd Xenon2000

# Default build (Visual Studio on Windows, Make/Ninja on Linux/macOS)
cmake --preset default
cmake --build --preset debug

# Release build
cmake --build --preset release

# Xcode project (macOS)
cmake --preset xcode
open build-xcode/EngineProject.xcodeproj
```

*(In Visual Studio, you can also use **File → Open → Folder…**, select `Xenon2000.exe` as the startup item, and press **F5**. `POST_BUILD` automatically copies `assets/` and `shaders/` next to the executable.)*

### Run
`ResourceManager` resolves relative `shaders/` and `assets/` paths against the executable's folder (`SDL_GetBasePath()`), so the game can be launched from any working directory:

```bash
# Windows (multi-config generator):
./build/game/Debug/Xenon2000.exe

# Linux / single-config generator:
./build/game/Xenon2000
```

### Memory Checking
- **MSVC Debug CRT (Windows Debug builds)**: automatically enabled in `EntryPoint.cpp` and prints any leaked heap blocks on exit.
- **AddressSanitizer (all platforms)**:
  ```bash
  cmake --preset asan
  cmake --build --preset asan
  ./build-asan/game/Debug/Xenon2000.exe
  ```

## Controls
- **Move**: Arrow keys, `WASD`, or Gamepad D-Pad / Left Analog Stick
- **Fire**: `Space`, Xbox `A`, or PlayStation `Cross (X)`
- **Quit**: `Esc`
