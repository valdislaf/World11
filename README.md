# World11

English · [Русский](README.ru.md)

Explore the underwater world from **Horizon Gates** as a standalone C++17 application. Swim through the reef arch, follow a shoal or dive to the sponge colony. All eight runtime assets and the shared engine code are included.

![Reef arch and seagrass in World 11](docs/world11-reef.jpg)

## Controls

| Input | Action |
| --- | --- |
| Mouse | Look around |
| `W` / `S` | Swim along the viewing direction / backwards |
| `A` / `D` | Move left / right |
| `Space` / `C` | Ascend / descend |
| Left `Shift` | Hold to move faster |
| `F1` | Toggle the speed and coordinates display |
| `Esc` | Quit |

## Where to swim

The ocean opens by default (`--world 11`). Use the local **X, Z** coordinates on the `Cam(local)` line. Y is height.

- **Blacktip reef shark (0, −37).** Eight seconds into the simulation, the shark crosses the entry view at Y = 2.25 m. It returns about every 55 seconds.
- **Reef arch (−16, −64).** Approach along the left side near (−20, −56) to see the seagrass part. Two schools of 24 juvenile jacks patrol the entrance and the arch. Come within four metres to see them scatter, then back away to watch them regroup.
- **Bubble seep (−35, −62).** Follow the bubbles up toward the waves. Look back down to see moving sunlight patterns on the sand.
- **Sponge colony (34, −82).** Look for butterflyfish among the tube sponges near the seabed.
- **Return portal (0, −20).** Swim through to World 6. Its portal at (0, −30) takes you back to the ocean. Start with `--world 6` to visit the hub directly.

## Gallery

![Blacktip reef shark](docs/blacktip.jpg)

Each comparison shows the earlier scene on the left and the feature when introduced on the right.

| Reef arch | Sun shafts, caustics and plankton |
| --- | --- |
| ![Reef arch](docs/reef-arch-comparison.jpg) | ![Underwater sunlight](docs/sunlight-comparison.jpg) |
| **Fish schools** | **Seagrass meadows** |
| ![Fish schools](docs/shoals-comparison.jpg) | ![Seagrass](docs/seagrass-comparison.jpg) |

## Build and run

Use **CMake 3.22+**, a C++17 compiler, GLFW 3 and an OpenGL 3.3 Core driver. Start each block in the repository root. Choose one toolchain and keep its build directory separate. The executable retains the name `horizongates_cpp` for compatibility with the review tools. Run it from its own directory so it can find `datasets/`.

### Ubuntu / Debian

```sh
sudo apt-get update
sudo apt-get install cmake ninja-build g++ libglfw3-dev libgl1-mesa-dev
cmake -S . -B build-linux -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build-linux --parallel
ctest --test-dir build-linux --output-on-failure
(cd build-linux && ./horizongates_cpp)
```

### Windows · Visual Studio 2022

In Visual Studio Installer select **Desktop development with C++**, including MSVC v143 x64/x86, a Windows 10 or 11 SDK and C++ CMake tools. In PowerShell set `VCPKG_ROOT` to your bootstrapped vcpkg directory. Replace the example path below.

```powershell
$env:VCPKG_ROOT = 'C:\vcpkg'
& "$env:VCPKG_ROOT/vcpkg.exe" install glfw3:x64-windows
cmake -S . -B build-vs -G "Visual Studio 17 2022" -A x64 -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" -DBUILD_TESTING=ON
cmake --build build-vs --config Release --parallel
ctest --test-dir build-vs -C Release --output-on-failure
Push-Location build-vs/Release
try { .\horizongates_cpp.exe } finally { Pop-Location }
```

### Windows · MSYS2 UCRT64 / MinGW-w64

Run in the **UCRT64** shell. Keep the compiler, headers and runtime libraries in the same environment. After a full update, reopen UCRT64 and repeat the update if prompted.

```bash
pacman -Syu
pacman -S --needed mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,glfw}
cmake -S . -B build-ucrt -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build-ucrt --parallel
ctest --test-dir build-ucrt --output-on-failure
(cd build-ucrt && ./horizongates_cpp.exe)
```

## Tests and scene captures

CTest runs six CPU tests covering decor and meadow generation, coral geometry, fish trajectories, shoal behaviour, reef fish and shark geometry, the shark patrol and tube sponges. The optional `world11_scene_probe` target requires `BUILD_TESTING=ON` and an OpenGL context. Build it explicitly to capture eleven BMP views and `timings.csv` and check the waves, seabed, arch and portal round trip.

For Linux use the commands below. In UCRT64 substitute `build-ucrt` for `build-linux`.

```sh
cmake --build build-linux --target world11_scene_probe --parallel
mkdir -p build-linux/probe
(cd build-linux && ./world11_scene_probe probe)
```

On headless Linux install `xvfb xauth libgl1-mesa-dri` and run `(cd build-linux && xvfb-run -a ./world11_scene_probe probe)` instead of the last command. Software rendering timings do not predict hardware GPU performance.

For Visual Studio use PowerShell.

```powershell
cmake --build build-vs --config Release --target world11_scene_probe --parallel
New-Item -ItemType Directory -Force build-vs/Release/probe | Out-Null
Push-Location build-vs/Release
try { .\world11_scene_probe.exe probe } finally { Pop-Location }
```

## Code map

| Area | Starting point |
| --- | --- |
| Startup and world registration | [main.cpp](cpp/main.cpp), [WorldCatalog.cpp](cpp/world/WorldCatalog.cpp) |
| Portals, collisions and reef landmarks | [CppWorldGl33.cpp](cpp/world/CppWorldGl33.cpp), [World11Landmarks.hpp](cpp/world/World11Landmarks.hpp) |
| Shadow passes, water refraction, sun shafts and 4,096 plankton particles | [Gl33WorldRenderer.cpp](cpp/render/gl33/Gl33WorldRenderer.cpp), [Gl33Renderer.cpp](cpp/render/gl33/Gl33Renderer.cpp), [World11Sunlight.hpp](cpp/render/gl33/World11Sunlight.hpp) |
| Seeded decor, procedural corals and levels of detail | [World11DecorGenerator.cpp](cpp/world/World11DecorGenerator.cpp), [World11CoralGeometry.cpp](cpp/render/gl33/World11CoralGeometry.cpp), [decor renderer](cpp/render/gl33/Gl33World11DecorRenderer.cpp) |
| Schooling, body geometry and articulated tails | [World11Shoals.cpp](cpp/world/World11Shoals.cpp), [fish renderer](cpp/render/gl33/Gl33World11FishRenderer.cpp) |

See the [project map](docs/PROJECT_MAP.md) and [World 11 internals in Russian](docs/WORLD11.md).

## Editing textures

The eight [runtime resources](datasets/README.md) are tracked in Git. Use Python 3 to edit them. Unpack, edit the PNGs under `assets/`, then repack. On Windows use `py -3` if needed.

```sh
python3 scripts/assets.py unpack
# Edit PNGs in assets/
python3 scripts/assets.py pack
```

## Contributing and license

Read [CONTRIBUTING.md](CONTRIBUTING.md) and [AGENTS.md](AGENTS.md). Start with an issue, work in a fork and submit a pull request with test results. Include reproducible before/after captures for rendering changes. The repository owner decides when to merge.

[MIT license](LICENSE). The bundled stb headers retain their own license notices.
