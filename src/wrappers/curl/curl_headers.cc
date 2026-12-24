#include <cdy/wrappers/curl/curl_http_usocket.hpp>

namespace CDY::wrapper {

    curl_headers::~curl_headers() noexcept {
        if(lists) {
            curl_slist_free_all(lists);
        }
    }
    bool curl_headers::add(zstring_view header) noexcept {
        try {
            auto bytes = strings::str_to_bytes(header);
            bytes.push_back(std::byte{0});

            auto *result = curl_slist_append(lists, reinterpret_cast<const char*>(bytes.data()));
            if(!result) {
                return false;
            }
            lists = result;
            return true;
        } catch(...) {
            return false;
        }
    }

    bool curl_headers::add(std::span<const std::byte> header) noexcept {
        try {
            std::string str;
            str.reserve(header.size());

            for (std::byte b : header) {
                str.push_back(static_cast<char>(std::to_integer<unsigned char>(b)));
            }

            auto* result = curl_slist_append(lists, str.c_str());

            if (!result)
                return false;

            lists = result;
            return true;
        } catch(...) {
            return false;
        }
    }

    struct curl_slist* curl_headers::get() noexcept {
        return lists;
    }
    curl_headers::curl_headers(curl_headers&& other) noexcept
    : lists(std::exchange(other.lists, nullptr))
    {}

    curl_headers& curl_headers::operator=(curl_headers&& other) noexcept {
        if (this != &other) {
            if (lists) {
                curl_slist_free_all(lists);
            }

            lists = std::exchange(other.lists, nullptr);
        }

        return *this;
    }
}