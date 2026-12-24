#include <cdy/wrappers/curl/curl.hpp>
#include <curl/curl.h>
#include <curl/multi.h>

namespace CDY::wrapper {
    curl_global::curl_global() noexcept {
        status = curl_global_init(CURL_GLOBAL_ALL);
    }
    curl_global::~curl_global() noexcept {
        if(status == CURLE_OK) {
            curl_global_cleanup();
        }
    }

    bool curl_global::success() const noexcept {
        return status == CURLE_OK;
    }

    curl_easy::curl_easy() noexcept 
    :   easy_ctx{curl_easy_init()} {}

    [[nodiscard]] details::curl_easy_context &curl_easy::context() noexcept {
        return easy_ctx;
    }
    [[nodiscard]] const details::curl_easy_context &curl_easy::context() const noexcept {
        return easy_ctx;
    }
    [[nodiscard]] std::optional<std::string> curl_easy::escape(const char* val) noexcept {
        char *escaped = curl_easy_escape(easy_ctx.get(), val, 0);
        if(!escaped) {
            return std::nullopt;
        }
        std::string copy{escaped};
        curl_free(escaped);
        return copy;
    }

    curl_multi::curl_multi() noexcept
    :   multi_ctx{curl_multi_init()} {}

    curl_multi::~curl_multi() noexcept {
        reset_handles();
    }

    [[nodiscard]] details::curl_multi_context &curl_multi::context() noexcept {
        return multi_ctx;
    }
    [[nodiscard]] const details::curl_multi_context &curl_multi::context() const noexcept {
        return multi_ctx;
    }

    [[nodiscard]] CDY::Expected<curl_easy, CURLMcode> curl_multi::add_handle(curl_easy&& handle) {
        curl_easy handle_own = std::move(handle);
        CURLMcode err = curl_multi_add_handle(multi_ctx.get(), handle_own.context().get());

        if(err != CURLM_OK) {
            return CDY::Unexpected{err};
        }
        handles.insert(handle_own.context().get());
        
        return handle_own;
    }

    [[nodiscard]] CDY::Expected<std::monostate, CURLMcode> curl_multi::add_handle(const curl_easy& handle) {
        CURL* raw = handle.context().get();
        CURLMcode err = curl_multi_add_handle(multi_ctx.get(), raw);

        if(err != CURLM_OK) {
            return CDY::Unexpected{err};
        }
        
        handles.insert(raw);
        return {};
    }

    std::optional<CURLMcode> curl_multi::remove_handle(const curl_easy& easy) {
        CURL* raw = easy.context().get();
        auto it = handles.find(raw);

        if(it == handles.end()) {
            return std::nullopt;
        }

        CURLMcode err = curl_multi_remove_handle(multi_ctx.get(), raw);
        if(err != CURLM_OK) {
            return err;
        }
        handles.erase(it);
        return std::nullopt;
    }

    void curl_multi::reset_handles() noexcept {
        for(CURL* h : handles) {
            curl_multi_remove_handle(multi_ctx.get(), h);
        }
        handles.clear();
    }
};