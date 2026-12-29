#pragma once
#include "agp/types.hpp"
#include <cstddef>
#if defined(__ANDROID__)
#include <android/input.h>
namespace agp {
// Converts one NDK input event into zero or more normalized events. Caller owns output buffer.
[[nodiscard]] std::size_t translate_android_input(const AInputEvent*, InputEvent*, std::size_t capacity) noexcept;
}
#endif
