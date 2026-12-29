# Performance and validation

AGP does not promise a frame-rate gain merely by replacing SDL. Measure each layer independently.

## Frame timing

Use FrameStats to record frame interval, game CPU time and measured present wait. Keep p50/p95/p99 distributions, not only averages. CPU frame time is not GPU execution time.

## Vulkan

- Measure CPU command-buffer build, queue submission and fence waits separately.
- Record vkQueuePresentKHR duration as CPU-side blocking time, not direct GPU time.
- Use timestamp queries where supported for GPU duration.
- Select FIFO/mailbox/immediate only after querying present modes and testing latency, tearing and thermals.
- Recreate swapchain only on actual surface/size/format changes; avoid per-frame allocations.

## Input

Timestamp input at event receipt and consumption. Track queue depth and dropped events. Keep input handling allocation-free and avoid waiting for the renderer.

## Audio

Start with Oboe low-latency performance mode, game usage and data callbacks. AGP requests exclusive mode first for low latency and automatically retries shared mode if exclusive cannot be opened. Measure both modes on each device and route. Do not hard-code a tiny buffer. Query burst size and tune capacity on a control thread while monitoring xrun count.

## Device matrix

Test Qualcomm Adreno with vendor driver, Adreno with Turnip where supported, Mali vendor driver, Android API 26/29/33/35+, 60/90/120 Hz displays, speaker, wired/USB and Bluetooth audio. Capture device/build/ABI/driver, present mode, audio API, sample rate, buffer size, xruns, frame p50/p95/p99 and thermal state.
