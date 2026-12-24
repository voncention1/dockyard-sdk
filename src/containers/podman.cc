#include <cdy/containers/podman.hpp>

#include <cdy/wrappers/json/json.hpp>

namespace CDY::container_api {
using namespace CDY::utils;
    Podman::Podman(zstring_view socket_path) : path{socket_path} {}

    std::optional<const char *> Podman::version() noexcept {
        static constexpr zstring_view VERSION_URL_PATH = "/version";
        static constexpr auto CANONICAL_URL_VERSION = join_zstr<BASE_URL_STR.size() + VERSION_URL_PATH.size()>(
            {BASE_URL_STR, VERSION_URL_PATH}
        );
        auto request_added = requests.add_request(path, array_as_zsv(CANONICAL_URL_VERSION),
          {
            .headers = {
                {
                    .header = content_type()
                }, {
                    .header = accept_type()
                }
            },
              .method = http_method::GET,
          });
        if (!request_added) {
          return request_added.error();
        }

        request_book.push_back({*request_added, types::ApiType::Version});

        return std::nullopt;
    }
    std::optional<const char *> Podman::_ping() noexcept {
        static constexpr zstring_view VERSION_URL_PATH = "/_ping";
        static constexpr auto CANONICAL_URL_VERSION = join_zstr<BASE_URL_STR.size() + VERSION_URL_PATH.size()>(
            {BASE_URL_STR, VERSION_URL_PATH}
        );
        auto request_added = requests.add_request(path, array_as_zsv(CANONICAL_URL_VERSION),
          {
            .headers = {
                {
                    .header = content_type()
                }, {
                    .header = accept_type()
                }
            },
              .method = http_method::GET,
          });
        if (!request_added) {
          return request_added.error();
        }

        request_book.push_back({*request_added, types::ApiType::Ping});

        return std::nullopt;
    }

    std::optional<const char *> Podman::containers_create(zstring_view name, types::podman::ContainerCreateLibpod_Request &&conf) noexcept {
        static constexpr zstring_view CREATE_CONTAINER_URL_PATH = "/create";
        static constexpr auto CANONICAL_URL_CREATE = join_zstr<container_path().size() + CREATE_CONTAINER_URL_PATH.size()>(
            { container_path(), CREATE_CONTAINER_URL_PATH }
        );
        auto get_result_dump = json_dump_sparse<types::podman::ContainerCreateLibpod_Request>(std::move(conf));
        if(!get_result_dump) {
            return get_result_dump.error().msg;
        }
        std::string create_container = std::format("{}?name={}", array_as_zsv(CANONICAL_URL_CREATE), name);
        auto request_added = requests.add_request(path, create_container, {
            .headers = {
                {
                    .header = content_type()
                }, {
                    .header = accept_type()
                }
            },
            .body = strings::str_to_bytes(std::move(*get_result_dump)),
            .method = http_method::POST,
        });
        if(!request_added) {
            return request_added.error();
        }
        request_book.push_back({
            *request_added, types::ApiType::CreateContainer
        });
        return std::nullopt;
    }

    std::optional<const char*> Podman::containers_start(zstring_view name, zstring_view detach_keys) noexcept {
        std::string start_container = std::format(
            "{}/{}/start",
            container_path(),
            name
        );
        start_container += std::format(
            "?detachKeys={}",
            *requests.escape_query(detach_keys.c_str())
        );
        auto request_added = requests.add_request(path, start_container, {
            .headers = {
                {
                    .header = content_type()
                }, {
                    .header = accept_type()
                }
            },
            .method = http_method::POST
        });
        if(!request_added) {
            return request_added.error();
        }

        request_book.push_back({
            *request_added, types::ApiType::StartContainer
        });

        return std::nullopt;
    }

    std::optional<const char*> Podman::containers_stop(zstring_view name, std::optional<types::podman::StopContainerConfig>&& conf) noexcept {
        std::string stop_container = std::format(
            "{}/{}/stop",
            container_path(),
            name
        );
        std::optional<types::podman::StopContainerConfig> opt = std::move(conf);

        if(opt) {
            auto get_timeout = opt->timeout;
            stop_container += std::format("?timeout={}&ignore={}", get_timeout, opt->ignore);
        }

        auto request_added = requests.add_request(path, stop_container, {
            .headers = {
                {
                    .header = content_type()
                }, {
                    .header = accept_type()
                }
            },
            .method = http_method::POST
        });

        if(!request_added) {
            return request_added.error();
        }
        request_book.push_back({
            *request_added, types::ApiType::StopContainer
        });

        return std::nullopt;
    }

    std::optional<const char*> Podman::containers_exists(zstring_view name) noexcept {
        std::string exist_container = std::format(
            "{}/libpod/containers/{}/exists",
            canonical_path(), name
        );
        auto request_added = requests.add_request(path, exist_container, {
            .headers = {
                {
                    .header = content_type()
                }, {
                    .header = accept_type()
                }
            },
            .method = http_method::GET
        });

        if(!request_added) {
            return request_added.error();
        }
        request_book.push_back({
            *request_added, types::ApiType::ExistContainer
        });

        return std::nullopt;
    }

    std::optional<const char*> Podman::containers_remove(zstring_view name, std::optional<types::podman::RemoveContainerConfig>&& conf) noexcept {
        std::string remove_container = std::format(
            "{}/{}",
            container_path(),
            name
        );
        std::optional<types::podman::RemoveContainerConfig> opt = std::move(conf);

        if (opt) {
            remove_container += std::format(
                "?timeout={}&force={}&v={}&depend={}&ignore={}",
                opt->timeout,
                opt->has_force(),
                opt->has_delete_volumes(),
                opt->has_depend(),
                opt->has_ignore()
            );
        }

        auto request_added = requests.add_request(path, remove_container, {
            .headers = {
                {
                    .header = content_type()
                }, {
                    .header = accept_type()
                }
            },
            .method = http_method::DELETE
        });

        if(!request_added) {
            return request_added.error();
        }
        request_book.push_back({
            *request_added, types::ApiType::RemoveContainer
        });

        return std::nullopt;
    }
    std::optional<const char*> Podman::images_exists(zstring_view name) noexcept {
        std::string image_exist_path = std::format(
            "{}/libpod/images/{}/exists",
            canonical_path(), name
        );

        auto request_added = requests.add_request(path, image_exist_path, {
            .headers = {
                {
                    .header = content_type()
                }, {
                    .header = accept_type()
                }
            },
            .method = http_method::GET
        });

        if(!request_added) {
            return request_added.error();
        }
        request_book.push_back({
            *request_added, types::ApiType::ImagesExist
        });

        return std::nullopt;
    }
} // namespace CDY::container_api