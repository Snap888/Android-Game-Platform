#include "agp/platform.hpp"
#if defined(__ANDROID__)
#include <time.h>
#else
#include <chrono>
#endif
namespace agp {
Platform::~Platform(){clear_window();}
void Platform::set_window(ANativeWindow* w) noexcept { std::lock_guard lock(mutex_);
#if defined(__ANDROID__)
 if(w) ANativeWindow_acquire(w); if(window_) ANativeWindow_release(window_);
#endif
 window_=w; lifecycle_.store(w?LifecycleState::WindowReady:LifecycleState::WindowLost,std::memory_order_release); }
void Platform::clear_window() noexcept { set_window(nullptr); }
ANativeWindow* Platform::window() const noexcept { std::lock_guard lock(mutex_); return window_; }
ANativeWindow* Platform::acquire_window() const noexcept { std::lock_guard lock(mutex_);
#if defined(__ANDROID__)
 if(window_) ANativeWindow_acquire(window_);
#endif
 return window_; }
void Platform::set_lifecycle(LifecycleState s) noexcept { lifecycle_.store(s,std::memory_order_release); }
LifecycleState Platform::lifecycle() const noexcept { return lifecycle_.load(std::memory_order_acquire); }
bool Platform::is_renderable() const noexcept { std::lock_guard lock(mutex_); const auto s=lifecycle(); return window_&&s!=LifecycleState::Paused&&s!=LifecycleState::Destroyed; }
std::int64_t Platform::monotonic_time_ns() noexcept {
#if defined(__ANDROID__)
 timespec ts{}; if(clock_gettime(CLOCK_MONOTONIC,&ts)!=0)return 0; return static_cast<std::int64_t>(ts.tv_sec)*1000000000LL+ts.tv_nsec;
#else
 const auto n=std::chrono::steady_clock::now().time_since_epoch(); return std::chrono::duration_cast<std::chrono::nanoseconds>(n).count();
#endif
}
}
