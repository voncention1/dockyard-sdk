#include <atomic>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <thread>

#include <cdy/wrappers/epoll_eventloop.hpp>

// int main() {
//     CDY::structures::bounded_spsc_queue<int, 4> queue;

//     int value = 0;

//     // Initially empty
//     assert(!queue.try_pop(value));

//     // Push elements
//     assert(queue.try_push(10));
//     assert(queue.try_push(20));
//     assert(queue.try_push(30));
//     assert(queue.try_push(40));

//     // Queue should be full
//     assert(!queue.try_push(50));

//     // FIFO verification
//     assert(queue.try_pop(value) && value == 10);
//     assert(queue.try_pop(value) && value == 20);

//     // Test wraparound
//     assert(queue.try_push(50));
//     assert(queue.try_push(60));

//     assert(queue.try_pop(value) && value == 30);
//     assert(queue.try_pop(value) && value == 40);
//     assert(queue.try_pop(value) && value == 50);
//     assert(queue.try_pop(value) && value == 60);

//     // Empty again
//     assert(!queue.try_pop(value));

//     std::cout << "All basic tests passed!\n";
// }

// int main() {
//     constexpr std::size_t COUNT = 10'000'000;

//     CDY::structures::bounded_spsc_queue<uint64_t, 1024> queue;

//     std::atomic<bool> failed{false};

//     std::thread producer([&]() {
//         for(uint64_t i = 0; i < COUNT;) {
//             if(queue.try_push(std::move(i))) {
//                 ++i;
//             }
//         }
//     });

//     std::thread consumer([&]() {
//         uint64_t expected = 0;
//         uint64_t value = 0;

//         while(expected < COUNT) {
//             if(queue.try_pop(value)) {
//                 if(value != expected) {
//                     failed.store(true, std::memory_order_relaxed);
//                     break;
//                 }

//                 ++expected;
//             }
//         }
//     });

//     producer.join();
//     consumer.join();

//     assert(!failed.load());

//     std::cout << "Stress test passed!\n";
//     return 0;
// }

int main() {
    CDY::eventloop::epoll_eventloop<int> ctx;
}