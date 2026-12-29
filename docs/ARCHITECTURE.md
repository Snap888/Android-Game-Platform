# Architecture

AGP is a reusable native platform adapter, not a game engine and not an automatic SDL compatibility shim. Existing ports can migrate subsystem by subsystem.

## Ownership

- The Android host (normally AndroidX GameActivity) owns Activity, looper, lifecycle and Java/Kotlin UI.
- The host forwards native window changes. Platform acquires its own ANativeWindow reference on Android and releases the previous one.
- The game renderer owns VkInstance, VkDevice, swapchain, synchronization and present policy.
- The Vulkan helper only creates VkSurfaceKHR after the app enables the required instance extensions.
- The game owns its audio mixer. OboeOutput is a sink callback adapter; it does not decode game audio or replace an engine mixer.

## Threading

- Android callbacks may arrive on the UI/native glue thread.
- InputQueue is bounded, sequence-number based and avoids heap allocation in push/pop.
- The consumer drains input on the game thread. A full queue drops the newest event and increments a counter.
- Do not call rendering, file I/O, JNI-heavy code, or blocking locks from a real-time audio callback.
- Serialize swapchain operations with host surface callbacks; never use an unretained ANativeWindow pointer.

## Portability

Core is host-buildable for unit tests. Android-only modules are compiled only for Android targets. Runtime capability checks are mandatory: Vulkan support, extensions, audio route, sample rate and device quirks vary.
