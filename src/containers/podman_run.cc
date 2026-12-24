#include <cdy/containers/podman.hpp>
#include <cdy/wrappers/json/json.hpp>
#include <cdy/strings/strutils.hpp> // extract_str_between

#include <string>
#include <vector>
#include <type_traits>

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
            return CDY::Unexpected{result.error().message()};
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
        }
        body.error = std::move(*error);
        return Body{std::move(body)};
    }

    BodyResult decode(types::ApiType type, const auto& response) {
        switch (type) {
            case types::ApiType::CreateContainer: {
                using T = types::podman::ContainerCreate_Response;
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
                using T = types::podman::StopContainerResponse;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return T{.url = response.url, .stopped = true};
                });
            }
            case types::ApiType::RemoveContainer: {
                using T = types::podman::ContainerDeleteLibpod_Response;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return T{};
                });
            }
            case types::ApiType::ExistContainer: {
                using T = types::ApiContainerExistsResponse;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return T{.url = response.url, .exist = true};
                });
            }
            case types::ApiType::ImagesExist: {
                using T = types::ApiImagesExist;
                return make_body<T>(response, [&]() -> Parsed<T> {
                    return T{.image_name = extract_str_between(
                        response.url, "images", "exists"
                    ), .exist = true};
                });
            }
            case types::ApiType::Version: {
                using T = types::ApiVersionResponse;
                return to_body<T>(parse<T>(response));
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