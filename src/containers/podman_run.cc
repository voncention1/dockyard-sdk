#include <cdy/containers/podman.hpp>
#include <cdy/wrappers/json/json.hpp>
#include <cdy/strings/strutils.hpp> // extract_str_between

#include <string>
#include <vector>
#include <type_traits>
#include <charconv>

#include <cctype>
#include <utility>

namespace CDY::container_api::details {
    using namespace CDY::utils;
    using Body = decltype(podman_response::body);
    using BodyResult = CDY::Expected<Body, std::string>;

    template <class T>
    using Parsed = CDY::Expected<T, std::string>;

    template <class T>
    Parsed<T> parse(const auto& response) {
        const std::string text(
            reinterpret_cast<const char*>(response.raw_body.data()),
            response.raw_body.size());
        auto result = json_load<T>(text);
        if (!result) {
            return CDY::Unexpected{std::format("{} (status {}, body: {:.80})", result.error().message(), response.status_code, text)};
        }
        return std::move(*result);
    }

    template <class T>
    BodyResult to_body(Parsed<T> parsed) {
        if (!parsed) {
            return CDY::Unexpected{std::string(parsed.error())};
        }
        return Body{std::move(*parsed)};
    }

    // The one place that handles HTTP error statuses.
    // on_success runs only when status_code < 400.
    template <class T>
    BodyResult make_body(const auto& response, auto on_success) {
        if (response.status_code < 400) {
            return to_body<T>(on_success());
        }

        auto error = parse<types::podman::ErrorModel>(response);
        if (!error) {
            return CDY::Unexpected{std::string(error.error())};
        }

        T body{};
        if constexpr (std::is_same_v<T, types::podman::ContainerStart_Response>) {
            body.container_name = strings::extract_str_between(
                response.url, "containers", "start"
            );
            body.error = std::move(*error);
        } else if constexpr (std::is_same_v<T, types::podman::ContainerDeleteLibpod_Response>) {
            body.push_back({
                .Err = "",
                .Id = "",
                .error = std::move(*error),
            });
        } else if constexpr (std::is_same_v<T, types::podman::ImageListLibpod_Response> || std::is_same_v<T, types::podman::NetworkDeleteLibpod_Response>) {
            body.push_back({.error = std::move(*error)});
        } else {
            body.error = std::move(*error);
        }
        return Body{std::move(body)};
    }

