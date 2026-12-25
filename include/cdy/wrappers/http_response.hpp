#ifndef CDY_WRAPPER_CURL_HTTP_RESPONSE_DEFINED
#define CDY_WRAPPER_CURL_HTTP_RESPONSE_DEFINED
#include <string>
#include <utility>
#include <vector>
#include <cstddef>
#include <cstdint>

namespace CDY::wrapper {
    using request_id = std::uint64_t;
    struct http_response_raw {
        std::vector<std::byte> raw_header, raw_body;
        std::string url;
        request_id id;
        long status_code{};
        const char *error;
    };
}

#endif /* CDY_WRAPPER_CURL_HTTP_RESPONSE_DEFINED */