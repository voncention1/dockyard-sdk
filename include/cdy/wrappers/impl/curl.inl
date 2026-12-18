#pragma once
#include <cdy/wrappers/curl.hpp>
#include <curl/multi.h>
#include <utility>

namespace CDY::wrapper {
    template<typename ...Args>
    inline curl_instance::curl_easy_error_opt curl_instance::setopt(CURLoption opt, Args&&... args) noexcept {
        CURLcode res = curl_easy_setopt(easy_ctx.get(), opt, std::forward<Args>(args)...);
        if(res != CURLE_OK) {
            return CDY::Unexpected{res};
        }
        return curl_easy_error_opt{};
    }

    template<typename ...Args>
    inline curl_instance::curl_multi_error_opt curl_instance::setopt_multi(CURLMoption opt, Args&&... args) noexcept {
        CURLMcode res = curl_multi_setopt(multi_ctx.get(), opt, std::forward<Args>(args)...);
        if(res != CURLM_OK) {
            return CDY::Unexpected{res};
        }
        return curl_multi_error_opt{};
    }
}