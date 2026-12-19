#ifndef CDY_WRAPPER_CURL_HTTP_REQUEST_DEFINED
#define CDY_WRAPPER_CURL_HTTP_REQUEST_DEFINED
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

#include <cdy/strings/zstring_view.hpp>
#include <cdy/strings/str_bytes.hpp>

namespace CDY::wrapper {
    enum class HttpMethod : int8_t {
        GET,
        POST,
        PUT,
        PATCH,
        DELETE,
        HEAD,
        OPTIONS,
        CONNECT,
        TRACE
    };

    [[nodiscard]] inline static constexpr zstring_view method_to_str(HttpMethod method) noexcept {
        switch (method) {
            case HttpMethod::GET:     return "GET";
            case HttpMethod::POST:    return "POST";
            case HttpMethod::PUT:     return "PUT";
            case HttpMethod::PATCH:   return "PATCH";
            case HttpMethod::DELETE:  return "DELETE";
            case HttpMethod::HEAD:    return "HEAD";
            case HttpMethod::OPTIONS: return "OPTIONS";
            case HttpMethod::CONNECT: return "CONNECT";
            case HttpMethod::TRACE:   return "TRACE";
            default:                  return "UNKNOWN";
        }
    }

    struct http_header {
        std::vector<std::byte> header;
    };

    struct http_request {
        std::vector<http_header> headers;
        std::optional<std::vector<std::byte>> body{std::nullopt};
        HttpMethod method;

        inline bool header(zstring_view head) noexcept {
            try {
                headers.push_back({strings::str_to_bytes(head)});
                return true;
            } catch(...) {
                return false;
            }
        }
    };

    template<typename T>
    concept ByteRange =
        std::ranges::contiguous_range<T> &&
        std::same_as<
            std::remove_cv_t<std::ranges::range_value_t<T>>,
            std::byte
        >;
    
    template<typename T>
    concept Header =
        requires(T t) {
            requires ByteRange<decltype(t.header)>;
        };
    
    template<typename T>
    concept HeaderContainer =
        std::ranges::range<T> &&
        Header<std::ranges::range_value_t<T>>;
}

#endif /* CDY_WRAPPER_CURL_HTTP_REQUEST_DEFINED */