    BodyResult decode(types::ApiType type, const auto& response) {
        switch (type) {
            case types::ApiType::CreateContainer: {
                using T = types::podman::ContainerCreateLibpod_Response;
                return make_body<T>(response, [&] { return parse<T>(response); });
            }
            case types::ApiType::StartContainer: {
                using T = types::podman::ContainerStart_Response;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    T body{};
                    body.flags_bitmask = body.container_running_mask;
                    if (response.status_code == 204) {
                        body.flags_bitmask |= body.container_started_mask;
                    }
                    return body;
                });
            }
            case types::ApiType::StopContainer: {
                using T = types::podman::ContainerStop_Response;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    uint8_t flags = 0;
                    flags |= (static_cast<uint8_t>(T::container_stopped_mask));
                    if(response.status_code == 304) {
                        flags |= (static_cast<uint8_t>(T::container_already_stopped_mask));
                    }
                    return T{
                        .container_name = strings::extract_str_between(
                            response.url,
                            "containers",
                            "stop"
                        ),
                        .flags_bitmask = flags
                    };
                });
            }
            case types::ApiType::RemoveContainer: {
                using T = types::podman::ContainerDeleteLibpod_Response;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return parse<T>(response);
                });
            }
            case types::ApiType::KillContainer: {
                using T = types::podman::ContainerKillLibpod_Response;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return T{ .success = true };
                });
            }
            case types::ApiType::ExistContainer: {
                using T = types::podman::ContainerExistsLibpod;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return T{.container_name = 
                        strings::extract_str_between(response.url, "containers", "exists"),
                        .exists = true
                    };
                });
            }
            case types::ApiType::ImagesExist: {
                using T = types::podman::ImageExistsLibpod;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return T{.image_name = strings::extract_str_between(
                        response.url, "images", "exists"
                    ), .exists = true};
                });
            }
            case types::ApiType::Version: {
                using T = types::podman::LibpodVersion;
                return to_body<T>(parse<T>(response));
            }
            case types::ApiType::Info: {
                using T = types::podman::SystemInfoLibpod_Response;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return parse<T>(response);
                });
            }
            case types::ApiType::Ping: {
                using T = types::podman::SystemPing_Headers;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    const std::string raw(
                        reinterpret_cast<const char*>(response.raw_header.data()),
                        response.raw_header.size()
                    );
                    const zstring_view zview = raw.c_str();
                    
                    T body{};
                    
                    // Skip the status line ("HTTP/1.1 200 OK"), if there is one
                    std::size_t start = 0;
                    if (raw.starts_with("HTTP/")) {
                        if (const auto eol = raw.find("\r\n"); eol != std::string::npos) {
                            start = eol + 2;
                        }
                    }
                
                    const strings::detail::parsed_header seed{
                        .key = {}, .value = {}, .remaining = zview, .consumed = start
                    };
                
                    for (auto h = strings::extract_header(seed); h; h = strings::extract_header(*h)) {
                        const auto& key = h->key;
                    
                        if      (strings::iequals(key, "API-Version"))            body.APIVersion = h->value;
                        else if (strings::iequals(key, "BuildKit-Version"))       body.BuildKit_Version = h->value;
                        else if (strings::iequals(key, "Cache-Control"))          body.CacheControl = h->value;
                        else if (strings::iequals(key, "Libpod-API-Version"))     body.Libpod_API_Version = h->value;
                        else if (strings::iequals(key, "Libpod-Buildah-Version")) body.Libpod_Buildah_Version = h->value;
                        else if (strings::iequals(key, "Docker-Experimental"))    body.Docker_Experimental = strings::iequals(h->value, "true");
                    }
                
                    return body;
                });
            }
            case types::ApiType::Df: {
                using T = types::podman::SystemDataUsage_Response;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return parse<T>(response);
                });
            };
            case types::ApiType::UpdateContainer: {
                using T = types::podman::ContainerUpdateLibpod_Response;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    std::string_view id{
                        reinterpret_cast<const char*>(response.raw_body.data()),
                        response.raw_body.size()};
                    while (!id.empty() && std::isspace(static_cast<unsigned char>(id.back())))  id.remove_suffix(1);
                    while (!id.empty() && std::isspace(static_cast<unsigned char>(id.front()))) id.remove_prefix(1);
                    
                    T body{};
                    body.ID = std::string(id);   // adjust to however your struct spells and wraps it
                    return body;
                });
            }
            case types::ApiType::InspectContainer: {
                using T = types::podman::ContainerInspectLibpod_Response;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return parse<T>(response);
                });
            }
            case types::ApiType::WaitContainer: {
                using T = types::podman::ContainerWaitLibpod_Response;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    const std::string raw(
                        reinterpret_cast<const char*>(response.raw_body.data()),
                        response.raw_body.size()
                    );
                    const zstring_view zview = raw.c_str();
                    int32_t res = 0;
                    [[maybe_unused]] auto [ptr, ec] = std::from_chars(
                        zview.data(), zview.data() + zview.size(),
                        res
                    );
                    if(ec == std::errc{}) {
                        return T{
                            .StatusCode = res
                        };
                    }
                    return T{
                        .error_parse = ec,
                        .StatusCode = -1
                    }; /* What sentinel value? */
                });
            }
            case types::ApiType::NetworksInspect: {
                using T = types::podman::NetworkInspectLibpod_Response;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return parse<T>(response);
                });
            }
            case types::ApiType::NetworksCreate: {
                using T = types::podman::NetworkCreateLibpod_Response;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return parse<T>(response);
                });
            }
            case types::ApiType::NetworksRemove: {
                using T = types::podman::NetworkDeleteLibpod_Response;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return parse<T>(response);
                });
            }
            case types::ApiType::ImagesList: {
                using T = types::podman::ImageListLibpod_Response;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return parse<T>(response);
                });
            }
            case types::ApiType::ImagesPull: {
                using T = types::podman::ImagePullLibpod_Response;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return parse<T>(response);
                });
            }
            default:
                return CDY::Unexpected{std::string("unhandled API type")};
        }
    }

}  // namespace CDY::container_api::details

namespace CDY::container_api {
    CDY::Expected<std::vector<podman_response>, std::string> Podman::run(int timeout) noexcept {
        auto book = std::exchange(request_book, {});
        struct Reset { decltype(requests)& r; ~Reset() { r.reset(); } } guard{requests};

        if (book.empty()) {
            return {};
        }

        auto responses = requests.run(timeout);
        if (!responses) {
            return CDY::Unexpected{std::string(responses.error())};
        }

        std::vector<podman_response> results;
        results.reserve(book.size());
        for (const auto& [id, type] : book) {
            auto it = responses->find(id);
            if (it == responses->end()) {
                continue;
            }
            const auto& response = it->second;
            if (response.error != nullptr) {
                return CDY::Unexpected{std::string(response.error)};
            }
            auto body = details::decode(type, response);
            if (!body) {
                return CDY::Unexpected{std::string(body.error())};
            }
            podman_response result;
            

            result.body = std::move(*body);
            result.id = id;
            result.request_type = type;
            result.status_code = response.status_code;


            results.push_back(std::move(result));
        }
        return results;
    }
}