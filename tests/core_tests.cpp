#include "agp/frame_stats.hpp"
#include "agp/input_queue.hpp"
#include "agp/platform.hpp"
#include <cassert>
int main() {
  agp::InputQueue q;
  agp::InputEvent in{};
  in.code = 42;
  assert(q.push(in));
  agp::InputEvent out{};
  assert(q.pop(out));
  assert(out.code == 42);
  assert(!q.pop(out));

  for (std::size_t i = 0; i < agp::InputQueue::capacity; ++i) {
    in.code = static_cast<std::int32_t>(i);
    assert(q.push(in));
  }
  assert(!q.push(in));
  assert(q.dropped_count() == 1);
  for (std::size_t i = 0; i < agp::InputQueue::capacity; ++i) {
    assert(q.pop(out));
    assert(out.code == static_cast<std::int32_t>(i));
  }
  assert(!q.pop(out));

  agp::FrameStats stats;
  stats.begin_frame(1'000'000);
  const auto frame = stats.end_frame(17'000'000, 12.0, 1.5);
  assert(frame.frame_index == 1);
  assert(frame.frame_ms > 15.9 && frame.frame_ms < 16.1);
  assert(frame.cpu_ms == 12.0);
  assert(frame.present_wait_ms == 1.5);
  assert(agp::Platform::monotonic_time_ns() > 0);
  return 0;
}
