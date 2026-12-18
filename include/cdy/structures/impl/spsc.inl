#ifndef CDY_STRUCT_SPSC_IMPL_DEFINED
#define CDY_STRUCT_SPSC_IMPL_DEFINED
#include <utility>

namespace CDY::structures {
    template<typename T, std::size_t Capacity>
    [[nodiscard]] bool bounded_spsc_queue<T, Capacity>::try_push(T &&value) noexcept(std::is_nothrow_move_constructible_v<T>) {
        size_t current_tail = tail.load(std::memory_order_relaxed);
        size_t current_head = head.load(std::memory_order_acquire);

        if(current_tail - current_head == Capacity) {
            return false; // Full
        }

        storage[current_tail & mask] = std::move(value);
        tail.store(current_tail + 1, std::memory_order_release);
        return true;
    }

    template<typename T, std::size_t Capacity>
    [[nodiscard]] bool bounded_spsc_queue<T, Capacity>::try_pop(T& value) noexcept(std::is_nothrow_move_assignable_v<T>) {
        size_t current_tail = tail.load(std::memory_order_acquire);
        size_t current_head = head.load(std::memory_order_relaxed);

        if(current_tail - current_head == 0) {
            return false; // Empty
        }

        value = std::move(storage[current_head & mask]);
        head.store(current_head + 1, std::memory_order_release);
        return true;
    }
};

#endif