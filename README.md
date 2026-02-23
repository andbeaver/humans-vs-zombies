Assignment4 — Humans vs Zombies Simulation
=========================================

Short description
-----------------
This is a simple C++ console simulation of humans and zombies interacting on a 2D grid. Humans move and reproduce, zombies move, eat humans, breed (convert humans), and can starve back into humans. The main simulation parameters are defined in `include/GameSpecs.h`.

Project layout
--------------
- `src/` — C++ implementation files (.cpp)
  - `main.cpp`, `City.cpp`, `Organism.cpp`, `Human.cpp`, `Zombie.cpp`
- `include/` — public headers (.h)
  - `City.h`, `Organism.h`, `Human.h`, `Zombie.h`, `GameSpecs.h`
- `CMakeLists.txt` — top-level CMake configuration

Why the layout
--------------
Headers live in `include/` so they can be added to the include path cleanly. Sources live in `src/` and are collected by CMake. This keeps the repository organized and easy to use from IDEs and build systems.

Prerequisites
-------------
- C++ compiler that supports C++20 (MSVC, clang, or GCC)
- CMake (the project `CMakeLists.txt` currently requests `cmake_minimum_required(VERSION 4.0)`). Make sure your CMake installation is compatible with the project's minimum.
- Ninja (optional) or Visual Studio / other generator of your choice

Build (PowerShell, Windows)
---------------------------
Open PowerShell in the repository root (`C:\School\C++\Assignment4`) and run:

```powershell
# (optional) remove previous build directory to avoid stale cache
Remove-Item -Recurse -Force .\cmake-build-debug

# Generate build files with Ninja (recommended)
cmake -S . -B cmake-build-debug -G "Ninja" -DCMAKE_BUILD_TYPE=Debug

# Build
cmake --build cmake-build-debug --config Debug

# Run the built executable
.\cmake-build-debug\Assignment4.exe
```

Alternative (Visual Studio generator):

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
# Run the exe produced under build/ (path depends on generator)
```

Notes
-----
- If CMake is not found in your PATH you'll see an error like "The term 'cmake' is not recognized" — install CMake and add it to PATH or use your IDE (CLion, Visual Studio) which provides a bundled CMake.
- If you get missing header errors after moving files, ensure the `target_include_directories` in `CMakeLists.txt` points to the correct `include/` directory (we set it to `${CMAKE_SOURCE_DIR}/include`).
- If you see stale path or missing source errors, delete the build folder (`cmake-build-debug` or `build`) and re-run CMake generation as shown above.

Configuration
-------------
Core simulation parameters live in `include/GameSpecs.h` (grid size, start counts, breed/starve thresholds, colors, number of iterations, interval between steps). Edit those constants to change the simulation behavior.

Adding a new source
-------------------
1. Add `.h` to `include/` and `.cpp` to `src/`.
2. Re-run CMake generation (remove or reuse the build directory) — the `CMakeLists.txt` currently uses `file(GLOB "${CMAKE_SOURCE_DIR}/src/*.cpp")` to collect sources automatically.

Troubleshooting
---------------
- "CMake not found": install CMake and add to PATH, or use an IDE that bundles CMake.
- Build errors referencing old file locations: delete `cmake-build-debug` and regenerate.
- Windows console color issues: colors use Win32 console APIs (no-op on other platforms).

License / Attribution
---------------------
This project is a small teaching/example simulation; add your preferred license if you plan to publish.

Contact / Next steps
--------------------
If you'd like, I can:
- Convert `CMakeLists.txt` to explicitly list sources (instead of GLOB),
- Add a `.gitignore` to ignore `cmake-build-debug` and other build artifacts,
- Add a tiny PowerShell `build.ps1` wrapper to automate generation and build.

Enjoy exploring the simulation!

