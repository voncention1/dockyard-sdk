#include <cdy/wrappers/curl.hpp>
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

    curl_instance::curl_instance() noexcept 
    :   easy_ctx{curl_easy_init()},
        multi_ctx{curl_multi_init()} {}

    details::curl_easy_context &curl_instance::easy_context() noexcept {
        return easy_ctx;
    }
    const details::curl_easy_context &curl_instance::easy_context() const noexcept {
        return easy_ctx;
    }

    details::curl_multi_context &curl_instance::multi_context() noexcept {
        return multi_ctx;
    }
    const details::curl_multi_context &curl_instance::multi_context() const noexcept {
        return multi_ctx;
    }

    curl_operation::curl_operation(curl_instance &inst) noexcept
        : instance{inst} {
        result.mlast_error = curl_multi_add_handle(
            instance.multi_context().get(), instance.easy_context().get()
        );
    }
    curl_operation::~curl_operation() noexcept {
        if(result.mlast_error == CURLM_OK) {
            (void)curl_multi_remove_handle(instance.multi_context().get(), instance.easy_context().get());
            /* CATCH: ignored error */
        }
    }

    curl_operation::curl_op_result curl_operation::last_error() noexcept {
        return result;
    }
};