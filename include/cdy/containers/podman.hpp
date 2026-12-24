#ifndef CDY_CONTAINER_API_PODMAN
#define CDY_CONTAINER_API_PODMAN
#include <variant>
#include <cdy/wrappers/curl/curl_http_usocket.hpp>

#include "types/podman_types.hpp"
#include <cdy/strings/zstring_view.hpp>

namespace CDY::container_api {
  using request_id = wrapper::request_id;
  using response_type = std::variant<
    types::ApiVersionResponse,
    types::ApiImagesExist,
    types::ApiStartContainerResponse,
    types::ApiContainerCreateResponse,
    types::ApiContainerStoppedResponse,
    types::ApiContainerRemovedResponse,
    types::ApiContainerExistsResponse
  >;
  using http_response_raw = wrapper::http_response_raw;

  struct podman_response {
    ankerl::unordered_dense::map<std::string, std::string> headers;
    response_type body;
    request_id id;
    long status_code;
    types::ApiType request_type;
  };

  class Podman {
    using http_method = wrapper::HttpMethod;
    static constexpr zstring_view HOST = "http://d/";
    static constexpr zstring_view VERSION = "v6.0.0";
    static constexpr zstring_view API_PATH = "/libpod";

    static constexpr auto BASE_URL_BUF = join_zstr<HOST.size() + VERSION.size() + API_PATH.size()>(
            {HOST, VERSION, API_PATH}
    );
    static constexpr zstring_view BASE_URL_STR = array_as_zsv(BASE_URL_BUF);

    public:
    // No copy/move, because curl_usocket is not movable, and if you want multiple
    // Podman instance, just create more.
    explicit Podman(zstring_view socket_path);
    ~Podman() noexcept = default;

    Podman(const Podman &) noexcept = delete;
    Podman &operator=(const Podman &) noexcept = delete;

    Podman(Podman &&) noexcept = delete;
    Podman &operator=(Podman &&) noexcept = delete;

    // Queueing operations only
    std::optional<const char *> version() noexcept;
    std::optional<const char *> containers_create(zstring_view name, types::ApiCreateContainerConfig &&) noexcept;
    
    // Container lifetime
    std::optional<const char*> containers_start(zstring_view name, zstring_view detach_keys="ctrl-p,ctrl-q") noexcept;
    std::optional<const char*> containers_stop(zstring_view name, std::optional<types::ApiStopContainerConfig>&&=std::nullopt) noexcept;
    std::optional<const char*> containers_remove(zstring_view name, std::optional<types::ApiRemoveContainerConfig>&&=std::nullopt) noexcept;

    // Containers existence
    std::optional<const char*> containers_exists(zstring_view name) noexcept;

    // Images
    std::optional<const char*> images_exists(zstring_view name) noexcept;

    // Actually driving those requests
    CDY::Expected<std::vector<podman_response>, std::string> run(int timeout = 100) noexcept;
  protected:
    constexpr static inline zstring_view canonical_path() noexcept {
        static constexpr auto FULL_LIB_PATH =
            join_zstr<HOST.size() + VERSION.size()>({
                HOST, VERSION
            });
          
        return array_as_zsv(FULL_LIB_PATH);
    }
    constexpr static inline zstring_view container_path() noexcept {
        static constexpr zstring_view containers = "/containers";
    
        static constexpr auto canonical_containers_path =
            join_zstr<HOST.size() + VERSION.size() + containers.size()>({
                HOST, VERSION, containers
            });
          
        return array_as_zsv(canonical_containers_path);
    }
  private:
    wrapper::curl_usocket requests{};
    std::vector<std::pair<request_id, types::ApiType>> request_book;
    zstring_view path;
  };
}; // namespace CDY::container_api

#endif