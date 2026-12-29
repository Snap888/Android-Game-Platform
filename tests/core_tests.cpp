#include "agp/frame_stats.hpp"
#include "agp/input_queue.hpp"
#include <cassert>
int main(){agp::InputQueue q;agp::InputEvent a{};a.code=42;assert(q.push(a));agp::InputEvent b{};assert(q.pop(b));assert(b.code==42);assert(!q.pop(b));agp::FrameStats s;s.begin_frame(1000000);const auto f=s.end_frame(17000000,12.0,1.5);assert(f.frame_index==1);assert(f.frame_ms>15.9&&f.frame_ms<16.1);assert(f.cpu_ms==12.0);}
