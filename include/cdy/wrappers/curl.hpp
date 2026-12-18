#ifndef CDY_WRAPPER_CURL_DEFINED
#define CDY_WRAPPER_CURL_DEFINED

#include <curl/curl.h>
#include <cdy/expected.hpp>

#include <curl/multi.h>
#include <memory>
#include <variant>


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

    class curl_instance {
        template<typename T>
        using curl_result = CDY::Expected<T, CURLcode>;
        using curl_easy_error_opt = curl_result<std::monostate>;

        template<typename T>
        using curlm_result = CDY::Expected<T, CURLMcode>;
        using curl_multi_error_opt = curlm_result<std::monostate>;

        details::curl_easy_context easy_ctx;
        details::curl_multi_context multi_ctx;
    public:
        explicit curl_instance() noexcept;
        // ~curl_instance() noexcept;

        curl_instance(const curl_instance &) = delete;
        curl_instance& operator=(const curl_instance &) = delete;

        curl_instance(curl_instance &&) = default;
        curl_instance& operator=(curl_instance &&) = default;

        template<typename ...Args>
        inline curl_easy_error_opt setopt(CURLoption opt, Args&&... args) noexcept;
        template<typename ...Args>
        inline curl_multi_error_opt setopt_multi(CURLMoption opt, Args&&... args) noexcept;

        details::curl_easy_context &easy_context() noexcept;
        const details::curl_easy_context &easy_context() const noexcept;

        details::curl_multi_context &multi_context() noexcept;
        const details::curl_multi_context &multi_context() const noexcept;
    };

    class curl_operation {
        struct curl_op_result {
            CURLMcode mlast_error;
            CURLcode last_error;
        };
        curl_op_result result;
        curl_instance &instance;
    public:

        explicit curl_operation(curl_instance &) noexcept;
        ~curl_operation() noexcept;

        curl_operation(const curl_operation&) = delete;
        curl_operation& operator=(const curl_operation&) = delete;

        curl_operation(curl_operation&&) = delete;
        curl_operation& operator=(curl_operation&&) = delete;

        curl_op_result last_error() noexcept;

        inline details::curl_multi_context &get() noexcept { return instance.multi_context(); };
        inline CDY::Expected<std::monostate, CURLMcode> reset() const noexcept {
            CURLMcode err = curl_multi_remove_handle(instance.multi_context().get(), instance.easy_context().get());
            if(err != CURLM_OK) {
                return CDY::Unexpected{err};
            }
            return {};
        }
    };
};

#include "impl/curl.inl"
#endif /* CDY_WRAPPER_CURL_DEFINED */

