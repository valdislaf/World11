# World11

[English](README.md) · Русский

**World11** — самостоятельная версия подводного мира из **Horizon Gates** на C++17. Проплывите под рифовой аркой, проследуйте за косяком рыб или спуститесь к колонии губок. В репозитории есть код движка и все восемь ресурсов для запуска.

![Рифовая арка и подводный луг в мире 11](docs/world11-reef.jpg)

## Управление

| Клавиша | Действие |
| --- | --- |
| Мышь | Осмотреться |
| `W` / `S` | Плыть по направлению взгляда / назад |
| `A` / `D` | Сместиться влево / вправо |
| `Пробел` / `C` | Подняться / опуститься |
| Левый `Shift` | Удерживать для ускорения |
| `F1` | Показать или скрыть скорость и координаты |
| `Esc` | Выйти |

## Куда плыть

При запуске открывается океан (`--world 11`). Ориентируйтесь по локальным координатам **X, Z** в строке `Cam(local)`. Ось Y задаёт высоту.

- **Чернопёрая рифовая акула (0, −37).** Через 8 секунд после начала симуляции акула проплывает перед входом на высоте Y = 2,25 м. Она возвращается примерно каждые 55 секунд.
- **Рифовая арка (−16, −64).** На подходе слева, около (−20, −56), опуститесь ко дну, чтобы увидеть, как трава расступается. У входа и арки плавают два косяка по 24 молодых каранкса. Подплывите ближе чем на четыре метра, затем отступите и посмотрите, как рыбы снова собираются.
- **Источник пузырьков (−35, −62).** Поднимитесь вслед за пузырьками к поверхности и посмотрите вниз на движущиеся световые узоры на песке.
- **Колония губок (34, −82).** Ищите рыб-бабочек среди трубчатых губок у дна.
- **Обратный портал (0, −20).** Проплывите через него в мир 6. Там портал в точке (0, −30) ведёт обратно в океан. Для запуска сразу в мире 6 укажите `--world 6`.

## Галерея

![Чернопёрая рифовая акула](docs/blacktip.jpg)

В каждой паре слева показана сцена до изменения, справа — сразу после его внедрения.

| Рифовая арка | Лучи света, каустика и планктон |
| --- | --- |
| ![Рифовая арка](docs/reef-arch-comparison.jpg) | ![Освещение](docs/sunlight-comparison.jpg) |
| **Косяки рыб** | **Подводные луга** |
| ![Косяки рыб](docs/shoals-comparison.jpg) | ![Морская трава](docs/seagrass-comparison.jpg) |

## Сборка и запуск

Понадобятся **CMake 3.22 или новее**, компилятор C++17, GLFW 3 и драйвер OpenGL 3.3 Core. Выполняйте каждый блок из корня репозитория. Выберите один вариант сборки и используйте для него отдельный каталог. Для совместимости с проверочными скриптами сохранено имя `horizongates_cpp`. Запускайте программу из каталога исполняемого файла, чтобы она нашла `datasets/`.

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

В Visual Studio Installer выберите **Разработка классических приложений на C++**. Проверьте наличие MSVC v143 для x64/x86, Windows 10 или 11 SDK и инструментов CMake для C++. В PowerShell задайте `VCPKG_ROOT` для каталога с подготовленным `vcpkg.exe`. Замените путь в примере.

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

Откройте терминал **UCRT64**. Используйте компилятор, заголовки и библиотеки времени выполнения из одного окружения. Если обновление потребует закрыть терминал, снова откройте UCRT64 и повторите обновление.

```bash
pacman -Syu
pacman -S --needed mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,glfw}
cmake -S . -B build-ucrt -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build-ucrt --parallel
ctest --test-dir build-ucrt --output-on-failure
(cd build-ucrt && ./horizongates_cpp.exe)
```

## Тесты и снимки сцены

CTest запускает шесть тестов без графического контекста. Они проверяют генерацию декора и лугов, геометрию кораллов, траектории рыб, поведение косяков, сетки рыбы-бабочки и акулы, маршрут акулы и трубчатые губки. Отдельная цель `world11_scene_probe` требует `BUILD_TESTING=ON` и контекста OpenGL. Она сохраняет одиннадцать снимков BMP и `timings.csv`, проверяет волны, дно, арку и переходы через порталы в обе стороны.

Команды для Linux приведены ниже. В UCRT64 замените `build-linux` на `build-ucrt`.

```sh
cmake --build build-linux --target world11_scene_probe --parallel
mkdir -p build-linux/probe
(cd build-linux && ./world11_scene_probe probe)
```

На Linux без дисплея установите `xvfb xauth libgl1-mesa-dri` и замените последнюю команду на `(cd build-linux && xvfb-run -a ./world11_scene_probe probe)`. Время программного рендеринга не позволяет оценить скорость на видеокарте.

Для Visual Studio используйте PowerShell.

```powershell
cmake --build build-vs --config Release --target world11_scene_probe --parallel
New-Item -ItemType Directory -Force build-vs/Release/probe | Out-Null
Push-Location build-vs/Release
try { .\world11_scene_probe.exe probe } finally { Pop-Location }
```

## Структура проекта

| Подсистема | Где смотреть |
| --- | --- |
| Запуск и регистрация миров | [main.cpp](cpp/main.cpp), [WorldCatalog.cpp](cpp/world/WorldCatalog.cpp) |
| Порталы, столкновения и ориентиры | [CppWorldGl33.cpp](cpp/world/CppWorldGl33.cpp), [World11Landmarks.hpp](cpp/world/World11Landmarks.hpp) |
| Тени, преломление воды, солнечные лучи и 4096 частиц планктона | [Gl33WorldRenderer.cpp](cpp/render/gl33/Gl33WorldRenderer.cpp), [Gl33Renderer.cpp](cpp/render/gl33/Gl33Renderer.cpp), [World11Sunlight.hpp](cpp/render/gl33/World11Sunlight.hpp) |
| Размещение декора, процедурные кораллы и уровни детализации | [World11DecorGenerator.cpp](cpp/world/World11DecorGenerator.cpp), [World11CoralGeometry.cpp](cpp/render/gl33/World11CoralGeometry.cpp), [рендерер декора](cpp/render/gl33/Gl33World11DecorRenderer.cpp) |
| Косяки, геометрия рыб и анимация хвоста | [World11Shoals.cpp](cpp/world/World11Shoals.cpp), [рендерер рыб](cpp/render/gl33/Gl33World11FishRenderer.cpp) |

Подробнее — в [карте проекта](docs/PROJECT_MAP.md) и [описании мира 11](docs/WORLD11.md).

## Редактирование текстур

Все восемь [ресурсов](datasets/README.md) хранятся в Git. Для редактирования потребуется Python 3. Распакуйте текстуры, измените PNG в `assets/` и упакуйте их обратно. На Windows при необходимости используйте `py -3`.

```sh
python3 scripts/assets.py unpack
# Измените PNG в assets/
python3 scripts/assets.py pack
```

## Участие в проекте и лицензия

Ознакомьтесь с [CONTRIBUTING.md](CONTRIBUTING.md) и [AGENTS.md](AGENTS.md). Выберите задачу в Issues, создайте форк и отправьте запрос на слияние с результатами тестов. Для изменений рендеринга приложите воспроизводимые снимки до и после. Решение о слиянии принимает владелец репозитория.

[Лицензия MIT](LICENSE). Заголовочные файлы stb содержат собственные лицензионные уведомления.
