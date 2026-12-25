#ifndef CDY_CONTAINER_API_PODMAN
#define CDY_CONTAINER_API_PODMAN
#include <variant>
#include <cdy/wrappers/curl/curl_http_usocket.hpp>

#include "types/containers_types.hpp"
#include <cdy/strings/zstring_view.hpp>

namespace CDY::container_api {
  using request_id = wrapper::request_id;
  using response_type = std::variant<
    types::podman::LibpodVersion,
    types::podman::ImageExistLibpod_Response,
    types::podman::ContainerStart_Response,
    types::podman::ContainerCreateLibpod_Response,
    types::podman::ContainerStop_Response,
    types::podman::ContainerDeleteLibpod_Response,
    types::podman::ContainerExistsLibpod_Response,
    types::podman::SystemPing_Headers,
    types::podman::SystemInfoLibpod_Response,
    types::podman::ContainerUpdateLibpod_Response,
    types::podman::ContainerInspectLibpod_Response,
    types::podman::ContainerWait_Response,
    types::podman::ImageListLibpod_Response,
    types::podman::ImagePullLibpod_Response,
    types::podman::SystemDataUsage_Response,
    types::podman::NetworkCreateLibpod_Response,
    types::podman::NetworkInspectLibpod_Response,
    types::podman::ContainerWaitLibpod_Response,
    types::podman::ContainerKillLibpod_Response,
    types::podman::NetworkDeleteLibpod_Response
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
    std::optional<const char *> _ping() noexcept;
    std::optional<const char *> info() noexcept;
    std::optional<const char *> df() noexcept;
    
    // Container lifetime
    std::optional<const char*> containers_start(zstring_view name, zstring_view detach_keys="ctrl-p,ctrl-q") noexcept;
    std::optional<const char*> containers_stop(zstring_view name, std::optional<types::podman::StopContainerConfig>&&=std::nullopt) noexcept;
    
    // Creation and deletion
    std::optional<const char *> containers_create(types::podman::ContainerCreateLibpod_Request &&) noexcept;
    std::optional<const char*> containers_remove(zstring_view name, std::optional<types::podman::RemoveContainerConfig>&&=std::nullopt) noexcept;
    std::optional<const char*> containers_kill(zstring_view name, zstring_view signal = "SIGKILL") noexcept;
    
    // Container configuration and inspections
    std::optional<const char*> containers_update(zstring_view name,
        types::podman::ContainerUpdateLibpod_Config&&,
        types::podman::ContainerUpdateLibpod_Request&&
    ) noexcept;
    std::optional<const char*> containers_inspect(zstring_view name, bool display_fs_size=false) noexcept;

    std::optional<const char*> containers_wait(zstring_view name, types::podman::WaitContainerConfig&&) noexcept;

    /* ============= TODO SECTIONS ============= */
    // std::optional<const char*> containers_logs(zstring_view name) noexcept;
    // std::optional<const char*> containers_stats(zstring_view name) noexcept;
    
    /* ========================================== */

    // Networks
    std::optional<const char*> networks_inspect(zstring_view name) noexcept;
    std::optional<const char*> networks_create(types::podman::NetworkCreateLibpod_Request&&, bool ignoreIfExists=false) noexcept;
    std::optional<const char*> networks_remove(zstring_view name, types::podman::NetworksRemoveConfig&&) noexcept;
    
    
    // Containers existence
    std::optional<const char*> containers_exists(zstring_view name) noexcept;
    
    // Images
    std::optional<const char*> images_exists(zstring_view name) noexcept;
    std::optional<const char*> images_list(std::optional<types::podman::ImagesListConfig>&&=std::nullopt) noexcept;
    std::optional<const char*> images_pull(types::podman::ImagesPullConfig &&) noexcept;

    // Actually driving those requests
    CDY::Expected<std::vector<podman_response>, std::string> run(int timeout = 100) noexcept;
  protected:
    constexpr static inline zstring_view canonical_path() noexcept {
        constexpr auto FULL_LIB_PATH =
            join_zstr<HOST.size() + VERSION.size()>({
                HOST, VERSION
            });
          
        return array_as_zsv(FULL_LIB_PATH);
    }
    
    static constexpr zstring_view CONTAINERS_PATH = "/containers";
    static constexpr auto CONTAINERS_URL_BUF =
        join_zstr<BASE_URL_STR.size() + CONTAINERS_PATH.size()>({BASE_URL_STR, CONTAINERS_PATH});
    static constexpr zstring_view CONTAINERS_URL_STR = array_as_zsv(CONTAINERS_URL_BUF);
    constexpr static inline zstring_view container_path() noexcept { return CONTAINERS_URL_STR; }

    [[nodiscard]] static inline std::vector<std::byte> content_type() noexcept {
      static std::vector<std::byte> header = strings::str_to_bytes("Content-Type: application/json");
      return header;
    }
    [[nodiscard]] static inline std::vector<std::byte> accept_type() noexcept {
      static std::vector<std::byte> header = strings::str_to_bytes("Accept: application/json");
      return header;
    }
  private:
    wrapper::curl_usocket requests{};
    std::vector<std::pair<request_id, types::ApiType>> request_book;
    zstring_view path;
  };
}; // namespace CDY::container_api

#endif