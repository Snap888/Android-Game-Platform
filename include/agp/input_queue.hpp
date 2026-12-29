#pragma once
#include "agp/types.hpp"
#include <array>
#include <atomic>
#include <cstddef>
namespace agp {
// Bounded allocation-free multi-producer/single-consumer queue. Overflow drops newest.
class InputQueue final {
public:
 static constexpr std::size_t capacity=1024;
 InputQueue() noexcept;
 InputQueue(const InputQueue&)=delete;
 InputQueue& operator=(const InputQueue&)=delete;
 [[nodiscard]] bool push(const InputEvent& event) noexcept; [[nodiscard]] bool pop(InputEvent& event) noexcept;
 [[nodiscard]] std::uint64_t dropped_count() const noexcept;
private:
 struct Slot { std::atomic<std::size_t> sequence{0}; InputEvent event{}; };
 std::array<Slot,capacity> slots_{}; alignas(64) std::atomic<std::size_t> enqueue_pos_{0};
 alignas(64) std::atomic<std::size_t> dequeue_pos_{0}; std::atomic<std::uint64_t> dropped_{0};
};
}
