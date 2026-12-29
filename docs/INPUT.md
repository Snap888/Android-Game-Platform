# Android input adapter

The translate_android_input function converts NDK AInputEvent records into normalized AGP events without heap allocation. The caller supplies an output array; a motion event can produce several records (multi-touch pointers or joystick axes).

- Touch pointer IDs and device IDs are preserved.
- Key down/up and gamepad button events retain Android key codes.
- Mouse motion, wheel scrolling and button events are represented separately. Legacy mouse DOWN/UP actions are normalized to the primary mouse button; ACTION_BUTTON_PRESS/RELEASE preserve the Android action-button code.
- Android touch cancellation is expanded into one TouchCancel record per active pointer.
- Joystick X/Y/Z/RZ, hat and trigger axes are emitted as GamepadAxis records; the Android axis constant is stored in code.
- Event timestamps use Android event-time nanoseconds.

Call this adapter from an NDK input callback that receives AInputEvent. GameActivity exposes its own GameActivityMotionEvent and GameActivityKeyEvent structures rather than AInputEvent; a GameActivity host must map those records directly to agp::InputEvent or use a dedicated GameActivity adapter. Then enqueue each normalized record into InputQueue. Drain on the game thread. If the caller's output capacity is too small, trailing records are omitted; allocate enough room for the device's maximum pointer count plus eight joystick axes. Do not call game logic from the Android callback.
