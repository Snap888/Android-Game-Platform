#pragma once
#include "agp/types.hpp"
namespace agp {
class FrameStats final {
public:
 void begin_frame(std::int64_t timestamp_ns) noexcept;
 [[nodiscard]] FrameTiming end_frame(std::int64_t timestamp_ns,double cpu_ms=0,double present_wait_ms=0) noexcept;
 [[nodiscard]] FrameTiming latest() const noexcept;
private: std::int64_t frame_start_ns_{0}; FrameTiming latest_{};
};
}
