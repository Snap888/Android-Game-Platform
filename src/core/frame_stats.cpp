#include "agp/frame_stats.hpp"
namespace agp {
void FrameStats::begin_frame(std::int64_t t) noexcept{frame_start_ns_=t;}
FrameTiming FrameStats::end_frame(std::int64_t t,double cpu,double present) noexcept{const auto d=t-frame_start_ns_;latest_.frame_ms=d>0?static_cast<double>(d)/1000000.0:0.0;latest_.cpu_ms=cpu;latest_.present_wait_ms=present;++latest_.frame_index;return latest_;}
FrameTiming FrameStats::latest() const noexcept{return latest_;}
}
