#pragma once
#include <cstdint>
namespace agp {
enum class LifecycleState : std::uint8_t { Unknown, Resumed, Paused, WindowReady, WindowLost, Destroyed };
enum class InputType : std::uint8_t { TouchDown, TouchMove, TouchUp, TouchCancel, KeyDown, KeyUp, MouseMove, MouseScroll, MouseButtonDown, MouseButtonUp, GamepadAxis, GamepadButton };
struct InputEvent { InputType type{InputType::TouchMove}; std::int64_t timestamp_ns{0}; std::int32_t device_id{0}; std::int32_t pointer_id{0}; std::int32_t code{0}; float x{0}; float y{0}; float value{0}; };
struct FrameTiming { double frame_ms{0}; double cpu_ms{0}; double present_wait_ms{0}; std::uint64_t frame_index{0}; };
}
