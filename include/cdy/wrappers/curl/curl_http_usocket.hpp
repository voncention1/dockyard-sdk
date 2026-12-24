#ifndef CDY_WRAPPER_CURL_HTTP_UNIX_SOCKET_DEFINED
#define CDY_WRAPPER_CURL_HTTP_UNIX_SOCKET_DEFINED
#include "curl.hpp"

#include <cdy/strings/zstring_view.hpp>
#include <cdy/wrappers/http_request.hpp>
#include <cdy/wrappers/http_response.hpp>

#include <cdy/expected.hpp>

#include <curl/curl.h>

#include <ankerl/unordered_dense.h>
#include <memory>

namespace CDY::wrapper {
    class curl_headers {
    public:
        curl_headers() = default;
        ~curl_headers() noexcept;

        curl_headers(const curl_headers&) noexcept = delete;
        curl_headers& operator=(const curl_headers&) noexcept = delete;

        curl_headers(curl_headers &&) noexcept;
        curl_headers& operator=(curl_headers &&) noexcept;

        bool add(zstring_view header) noexcept;
        bool add(std::span<const std::byte> header) noexcept;

        struct curl_slist* get() noexcept;
    private:
        struct curl_slist *lists = nullptr;
    };

    class curl_usocket {
        struct request_context {
            http_request request;
            http_response_raw response;
            curl_easy easy_ctx;
            curl_headers c_headers;
        };
        
        struct timeout_tolerance {
            long connect_timeout{3000};
            long response_timeout{15000};
        };
    public:
        curl_usocket() = default;
        ~curl_usocket() noexcept = default;

        // In-flight lifetimes are complicated for now, so don't allow copy-move operations.
        curl_usocket(const curl_usocket&) = delete;
        curl_usocket& operator=(const curl_usocket&) = delete;
        curl_usocket(curl_usocket&&) = delete;
        curl_usocket& operator=(curl_usocket&&) = delete;

        CDY::Expected<ankerl::unordered_dense::map<request_id, http_response_raw>, const char*> run(int timeout=100) noexcept;
        void reset() noexcept;

        CDY::Expected<request_id, const char*> add_request(
            zstring_view socket_path,
            zstring_view url,
            http_request&&,
            std::optional<timeout_tolerance> = std::nullopt
        ) noexcept;

        [[nodiscard]] std::optional<std::string> escape_query(const char* val) noexcept;
    private:
        static size_t append_chunk_cb(char *str, size_t size, size_t len, void *userdata) noexcept;
        // in_flight first, so multi gets deleted later
        ankerl::unordered_dense::map<CURL*, std::unique_ptr<request_context>> in_flight;
        curl_multi multi;
        request_id internal_id_counter{1};
    };
};

#endif /* CDY_WRAPPER_CURL_HTTP_UNIX_SOCKET_DEFINED */