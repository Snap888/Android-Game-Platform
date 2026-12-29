# Integration guide

## Recommended Android host

Use AndroidX GameActivity for new games. Existing ports may keep their Java Activity or NativeActivity while adopting AGP C++ modules.

## Native window and lifecycle

When the host receives a valid ANativeWindow, call Platform::set_window(window). On surface destruction call Platform::clear_window(). Forward resume, pause and destroy using set_lifecycle. Use acquire_window() when a worker needs a stable reference, and release that reference with ANativeWindow_release() after use. Do not cache the borrowed pointer returned by window() across surface callbacks.

## Input

Translate Android/GameActivity touch, key, mouse and controller events to agp::InputEvent, timestamp them with a monotonic clock, and push them into InputQueue. Drain the queue on the game thread. Preserve device and pointer IDs; do not collapse multi-touch into one pointer.

## Vulkan

Enable VK_KHR_surface and VK_KHR_android_surface when creating VkInstance. Call agp::vulkan::create_android_surface with the current retained window. Recreate the swapchain after window size/format changes. Query physical-device extensions and surface capabilities instead of assuming a particular GPU or driver.

## Audio

Enable AGP_ENABLE_OBOE and link AGP::AudioOboe only when the game's mixer can provide interleaved float PCM through the callback. The callback must be real-time safe. Handle stream errors and reopen from a non-audio control thread.

## SDL migration

Do not remove SDL from an existing game until all SDL calls are inventoried. Map window/lifecycle, events, timers, audio, filesystem, controller and threading APIs separately. Keep a compatibility adapter for unported calls; migrate one subsystem at a time.
