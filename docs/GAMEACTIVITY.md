# GameActivity host setup

The recommended host for new Android game ports is AndroidX GameActivity. It replaces NativeActivity as Google's recommended game Activity and supports Android API 19+. As of this repository's initial baseline, the stable AndroidX artifacts include games-activity 4.4.2.

## Gradle

Add the dependency to the Android application module:

    dependencies {
        implementation("androidx.games:games-activity:4.4.2")
    }

Enable Prefab in the Android module:

    android {
        buildFeatures {
            prefab true
        }
    }

Set the Prefab tooling version in gradle.properties:

    android.prefabVersion=2.0.0

## Native CMake integration

Import the GameActivity prefab package and link its static glue library to the app's native target:

    find_package(game-activity REQUIRED CONFIG)
    target_link_libraries(your_game PRIVATE android log game-activity::game-activity_static)

Use the package-provided GameActivity headers and glue. Do not also compile the NDK's android_native_app_glue.c into the same target; GameActivity ships its own glue implementation.

## Activity

Your Java/Kotlin Activity extends com.google.androidgamesdk.GameActivity. Load the native library in the Activity and declare the matching android.app.lib_name metadata in AndroidManifest.xml.

## Forward host events into AGP

In the GameActivity native glue command callback:

- On APP_CMD_INIT_WINDOW, pass app->window to Platform::set_window.
- On APP_CMD_TERM_WINDOW, call Platform::clear_window before destroying renderer surface resources.
- On APP_CMD_RESUME / APP_CMD_PAUSE, update LifecycleState.
- On APP_CMD_DESTROY, mark Destroyed and stop the game loop.

In the game loop, use android_app_swap_input_buffers() to retrieve GameActivity motion and key events, translate each event into agp::InputEvent, push it to InputQueue, then clear the consumed GameActivity input buffers. Preserve all active touch pointer IDs and device IDs.

The host should process lifecycle/window commands before rendering. Do not block the Android command thread while waiting for GPU work.

## Important

AGP intentionally does not impose an Activity or a game loop on every consumer. Existing ports can keep their current Activity and event pump and use the same core platform library. This keeps the integration adaptable to projects that already have custom JNI or native glue.
