#ifndef CDY_STRUCT_SPSC_DEFINED
#define CDY_STRUCT_SPSC_DEFINED

#include <atomic>
#include <bit>
#include <new>

#include <array>
#include <cstdint>

#ifdef __cpp_lib_hardware_interference_size
using std::hardware_destructive_interference_size;
constexpr size_t align_default = hardware_destructive_interference_size;
#else
static constexpr size_t hardware_destructive_interference_size = 64;
constexpr size_t align_default = hardware_destructive_interference_size;
#endif

namespace CDY::structures {
    template<typename T, size_t Capacity=128>
    class bounded_spsc_queue {
        static_assert(std::has_single_bit(Capacity), "Capacity must be a power of 2.");
        static constexpr size_t mask = Capacity - 1;
    public:
        [[nodiscard]] bool try_push(T&&) noexcept(std::is_nothrow_move_constructible_v<T>);
        [[nodiscard]] bool try_pop(T&) noexcept(std::is_nothrow_move_assignable_v<T>);
    private:
        alignas(align_default) std::atomic<size_t> head{0};
        alignas(align_default) std::atomic<size_t> tail{0};
        std::array<T, Capacity> storage;
    };
}

#include "impl/spsc.inl"
#endif