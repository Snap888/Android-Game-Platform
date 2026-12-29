# Android Game Platform

Reusable C++ platform layer for Android game ports. The initial implementation targets Android NDK + GameActivity integration points + Vulkan, with optional Google Oboe audio. SDL2/SDL3 are not required.

## Status

Foundation release: lifecycle/window handling, NDK touch/mouse/keyboard/gamepad input translation, bounded input queue, monotonic clock, frame timing, Android Vulkan surface helper, optional Oboe output adapter, and CI build checks. This is not yet a drop-in SDL replacement; each game must adapt its platform calls.

## Build host tests

    cmake -S . -B build -DAGP_BUILD_TESTS=ON
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure

## Build Android ARM64

    cmake -S . -B build-android -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-24 -DAGP_BUILD_TESTS=OFF
    cmake --build build-android --parallel
    cmake --install build-android --prefix "$PWD/agp-install"

For another CMake project, use find_package(AGP CONFIG REQUIRED) and link AGP::Core; Android builds with Vulkan available also export AGP::Vulkan. Optional Oboe: add -DAGP_ENABLE_OBOE=ON (requires network at configure time). See docs/ARCHITECTURE.md, docs/INTEGRATION.md, docs/GAMEACTIVITY.md, docs/INPUT.md and docs/PERFORMANCE.md.

## Design rules

- Host application owns its Activity and forwards lifecycle/window/input callbacks.
- Rendering remains in the game's renderer; AGP only provides Android surface integration.
- Audio callbacks must never block, allocate, log synchronously, or perform file I/O.
- Runtime Vulkan extensions and capabilities must be queried; never assume Turnip or a particular GPU.
- Keep platform services modular so existing SDL-dependent ports can migrate incrementally.

## License

License selection is pending; see LICENSE. The repository is public, but no redistribution license has been granted yet.
