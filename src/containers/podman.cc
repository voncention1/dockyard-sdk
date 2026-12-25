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
    std::optional<const char *> Podman::info() noexcept {
        static constexpr zstring_view VERSION_URL_PATH = "/info";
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

        request_book.push_back({*request_added, types::ApiType::Info});

        return std::nullopt;
    }

    std::optional<const char *> Podman::df() noexcept {
        static constexpr zstring_view VERSION_URL_PATH = "/system/df";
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

        request_book.push_back({*request_added, types::ApiType::Df});

        return std::nullopt;
    }

    std::optional<const char *> Podman::containers_create(types::podman::ContainerCreateLibpod_Request &&conf) noexcept {
        auto get_result_dump = json_dump_sparse<types::podman::ContainerCreateLibpod_Request>(std::move(conf));
        if(!get_result_dump) {
            return get_result_dump.error().msg;
        }
        static constexpr zstring_view CREATE_CONTAINER_PATH = "/containers/create";
        static constexpr auto create_container_buf = join_zstr<BASE_URL_STR.size() + CREATE_CONTAINER_PATH.size()>({
            BASE_URL_STR, CREATE_CONTAINER_PATH
        });
        static constexpr zstring_view create_container = array_as_zsv(create_container_buf);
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

    std::optional<const char*> Podman::containers_kill(zstring_view name, zstring_view signal) noexcept {
        std::string stop_container = std::format(
            "{}/{}/kill?signal={}",
            container_path(),
            name,
            signal
        );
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
            *request_added, types::ApiType::KillContainer
        });

        return std::nullopt;
    }

    std::optional<const char*> Podman::containers_exists(zstring_view name) noexcept {
        std::string exist_container = std::format(
            "{}/containers/{}/exists",
            BASE_URL_STR, name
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
    std::optional<const char*> Podman::containers_update(zstring_view name,
        types::podman::ContainerUpdateLibpod_Config&& config,
        types::podman::ContainerUpdateLibpod_Request&& request
    ) noexcept {
        auto get_result_dump = json_dump_sparse<types::podman::ContainerUpdateLibpod_Request>(std::move(request));
        if(!get_result_dump) {
            return get_result_dump.error().msg;
        }
        std::string update_container = std::format(
            "{}/{}/update",
            container_path(), name
        );
        types::podman::ContainerUpdateLibpod_Config req_conf = std::move(config);
        update_container += std::format(
            "?restartPolicy={}",
            *requests.escape_query(req_conf.restartPolicy.c_str())
        );
        if(req_conf.restartRetries.has_value()) {
            update_container += std::format("&restartRetries={}", *req_conf.restartRetries);
        }

        auto request_added = requests.add_request(path, update_container, {
            .headers = {
                {
                    .header = content_type()
                }, {
                    .header = accept_type()
                }
            },
            .body = strings::str_to_bytes(std::move(*get_result_dump)),
            .method = http_method::POST
        });

        if(!request_added) {
            return request_added.error();
        }
        request_book.push_back({
            *request_added, types::ApiType::UpdateContainer
        });

        return std::nullopt;
    }

    std::optional<const char*> Podman::containers_inspect(zstring_view name, bool display_fs_size) noexcept {
        std::string update_container = std::format(
            "{}/{}/json",
            container_path(), name
        );
        update_container += std::format(
            "?size={}",
            display_fs_size
        );

        auto request_added = requests.add_request(path, update_container, {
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
            *request_added, types::ApiType::InspectContainer
        });

        return std::nullopt;
    }
    std::optional<const char*> Podman::containers_wait(
        zstring_view name,
        types::podman::WaitContainerConfig&& config
    ) noexcept {
        std::string wait_container = std::format(
            "{}/{}/wait",
            container_path(), name
        );

        std::string accumulated_condition;

        auto append_condition = [&](bool enabled, std::string_view condition) {
            if (enabled) {
                if (!accumulated_condition.empty()) {
                    accumulated_condition += ",";
                }

                accumulated_condition += condition;
            }
        };

        append_condition(config.configured(), "configured");
        append_condition(config.created(), "created");
        append_condition(config.exited(), "exited");
        append_condition(config.healthy(), "healthy");
        append_condition(config.initialized(), "initialized");
        append_condition(config.paused(), "paused");
        append_condition(config.removing(), "removing");
        append_condition(config.running(), "running");
        append_condition(config.stopped(), "stopped");
        append_condition(config.stopping(), "stopping");
        append_condition(config.unhealthy(), "unhealthy");

        if (!accumulated_condition.empty()) {
            wait_container += std::format(
                "?condition={}&interval={}",
                accumulated_condition,
                config.interval
            );
        }

        auto request_added = requests.add_request(path, wait_container, {
            .headers = {
                {
                    .header = content_type()
                }, {
                    .header = accept_type()
                }
            },
            .method = http_method::POST
        });

        if (!request_added) {
            return request_added.error();
        }

        request_book.push_back({
            *request_added,
            types::ApiType::WaitContainer
        });

        return std::nullopt;
    }

    std::optional<const char*> Podman::networks_inspect(zstring_view name) noexcept {
        std::string network_create = std::format(
            "{}/networks/{}/json",
            BASE_URL_STR, name
        );

        auto request_added = requests.add_request(path, network_create, {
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
            *request_added, types::ApiType::NetworksInspect
        });

        return std::nullopt;
    }
    std::optional<const char*> Podman::networks_create(types::podman::NetworkCreateLibpod_Request&& req, bool ignoreIfExists) noexcept {
        auto get_result_dump = json_dump_sparse<types::podman::NetworkCreateLibpod_Request>(std::move(req));
        if(!get_result_dump) {
            return get_result_dump.error().msg;
        }
        static constexpr zstring_view NETWORK_CREATE_PATH = "/networks/create";
        static constexpr auto network_create_url_buf = join_zstr<BASE_URL_STR.size() + NETWORK_CREATE_PATH.size()>({
            BASE_URL_STR, NETWORK_CREATE_PATH
        });
        static constexpr zstring_view network_create_url = array_as_zsv(network_create_url_buf);
        std::string network_create = std::string(network_create_url) + "?ignoreIfExists=" + (ignoreIfExists ? "true" : "false");

        auto request_added = requests.add_request(path, network_create, {
            .headers = {
                {
                    .header = content_type()
                }, {
                    .header = accept_type()
                }
            },
            .body = strings::str_to_bytes(std::move(*get_result_dump)),
            .method = http_method::POST
        });

        if(!request_added) {
            return request_added.error();
        }
        request_book.push_back({
            *request_added, types::ApiType::NetworksCreate
        });

        return std::nullopt;
    }
    std::optional<const char*> Podman::networks_remove(zstring_view name, types::podman::NetworksRemoveConfig&& conf) noexcept {
        
        std::string network_remove = std::format(
            "{}/networks/{}",
            BASE_URL_STR, name
        );
        
        network_remove += std::format(
            "?force={}&ignore={}",
            conf.force(), conf.ignore()
        );

        auto request_added = requests.add_request(path, network_remove, {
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
            *request_added, types::ApiType::NetworksRemove
        });

        return std::nullopt;
    }
    std::optional<const char*> Podman::images_list(std::optional<types::podman::ImagesListConfig>&& conf) noexcept {
        std::string images_list = std::format(
            "{}/images/json",
            BASE_URL_STR
        );
        
        if(conf.has_value()) {
            images_list += std::format(
                "?all={}&filters={}",
                conf->all, *requests.escape_query(conf->filters.c_str())
            );
        }

        auto request_added = requests.add_request(path, images_list, {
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
            *request_added, types::ApiType::ImagesList
        });

        return std::nullopt;
    }
    
    std::optional<const char*> Podman::images_exists(zstring_view name) noexcept {
        std::string image_exist_path = std::format(
            "{}/images/{}/exists",
            BASE_URL_STR, name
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
    std::optional<const char*> Podman::images_pull(types::podman::ImagesPullConfig && conf) noexcept {
        std::string query = std::format(
            "reference={}&quiet={}&compatMode={}&pullProgress={}&Arch={}&OS={}&Variant={}&policy={}&tlsVerify={}&allTags={}",
            conf.reference,
            conf.quiet(),
            conf.compatMode(),
            conf.pullProgress(),
            conf.Arch,
            conf.Os,
            conf.Variant,
            conf.policy,
            conf.tlsVerify(),
            conf.allTags()
        );

        std::string image_exist_path = std::format(
            "{}/images/pull?{}",
            BASE_URL_STR, query
        );
        std::string X_Registry_Auth = (conf.X_Registry_Auth.size() > 0) ? "X-Registry-Auth: " + std::string(conf.X_Registry_Auth.c_str()) : "";
        decltype(wrapper::http_request::headers) initial_headers = {
            {
                .header = content_type()
            }, 
            {
                .header = accept_type()
            }
        };
        if(X_Registry_Auth.size() > 0) {
            initial_headers.push_back({.header = strings::str_to_bytes(X_Registry_Auth)});
        }

        auto request_added = requests.add_request(path, image_exist_path, {
            .headers = std::move(initial_headers),
            .method = http_method::POST
        });

        if(!request_added) {
            return request_added.error();
        }

        request_book.push_back({
            *request_added, types::ApiType::ImagesPull
        });

        return std::nullopt;
    }
} // namespace CDY::container_api