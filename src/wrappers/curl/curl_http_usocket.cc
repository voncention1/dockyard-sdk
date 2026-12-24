#include <cdy/wrappers/curl/curl_http_usocket.hpp>
#include <curl/curl.h>
#include <curl/multi.h>
#include <vector>

namespace CDY::wrapper {
    CDY::Expected<ankerl::unordered_dense::map<request_id, http_response_raw>, const char*> curl_usocket::run(int timeout) noexcept {
        ankerl::unordered_dense::map<request_id, http_response_raw> responses;
        int still_running = 1;
        const char* error = nullptr;

        do {
            CURLMcode mc = curl_multi_perform(multi.context().get(), &still_running);
            if (mc != CURLM_OK) {
                error = curl_multi_strerror(mc);
                break;
            }
            int msgs_left;
            while (CURLMsg* msg = curl_multi_info_read(multi.context().get(), &msgs_left)) {
                if (msg->msg != CURLMSG_DONE) {
                    continue;
                }
                request_context* ctx = nullptr;
                curl_easy_getinfo(
                    msg->easy_handle,
                    CURLINFO_PRIVATE,
                    &ctx
                );
            
                if (!ctx) {
                    continue;
                }
            
                CURLcode result = msg->data.result;
                if (result == CURLE_OK) {
                    curl_easy_getinfo(msg->easy_handle, CURLINFO_RESPONSE_CODE, &ctx->response.status_code);
                } else {
                    ctx->response.status_code = 0;
                    ctx->response.error = curl_easy_strerror(result);
                }
                responses.insert({ctx->response.id, std::move(ctx->response)});
                multi.remove_handle(ctx->easy_ctx);
                in_flight.erase(msg->easy_handle);
            }
            if(still_running) {
                CURLMcode polling_mc = curl_multi_poll(multi.context().get(), nullptr, 0, timeout, nullptr);
                if(polling_mc != CURLM_OK) {
                    error = curl_multi_strerror(polling_mc);
                    break;
                }
            }
        } while(still_running);
        if (error) {
            multi.reset_handles();
            in_flight.clear();
            return CDY::Unexpected{error};
        }

        return responses;
    }
    CDY::Expected<request_id, const char*> curl_usocket::add_request(
        zstring_view socket_path,
        zstring_view url,
        http_request&& request,
        std::optional<timeout_tolerance> timeouts
    ) noexcept {
        CDY::Expected<std::monostate, CURLcode> ecode;
        auto ctx = std::make_unique<request_context>();

        ctx->request = std::move(request);

        curl_headers c_headers;
        for(const auto &headers : ctx->request.headers) {
            if(!c_headers.add(headers.header)) {
                return CDY::Unexpected{
                    curl_easy_strerror(CURLE_OUT_OF_MEMORY)
                };
            }
        }
        ctx->c_headers = std::move(c_headers);

        ecode = ctx->easy_ctx.setopt(CURLOPT_HTTPHEADER, ctx->c_headers.get());
        if (!ecode) {
            return CDY::Unexpected{curl_easy_strerror(ecode.error())};
        }

        ecode = ctx->easy_ctx.setopt(CURLOPT_UNIX_SOCKET_PATH, socket_path.c_str());
        if(!ecode) {
            return CDY::Unexpected{curl_easy_strerror(ecode.error())};
        }
        ecode = ctx->easy_ctx.setopt(CURLOPT_URL, url.c_str());
        if(!ecode) {
            return CDY::Unexpected{curl_easy_strerror(ecode.error())};
        }
        ecode = ctx->easy_ctx.setopt(CURLOPT_CUSTOMREQUEST, method_to_str(ctx->request.method).c_str());   // .c_str() was missing

        if(!ecode) {
            return CDY::Unexpected{curl_easy_strerror(ecode.error())};
        }
        if (ctx->request.method != HttpMethod::GET && ctx->request.body.has_value()) {
            ecode = ctx->easy_ctx.setopt(CURLOPT_POSTFIELDS, ctx->request.body->data());
            if(!ecode) {
                return CDY::Unexpected{curl_easy_strerror(ecode.error())};
            }
            ecode = ctx->easy_ctx.setopt(CURLOPT_POSTFIELDSIZE_LARGE, static_cast<curl_off_t>(ctx->request.body->size()));
            if(!ecode) {
                return CDY::Unexpected{curl_easy_strerror(ecode.error())};
            }
        }

        ecode = ctx->easy_ctx.setopt(CURLOPT_WRITEFUNCTION, append_chunk_cb);
        if(!ecode) {
            return CDY::Unexpected{curl_easy_strerror(ecode.error())};
        }
        ecode = ctx->easy_ctx.setopt(CURLOPT_WRITEDATA, &ctx->response.raw_body);
        if(!ecode) {
            return CDY::Unexpected{curl_easy_strerror(ecode.error())};
        }

        ecode = ctx->easy_ctx.setopt(CURLOPT_HEADERFUNCTION, append_chunk_cb);
        if(!ecode) {
            return CDY::Unexpected{curl_easy_strerror(ecode.error())};
        }
        ecode = ctx->easy_ctx.setopt(CURLOPT_HEADERDATA, &ctx->response.raw_header);
        if(!ecode) {
            return CDY::Unexpected{curl_easy_strerror(ecode.error())};
        }

        ecode = ctx->easy_ctx.setopt(CURLOPT_PRIVATE, ctx.get());
        if(!ecode) {
            return CDY::Unexpected{curl_easy_strerror(ecode.error())};
        }

        if(timeouts.has_value()) {
            ecode = ctx->easy_ctx.setopt(CURLOPT_TIMEOUT_MS, timeouts->response_timeout);
            if(!ecode) {
                return CDY::Unexpected{curl_easy_strerror(ecode.error())};
            }
            ecode = ctx->easy_ctx.setopt(CURLOPT_CONNECTTIMEOUT_MS, timeouts->connect_timeout);
            if(!ecode) {
                return CDY::Unexpected{curl_easy_strerror(ecode.error())};
            }
        }
        request_id id = internal_id_counter++;
        request_context* out = ctx.get();
        out->response.id = id;
        out->response.url = std::string(url);
        
        
        CURL* raw = out->easy_ctx.context().get();
        auto it = in_flight.emplace(raw, std::move(ctx)).first;

        CURLMcode err = curl_multi_add_handle(multi.context().get(), raw);
        if(err != CURLM_OK) {
            in_flight.erase(it);
            return CDY::Unexpected{curl_multi_strerror(err)};
        }
        return id;
    }

    void curl_usocket::reset() noexcept {
        multi.reset_handles();
        in_flight.clear();
        internal_id_counter = 0;
    }

    [[nodiscard]] std::optional<std::string> curl_usocket::escape_query(const char* val) noexcept {
        return curl_easy{}.escape(val);
    }

    size_t curl_usocket::append_chunk_cb(char *str, size_t size, size_t len, void *userdata) noexcept {
        // Overflow
        if (len != 0 && size > SIZE_MAX / len) {
            return 0;
        }
        size_t total_bytes = size * len;
        // Nothing to do
        if(total_bytes == 0) {
            return 0;
        }
        auto *bytes_storage = static_cast<std::vector<std::byte>*>(userdata);

        try {
            const auto *begin = reinterpret_cast<const std::byte*>(str);
            bytes_storage->insert(bytes_storage->end(), begin, begin + total_bytes);
            return total_bytes;
        } catch (...) {
            return 0; // Abort transfer cleanly on OOM without crossing C ABI with an exception
        }
    }
}