#ifndef CDY_EVENTLOOP_EPOLL_IMPL_DEFINED
#define CDY_EVENTLOOP_EPOLL_IMPL_DEFINED
#include <span>
#include <utility>

namespace CDY::eventloop {
    template<typename Ctx, size_t ContextSize>
    epoll_eventloop<Ctx, ContextSize>::epoll_eventloop() noexcept {
        poll_fd = epoll_create1(EPOLL_CLOEXEC);
    }

    template<typename Ctx, size_t ContextSize>
    epoll_eventloop<Ctx, ContextSize>::epoll_eventloop(epoll_eventloop && other) noexcept
        :   poll_fd{std::exchange(other.poll_fd, -1)},
            context(std::exchange(other.context, {})),
            events(std::exchange(other.events, {})) {}
    template<typename Ctx, size_t ContextSize>
    epoll_eventloop<Ctx, ContextSize>& epoll_eventloop<Ctx, ContextSize>::operator=(epoll_eventloop&& other) noexcept {
        if(this != &other) {
            poll_fd = std::exchange(other.poll_fd, -1);
            context = std::exchange(other.context, {});
            events = std::exchange(other.events, {});
        }
        return *this;
    };
}

#endif /* CDY_EVENTLOOP_EPOLL_IMPL_DEFINED */