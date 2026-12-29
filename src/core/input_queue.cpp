#include "agp/input_queue.hpp"
#include <cstdint>
namespace agp {
InputQueue::InputQueue() noexcept { for(std::size_t i=0;i<capacity;++i) slots_[i].sequence.store(i,std::memory_order_relaxed); }
bool InputQueue::push(const InputEvent& e) noexcept { std::size_t p=enqueue_pos_.load(std::memory_order_relaxed); for(;;){ Slot& s=slots_[p%capacity]; const auto q=s.sequence.load(std::memory_order_acquire); const auto d=static_cast<std::intptr_t>(q)-static_cast<std::intptr_t>(p); if(d==0){if(enqueue_pos_.compare_exchange_weak(p,p+1,std::memory_order_relaxed)){s.event=e;s.sequence.store(p+1,std::memory_order_release);return true;}}else if(d<0){dropped_.fetch_add(1,std::memory_order_relaxed);return false;}else p=enqueue_pos_.load(std::memory_order_relaxed); } }
bool InputQueue::pop(InputEvent& e) noexcept { std::size_t p=dequeue_pos_.load(std::memory_order_relaxed); for(;;){ Slot& s=slots_[p%capacity]; const auto q=s.sequence.load(std::memory_order_acquire); const auto d=static_cast<std::intptr_t>(q)-static_cast<std::intptr_t>(p+1); if(d==0){if(dequeue_pos_.compare_exchange_weak(p,p+1,std::memory_order_relaxed)){e=s.event;s.sequence.store(p+capacity,std::memory_order_release);return true;}}else if(d<0)return false;else p=dequeue_pos_.load(std::memory_order_relaxed); } }
std::uint64_t InputQueue::dropped_count() const noexcept{return dropped_.load(std::memory_order_relaxed);}
}
