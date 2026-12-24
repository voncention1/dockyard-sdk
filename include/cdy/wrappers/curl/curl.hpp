#ifndef CDY_WRAPPER_CURL_DEFINED
#define CDY_WRAPPER_CURL_DEFINED

#include <curl/curl.h>
#include <cdy/expected.hpp>

#include <curl/multi.h>
#include <memory>
#include <variant>
#include <optional>

#include <ankerl/unordered_dense.h>
namespace CDY::wrapper {
    namespace details {
        class curl_easy_deleter {
        public:
            void operator() (CURL *handle) const noexcept {
                if(handle) {
                    curl_easy_cleanup(handle);
                }
            }
        };
        class curl_multi_deleter {
        public:
            void operator() (CURLM *handle) const noexcept {
                if(handle) {
                    curl_multi_cleanup(handle);
                }
            }
        };
        using curl_easy_context = std::unique_ptr<CURL,  curl_easy_deleter>;
        using curl_multi_context = std::unique_ptr<CURLM, curl_multi_deleter>;
    }

    class curl_global {
        CURLcode status;
    public:
        curl_global() noexcept;
        ~curl_global() noexcept;

        bool success() const noexcept;
    };

    class curl_easy {
        template<typename T>
        using curl_result = CDY::Expected<T, CURLcode>;
        using curl_easy_error_opt = curl_result<std::monostate>;

        details::curl_easy_context easy_ctx;
    public:
        explicit curl_easy() noexcept;
        // ~curl_instance() noexcept;

        curl_easy(const curl_easy &) = delete;
        curl_easy& operator=(const curl_easy &) = delete;

        curl_easy(curl_easy &&) = default;
        curl_easy& operator=(curl_easy &&) = default;

        template<typename ...Args>
        inline curl_easy_error_opt setopt(CURLoption opt, Args&&... args) noexcept;

        [[nodiscard]] details::curl_easy_context &context() noexcept;
        [[nodiscard]] const details::curl_easy_context &context() const noexcept;

        [[nodiscard]] std::optional<std::string> escape(const char* val) noexcept;
    };

    class curl_multi {
        template<typename T>
        using curlm_result = CDY::Expected<T, CURLMcode>;
        using curl_multi_error_opt = curlm_result<std::monostate>;
        details::curl_multi_context multi_ctx;

        ankerl::unordered_dense::set<CURL*> handles;
    public:
        explicit curl_multi() noexcept;
        ~curl_multi() noexcept;

        curl_multi(const curl_multi &) = delete;
        curl_multi& operator=(const curl_multi &) = delete;

        curl_multi(curl_multi&&) noexcept = default;
        curl_multi& operator=(curl_multi&&) noexcept = default;
        template<typename ...Args>
        inline curl_multi_error_opt setopt(CURLMoption opt, Args&&... args) noexcept;

        [[nodiscard]] details::curl_multi_context &context() noexcept;
        [[nodiscard]] const details::curl_multi_context &context() const noexcept;

        [[nodiscard]] CDY::Expected<curl_easy, CURLMcode> add_handle(curl_easy&&);
        [[nodiscard]] CDY::Expected<std::monostate, CURLMcode> add_handle(const curl_easy&);
        std::optional<CURLMcode> remove_handle(const curl_easy&);

        void reset_handles() noexcept;
    };
};

#include "impl/curl.inl"
#endif /* CDY_WRAPPER_CURL_DEFINED */

