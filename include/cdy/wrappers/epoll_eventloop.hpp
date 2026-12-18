#ifndef CDY_EVENTLOOP_EPOLL_DEFINED
#define CDY_EVENTLOOP_EPOLL_DEFINED
#include <sys/epoll.h>
#include <sys/eventfd.h>
#include <unistd.h>

#include <array>
#include <span>

#include <cdy/structures/spsc.hpp>

namespace CDY::eventloop {
    template<typename Data>
    struct default_context {
        Data data;
        int fd;
        int8_t fd_type;
    };

    template<typename Ctx, size_t ContextSize=64>
    class epoll_eventloop {
    public:
        enum : int8_t { EV_WAKEUP, EV_TIMER, EV_SOCKET, EV_FILES, EV_NONE };
        epoll_eventloop() noexcept {
            poll_fd = epoll_create1(EPOLL_CLOEXEC);
        };
        ~epoll_eventloop() noexcept {
            if(poll_fd != -1) {
                close(poll_fd);
            }
        };

        epoll_eventloop(const epoll_eventloop &) noexcept = delete;
        epoll_eventloop& operator=(const epoll_eventloop &) noexcept = delete;

        epoll_eventloop(epoll_eventloop&& other) noexcept;
        epoll_eventloop& operator=(epoll_eventloop&& other) noexcept;

        // Expected flow: register, poll(), then get() to get the SPSC result.

        void poll() noexcept;
        inline void get(std::span<Ctx> ctx) noexcept;

    private:
        int poll_fd{-1};
        std::array<Ctx, ContextSize*2> context;
        std::array<epoll_event, ContextSize+1> events;

        CDY::structures::bounded_spsc_queue<Ctx, ContextSize * 2> out_result; // Does not require callback, you decide
    };
}

#include "impl/epoll_eventloop.inl"

#endif /* CDY_EVENTLOOP_EPOLL_DEFINED */