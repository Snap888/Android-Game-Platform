#pragma once
#include "agp/types.hpp"
#include <atomic>
#include <mutex>
#if defined(__ANDROID__)
#include <android/native_window.h>
#else
struct ANativeWindow;
#endif
namespace agp {
// Host owns Activity and forwards callbacks; this class retains/releases its window reference.
class Platform final {
public:
 Platform()=default; ~Platform(); Platform(const Platform&)=delete; Platform& operator=(const Platform&)=delete;
 void set_window(ANativeWindow* window) noexcept; void clear_window() noexcept;
 [[nodiscard]] ANativeWindow* window() const noexcept; // Borrowed pointer; serialize use with surface callbacks.
 ANativeWindow* acquire_window() const noexcept; // Android caller must ANativeWindow_release().
 void set_lifecycle(LifecycleState state) noexcept; [[nodiscard]] LifecycleState lifecycle() const noexcept;
 [[nodiscard]] bool is_renderable() const noexcept; [[nodiscard]] static std::int64_t monotonic_time_ns() noexcept;
private:
 mutable std::mutex mutex_; ANativeWindow* window_{nullptr}; std::atomic<LifecycleState> lifecycle_{LifecycleState::Unknown};
};
}
