#ifndef CDY_CONTAINER_API_TYPES_PODMAN
#define CDY_CONTAINER_API_TYPES_PODMAN

// podman_types.hpp
// Layout comes from swagger.yaml (Podman v6.0.0 compat endpoints). Types marked
// [HAND-WRITTEN] are empty/untyped in the swagger and follow the Docker Engine
// API instead.
//
// Usage:  auto cfg =
// CDY::utils::json_load<wings::engine::ApiInspectResponse>(text);
//         auto body = CDY::utils::json_dump(create_config);
//
// Notes
//  * Every field is declared .optional(): a missing key leaves the member
//  default-initialised.
//  * Fields the swagger types as free-form (swarm ClusterOptions, Descriptor,
//  DeviceRequests, ...)
//    are intentionally NOT mapped: your json layer has no owning dynamic value,
//    so they are ignored on load and never written. See the "unmapped" list at
//    the bottom of this file.
//  * Schema hooks must live in the same namespace as the type (ADL) - they do.
#include <cdy/wrappers/json/json.hpp>
#include <cstdint>
#include <map>
#include <string>
#include <vector>
#include <optional>

namespace CDY::container_api::types {
enum class ApiType : uint16_t {
  Version,
  CreateContainer,
  StartContainer,
  StopContainer,
  ExistContainer,
  RemoveContainer,
  ImagesExist,
  Undefined
};


// ---- [HAND-WRITTEN] ----

struct ApiEmpty {};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ApiEmpty>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{};
}

struct ApiContainerOpsResponse {
  std::string Cause;
  std::string Message;
  long response = 400;
  ApiType type;
};

constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ApiContainerOpsResponse>) noexcept {
  using namespace CDY::utils;
  return json_schema {
    json_field("cause", &ApiContainerOpsResponse::Cause).optional(),
    json_field("message", &ApiContainerOpsResponse::Message).optional(),
    json_field("response", &ApiContainerOpsResponse::response).optional(),
  };
}

struct ApiPortBinding {
  std::string HostIp;
  std::string HostPort;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiPortBinding>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("HostIp", &ApiPortBinding::HostIp).optional(),
      json_field("HostPort", &ApiPortBinding::HostPort).optional()};
}

struct ApiUlimit {
  std::string Name;
  int64_t Soft = 0;
  int64_t Hard = 0;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ApiUlimit>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{json_field("Name", &ApiUlimit::Name).optional(),
                     json_field("Soft", &ApiUlimit::Soft).optional(),
                     json_field("Hard", &ApiUlimit::Hard).optional()};
}

struct ApiHealthConfig {
  std::vector<std::string> Test;
  int64_t Interval = 0;      // ns
  int64_t Timeout = 0;       // ns
  int64_t StartPeriod = 0;   // ns
  int64_t StartInterval = 0; // ns
  int64_t Retries = 0;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiHealthConfig>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("Test", &ApiHealthConfig::Test).optional(),
      json_field("Interval", &ApiHealthConfig::Interval).optional(),
      json_field("Timeout", &ApiHealthConfig::Timeout).optional(),
      json_field("StartPeriod", &ApiHealthConfig::StartPeriod).optional(),
      json_field("StartInterval", &ApiHealthConfig::StartInterval).optional(),
      json_field("Retries", &ApiHealthConfig::Retries).optional()};
}

struct ApiContainerCreateResponse {
  std::string Id;
  std::vector<std::string> Warnings;
  std::optional<ApiContainerOpsResponse> error = std::nullopt;
};
constexpr auto _CDY_to_json_schema(
    ::CDY::utils::json_tag<ApiContainerCreateResponse>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("Id", &ApiContainerCreateResponse::Id).optional(),
      json_field("Warnings", &ApiContainerCreateResponse::Warnings).optional()};
}

// ---- Generated from swagger.yaml
// ------------------------------------------------

struct ApiThrottleDevice {
  std::string Path;
  uint64_t Rate = 0;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiThrottleDevice>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{json_field("Path", &ApiThrottleDevice::Path).optional(),
                     json_field("Rate", &ApiThrottleDevice::Rate).optional()};
}

struct ApiWeightDevice {
  std::string Path;
  uint16_t Weight = 0;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiWeightDevice>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{json_field("Path", &ApiWeightDevice::Path).optional(),
                     json_field("Weight", &ApiWeightDevice::Weight).optional()};
}

struct ApiDeviceMapping {
  std::string CgroupPermissions;
  std::string PathInContainer;
  std::string PathOnHost;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiDeviceMapping>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("CgroupPermissions", &ApiDeviceMapping::CgroupPermissions)
          .optional(),
      json_field("PathInContainer", &ApiDeviceMapping::PathInContainer)
          .optional(),
      json_field("PathOnHost", &ApiDeviceMapping::PathOnHost).optional()};
}

struct ApiLogConfig {
  std::map<std::string, std::string> Config;
  std::string Type;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiLogConfig>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{json_field("Config", &ApiLogConfig::Config).optional(),
                     json_field("Type", &ApiLogConfig::Type).optional()};
}

struct ApiBindOptions {
  bool CreateMountpoint = false;
  bool NonRecursive = false;
  std::string Propagation;
  bool ReadOnlyForceRecursive =
      false; // ReadOnlyForceRecursive raises an error if the mount cannot be
             // made recursively read-only.
  bool ReadOnlyNonRecursive =
      false; // ReadOnlyNonRecursive makes the mount non-recursively read-only,
             // but still leaves the mount
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiBindOptions>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("CreateMountpoint", &ApiBindOptions::CreateMountpoint)
          .optional(),
      json_field("NonRecursive", &ApiBindOptions::NonRecursive).optional(),
      json_field("Propagation", &ApiBindOptions::Propagation).optional(),
      json_field("ReadOnlyForceRecursive",
                 &ApiBindOptions::ReadOnlyForceRecursive)
          .optional(),
      json_field("ReadOnlyNonRecursive", &ApiBindOptions::ReadOnlyNonRecursive)
          .optional()};
}

struct ApiTmpfsOptions {
  uint32_t Mode = 0;
  std::vector<std::vector<std::string>>
      Options; // Options to be passed to the tmpfs mount. An array of arrays.
               // Flag
  int64_t SizeBytes = 0; // Size sets the size of the tmpfs, in bytes.
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiTmpfsOptions>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("Mode", &ApiTmpfsOptions::Mode).optional(),
      json_field("Options", &ApiTmpfsOptions::Options).optional(),
      json_field("SizeBytes", &ApiTmpfsOptions::SizeBytes).optional()};
}

struct ApiDriver {
  std::string Name;
  std::map<std::string, std::string> Options;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ApiDriver>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{json_field("Name", &ApiDriver::Name).optional(),
                     json_field("Options", &ApiDriver::Options).optional()};
}

struct ApiVolumeOptions {
  ApiDriver DriverConfig;
  std::map<std::string, std::string> Labels;
  bool NoCopy = false;
  std::string Subpath;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiVolumeOptions>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("DriverConfig", &ApiVolumeOptions::DriverConfig).optional(),
      json_field("Labels", &ApiVolumeOptions::Labels).optional(),
      json_field("NoCopy", &ApiVolumeOptions::NoCopy).optional(),
      json_field("Subpath", &ApiVolumeOptions::Subpath).optional()};
}

struct ApiMount {
  ApiBindOptions BindOptions;
  std::string Consistency;
  bool ReadOnly = false;
  std::string Source; // Source specifies the name of the mount. Depending on
                      // mount type, this
  std::string Target;
  ApiTmpfsOptions TmpfsOptions;
  std::string Type;
  ApiVolumeOptions VolumeOptions;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ApiMount>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("BindOptions", &ApiMount::BindOptions).optional(),
      json_field("Consistency", &ApiMount::Consistency).optional(),
      json_field("ReadOnly", &ApiMount::ReadOnly).optional(),
      json_field("Source", &ApiMount::Source).optional(),
      json_field("Target", &ApiMount::Target).optional(),
      json_field("TmpfsOptions", &ApiMount::TmpfsOptions).optional(),
      json_field("Type", &ApiMount::Type).optional(),
      json_field("VolumeOptions", &ApiMount::VolumeOptions).optional()};
}

struct ApiRestartPolicy {
  int64_t MaximumRetryCount = 0;
  std::string Name;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiRestartPolicy>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("MaximumRetryCount", &ApiRestartPolicy::MaximumRetryCount)
          .optional(),
      json_field("Name", &ApiRestartPolicy::Name).optional()};
}

struct ApiHostConfig {
  std::map<std::string, std::string> Annotations;
  bool AutoRemove = false;
  std::vector<std::string> Binds; // Applicable to all platforms
  std::vector<ApiThrottleDevice> BlkioDeviceReadBps;
  std::vector<ApiThrottleDevice> BlkioDeviceReadIOps;
  std::vector<ApiThrottleDevice> BlkioDeviceWriteBps;
  std::vector<ApiThrottleDevice> BlkioDeviceWriteIOps;
  uint16_t BlkioWeight = 0;
  std::vector<ApiWeightDevice> BlkioWeightDevice;
  std::vector<std::string> CapAdd; // Applicable to UNIX platforms
  std::vector<std::string> CapDrop;
  std::string Cgroup;
  std::string CgroupParent; // Applicable to UNIX platforms
  std::string CgroupnsMode;
  std::vector<uint64_t> ConsoleSize;
  std::string ContainerIDFile;
  int64_t CpuCount = 0; // Applicable to Windows
  int64_t CpuPercent = 0;
  int64_t CpuPeriod = 0;
  int64_t CpuQuota = 0;
  int64_t CpuRealtimePeriod = 0;
  int64_t CpuRealtimeRuntime = 0;
  int64_t CpuShares = 0; // Applicable to all platforms
  std::string CpusetCpus;
  std::string CpusetMems;
  std::vector<std::string> DeviceCgroupRules;
  std::vector<ApiDeviceMapping> Devices;
  std::vector<std::string> Dns;
  std::vector<std::string> DnsOptions;
  std::vector<std::string> DnsSearch;
  std::vector<std::string> ExtraHosts;
  std::vector<std::string> GroupAdd;
  uint64_t IOMaximumBandwidth = 0;
  uint64_t IOMaximumIOps = 0;
  bool Init = false; // Run a custom init inside the container, if null, use the
                     // daemon's configured settings
  std::string IpcMode;
  std::string Isolation;
  std::vector<std::string> Links;
  ApiLogConfig LogConfig;
  std::vector<std::string>
      MaskedPaths; // MaskedPaths is the list of paths to be masked inside the
                   // container (this overrides the def
  int64_t Memory = 0;
  int64_t MemoryReservation = 0;
  int64_t MemorySwap = 0;
  int64_t MemorySwappiness = 0;
  std::vector<ApiMount> Mounts; // Mounts specs used by the container
  int64_t NanoCpus = 0;
  std::string NetworkMode;
  bool OomKillDisable = false;
  int64_t OomScoreAdj = 0;
  std::string PidMode;
  int64_t PidsLimit = 0;
  std::map<std::string, std::vector<ApiPortBinding>> PortBindings;
  bool Privileged = false;
  bool PublishAllPorts = false;
  std::vector<std::string>
      ReadonlyPaths; // ReadonlyPaths is the list of paths to be set as
                     // read-only inside the container (this overr
  bool ReadonlyRootfs = false;
  ApiRestartPolicy RestartPolicy;
  std::string Runtime;
  std::vector<std::string> SecurityOpt;
  int64_t ShmSize = 0;
  std::map<std::string, std::string> StorageOpt;
  std::map<std::string, std::string> Sysctls;
  std::map<std::string, std::string> Tmpfs;
  std::string UTSMode;
  std::vector<ApiUlimit> Ulimits;
  std::string UsernsMode;
  std::string VolumeDriver;
  std::vector<std::string> VolumesFrom;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiHostConfig>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("Annotations", &ApiHostConfig::Annotations).optional(),
      json_field("AutoRemove", &ApiHostConfig::AutoRemove).optional(),
      json_field("Binds", &ApiHostConfig::Binds).optional(),
      json_field("BlkioDeviceReadBps", &ApiHostConfig::BlkioDeviceReadBps)
          .optional(),
      json_field("BlkioDeviceReadIOps", &ApiHostConfig::BlkioDeviceReadIOps)
          .optional(),
      json_field("BlkioDeviceWriteBps", &ApiHostConfig::BlkioDeviceWriteBps)
          .optional(),
      json_field("BlkioDeviceWriteIOps", &ApiHostConfig::BlkioDeviceWriteIOps)
          .optional(),
      json_field("BlkioWeight", &ApiHostConfig::BlkioWeight).optional(),
      json_field("BlkioWeightDevice", &ApiHostConfig::BlkioWeightDevice)
          .optional(),
      json_field("CapAdd", &ApiHostConfig::CapAdd).optional(),
      json_field("CapDrop", &ApiHostConfig::CapDrop).optional(),
      json_field("Cgroup", &ApiHostConfig::Cgroup).optional(),
      json_field("CgroupParent", &ApiHostConfig::CgroupParent).optional(),
      json_field("CgroupnsMode", &ApiHostConfig::CgroupnsMode).optional(),
      json_field("ConsoleSize", &ApiHostConfig::ConsoleSize).optional(),
      json_field("ContainerIDFile", &ApiHostConfig::ContainerIDFile).optional(),
      json_field("CpuCount", &ApiHostConfig::CpuCount).optional(),
      json_field("CpuPercent", &ApiHostConfig::CpuPercent).optional(),
      json_field("CpuPeriod", &ApiHostConfig::CpuPeriod).optional(),
      json_field("CpuQuota", &ApiHostConfig::CpuQuota).optional(),
      json_field("CpuRealtimePeriod", &ApiHostConfig::CpuRealtimePeriod)
          .optional(),
      json_field("CpuRealtimeRuntime", &ApiHostConfig::CpuRealtimeRuntime)
          .optional(),
      json_field("CpuShares", &ApiHostConfig::CpuShares).optional(),
      json_field("CpusetCpus", &ApiHostConfig::CpusetCpus).optional(),
      json_field("CpusetMems", &ApiHostConfig::CpusetMems).optional(),
      json_field("DeviceCgroupRules", &ApiHostConfig::DeviceCgroupRules)
          .optional(),
      json_field("Devices", &ApiHostConfig::Devices).optional(),
      json_field("Dns", &ApiHostConfig::Dns).optional(),
      json_field("DnsOptions", &ApiHostConfig::DnsOptions).optional(),
      json_field("DnsSearch", &ApiHostConfig::DnsSearch).optional(),
      json_field("ExtraHosts", &ApiHostConfig::ExtraHosts).optional(),
      json_field("GroupAdd", &ApiHostConfig::GroupAdd).optional(),
      json_field("IOMaximumBandwidth", &ApiHostConfig::IOMaximumBandwidth)
          .optional(),
      json_field("IOMaximumIOps", &ApiHostConfig::IOMaximumIOps).optional(),
      json_field("Init", &ApiHostConfig::Init).optional(),
      json_field("IpcMode", &ApiHostConfig::IpcMode).optional(),
      json_field("Isolation", &ApiHostConfig::Isolation).optional(),
      json_field("Links", &ApiHostConfig::Links).optional(),
      json_field("LogConfig", &ApiHostConfig::LogConfig).optional(),
      json_field("MaskedPaths", &ApiHostConfig::MaskedPaths).optional(),
      json_field("Memory", &ApiHostConfig::Memory).optional(),
      json_field("MemoryReservation", &ApiHostConfig::MemoryReservation)
          .optional(),
      json_field("MemorySwap", &ApiHostConfig::MemorySwap).optional(),
      json_field("MemorySwappiness", &ApiHostConfig::MemorySwappiness)
          .optional(),
      json_field("Mounts", &ApiHostConfig::Mounts).optional(),
      json_field("NanoCpus", &ApiHostConfig::NanoCpus).optional(),
      json_field("NetworkMode", &ApiHostConfig::NetworkMode).optional(),
      json_field("OomKillDisable", &ApiHostConfig::OomKillDisable).optional(),
      json_field("OomScoreAdj", &ApiHostConfig::OomScoreAdj).optional(),
      json_field("PidMode", &ApiHostConfig::PidMode).optional(),
      json_field("PidsLimit", &ApiHostConfig::PidsLimit).optional(),
      json_field("PortBindings", &ApiHostConfig::PortBindings).optional(),
      json_field("Privileged", &ApiHostConfig::Privileged).optional(),
      json_field("PublishAllPorts", &ApiHostConfig::PublishAllPorts).optional(),
      json_field("ReadonlyPaths", &ApiHostConfig::ReadonlyPaths).optional(),
      json_field("ReadonlyRootfs", &ApiHostConfig::ReadonlyRootfs).optional(),
      json_field("RestartPolicy", &ApiHostConfig::RestartPolicy).optional(),
      json_field("Runtime", &ApiHostConfig::Runtime).optional(),
      json_field("SecurityOpt", &ApiHostConfig::SecurityOpt).optional(),
      json_field("ShmSize", &ApiHostConfig::ShmSize).optional(),
      json_field("StorageOpt", &ApiHostConfig::StorageOpt).optional(),
      json_field("Sysctls", &ApiHostConfig::Sysctls).optional(),
      json_field("Tmpfs", &ApiHostConfig::Tmpfs).optional(),
      json_field("UTSMode", &ApiHostConfig::UTSMode).optional(),
      json_field("Ulimits", &ApiHostConfig::Ulimits).optional(),
      json_field("UsernsMode", &ApiHostConfig::UsernsMode).optional(),
      json_field("VolumeDriver", &ApiHostConfig::VolumeDriver).optional(),
      json_field("VolumesFrom", &ApiHostConfig::VolumesFrom).optional()};
}

struct ApiEndpointIPAMConfig {
  std::string IPv4Address;
  std::string IPv6Address;
  std::vector<std::string> LinkLocalIPs;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiEndpointIPAMConfig>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("IPv4Address", &ApiEndpointIPAMConfig::IPv4Address).optional(),
      json_field("IPv6Address", &ApiEndpointIPAMConfig::IPv6Address).optional(),
      json_field("LinkLocalIPs", &ApiEndpointIPAMConfig::LinkLocalIPs)
          .optional()};
}

struct ApiEndpointSettings {
  std::vector<std::string> Aliases;
  std::vector<std::string> DNSNames; // DNSNames holds all the (non fully
                                     // qualified) DNS names associated to this
  std::map<std::string, std::string> DriverOpts;
  std::string EndpointID;
  std::string Gateway;
  std::string GlobalIPv6Address;
  int64_t GlobalIPv6PrefixLen = 0;
  int64_t GwPriority = 0; // GwPriority determines which endpoint will provide
                          // the default gateway
  ApiEndpointIPAMConfig IPAMConfig;
  std::string IPAddress;
  int64_t IPPrefixLen = 0;
  std::string IPv6Gateway;
  std::vector<std::string> Links;
  std::string MacAddress; // MacAddress may be used to specify a MAC address
                          // when the container is created.
  std::string NetworkID;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiEndpointSettings>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("Aliases", &ApiEndpointSettings::Aliases).optional(),
      json_field("DNSNames", &ApiEndpointSettings::DNSNames).optional(),
      json_field("DriverOpts", &ApiEndpointSettings::DriverOpts).optional(),
      json_field("EndpointID", &ApiEndpointSettings::EndpointID).optional(),
      json_field("Gateway", &ApiEndpointSettings::Gateway).optional(),
      json_field("GlobalIPv6Address", &ApiEndpointSettings::GlobalIPv6Address)
          .optional(),
      json_field("GlobalIPv6PrefixLen",
                 &ApiEndpointSettings::GlobalIPv6PrefixLen)
          .optional(),
      json_field("GwPriority", &ApiEndpointSettings::GwPriority).optional(),
      json_field("IPAMConfig", &ApiEndpointSettings::IPAMConfig).optional(),
      json_field("IPAddress", &ApiEndpointSettings::IPAddress).optional(),
      json_field("IPPrefixLen", &ApiEndpointSettings::IPPrefixLen).optional(),
      json_field("IPv6Gateway", &ApiEndpointSettings::IPv6Gateway).optional(),
      json_field("Links", &ApiEndpointSettings::Links).optional(),
      json_field("MacAddress", &ApiEndpointSettings::MacAddress).optional(),
      json_field("NetworkID", &ApiEndpointSettings::NetworkID).optional()};
}

struct ApiNetworkingConfig {
  std::map<std::string, ApiEndpointSettings> EndpointsConfig;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiNetworkingConfig>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("EndpointsConfig", &ApiNetworkingConfig::EndpointsConfig)
          .optional()};
}

struct ApiCreateContainerConfig {
  bool ArgsEscaped = false;
  bool AttachStderr = false;
  bool AttachStdin = false;
  bool AttachStdout = false;
  std::vector<std::string> Cmd;
  std::string Domainname;
  std::vector<std::string> Entrypoint;
  std::vector<std::string> Env;
  std::vector<std::string> EnvMerge;
  std::map<std::string, ApiEmpty> ExposedPorts;
  ApiHealthConfig Healthcheck;
  ApiHostConfig HostConfig;
  std::string Hostname;
  std::string Image;
  std::map<std::string, std::string> Labels;
  std::string MacAddress;
  std::string Name;
  bool NetworkDisabled = false;
  ApiNetworkingConfig NetworkingConfig;
  std::vector<std::string> OnBuild;
  bool OpenStdin = false;
  std::vector<std::string> Shell;
  bool StdinOnce = false;
  std::string StopSignal;
  int64_t StopTimeout = 0;
  bool Tty = false;
  std::vector<std::string> UnsetEnv;
  bool UnsetEnvAll = false;
  std::string User;
  std::map<std::string, ApiEmpty> Volumes;
  std::string WorkingDir;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiCreateContainerConfig>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("ArgsEscaped", &ApiCreateContainerConfig::ArgsEscaped)
          .optional(),
      json_field("AttachStderr", &ApiCreateContainerConfig::AttachStderr)
          .optional(),
      json_field("AttachStdin", &ApiCreateContainerConfig::AttachStdin)
          .optional(),
      json_field("AttachStdout", &ApiCreateContainerConfig::AttachStdout)
          .optional(),
      json_field("Cmd", &ApiCreateContainerConfig::Cmd).optional(),
      json_field("Domainname", &ApiCreateContainerConfig::Domainname)
          .optional(),
      json_field("Entrypoint", &ApiCreateContainerConfig::Entrypoint)
          .optional(),
      json_field("Env", &ApiCreateContainerConfig::Env).optional(),
      json_field("EnvMerge", &ApiCreateContainerConfig::EnvMerge).optional(),
      json_field("ExposedPorts", &ApiCreateContainerConfig::ExposedPorts)
          .optional(),
      json_field("Healthcheck", &ApiCreateContainerConfig::Healthcheck)
          .optional(),
      json_field("HostConfig", &ApiCreateContainerConfig::HostConfig)
          .optional(),
      json_field("Hostname", &ApiCreateContainerConfig::Hostname).optional(),
      json_field("Image", &ApiCreateContainerConfig::Image).optional(),
      json_field("Labels", &ApiCreateContainerConfig::Labels).optional(),
      json_field("MacAddress", &ApiCreateContainerConfig::MacAddress)
          .optional(),
      json_field("Name", &ApiCreateContainerConfig::Name).optional(),
      json_field("NetworkDisabled", &ApiCreateContainerConfig::NetworkDisabled)
          .optional(),
      json_field("NetworkingConfig",
                 &ApiCreateContainerConfig::NetworkingConfig)
          .optional(),
      json_field("OnBuild", &ApiCreateContainerConfig::OnBuild).optional(),
      json_field("OpenStdin", &ApiCreateContainerConfig::OpenStdin).optional(),
      json_field("Shell", &ApiCreateContainerConfig::Shell).optional(),
      json_field("StdinOnce", &ApiCreateContainerConfig::StdinOnce).optional(),
      json_field("StopSignal", &ApiCreateContainerConfig::StopSignal)
          .optional(),
      json_field("StopTimeout", &ApiCreateContainerConfig::StopTimeout)
          .optional(),
      json_field("Tty", &ApiCreateContainerConfig::Tty).optional(),
      json_field("UnsetEnv", &ApiCreateContainerConfig::UnsetEnv).optional(),
      json_field("UnsetEnvAll", &ApiCreateContainerConfig::UnsetEnvAll)
          .optional(),
      json_field("User", &ApiCreateContainerConfig::User).optional(),
      json_field("Volumes", &ApiCreateContainerConfig::Volumes).optional(),
      json_field("WorkingDir", &ApiCreateContainerConfig::WorkingDir)
          .optional()};
}

struct ApiStopContainerConfig {
  std::optional<int> timeout = std::nullopt;
  bool ignore{false};
};

struct ApiRemoveContainerConfig {
  std::optional<int> timeout = std::nullopt;
  bool force{false};
  bool associated_volumes{false};
  bool link{false}; /* Compat/Docker only */
  bool ignore{false};
  bool depend{false}; /* Libpod only */
  bool anonymous_volumes{false}; /* Compat/Docker only */
};

struct ApiContainerRemovedResponse {
  std::string url;
  std::optional<ApiContainerOpsResponse> error = std::nullopt;
  bool removed{false};
};


struct ApiImagesExist {
  std::optional<ApiContainerOpsResponse> error = std::nullopt;
  std::string url;
  bool exist{false};
};

struct ApiContainerStoppedResponse {
  std::optional<ApiContainerOpsResponse> error = std::nullopt;
  std::string url;
  bool stopped{false};
};


struct ApiStartContainerResponse {
  static constexpr uint8_t container_started_value = (1u << 2);
  static constexpr uint8_t container_running_value = (1u << 3);
  std::optional<ApiContainerOpsResponse> error = std::nullopt;
  std::string url;
  uint8_t field_bit = 0;

  inline bool started() noexcept {
    return (field_bit & container_started_value) != 0;
  }
  inline bool running() noexcept {
    return (field_bit & container_running_value) != 0;
  }
};

struct ApiContainerExistsResponse {
  std::optional<ApiContainerOpsResponse> error = std::nullopt;
  std::string url;
  bool exist{false};
};


struct ApiContainerUpdateRequest {
  std::vector<ApiThrottleDevice> BlkioDeviceReadBps;
  std::vector<ApiThrottleDevice> BlkioDeviceReadIOps;
  std::vector<ApiThrottleDevice> BlkioDeviceWriteBps;
  std::vector<ApiThrottleDevice> BlkioDeviceWriteIOps;
  uint16_t BlkioWeight = 0;
  std::vector<ApiWeightDevice> BlkioWeightDevice;
  std::string CgroupParent; // Applicable to UNIX platforms
  int64_t CpuCount = 0;     // Applicable to Windows
  int64_t CpuPercent = 0;
  int64_t CpuPeriod = 0;
  int64_t CpuQuota = 0;
  int64_t CpuRealtimePeriod = 0;
  int64_t CpuRealtimeRuntime = 0;
  int64_t CpuShares = 0; // Applicable to all platforms
  std::string CpusetCpus;
  std::string CpusetMems;
  std::vector<std::string> DeviceCgroupRules;
  std::vector<ApiDeviceMapping> Devices;
  uint64_t IOMaximumBandwidth = 0;
  uint64_t IOMaximumIOps = 0;
  int64_t Memory = 0;
  int64_t MemoryReservation = 0;
  int64_t MemorySwap = 0;
  int64_t MemorySwappiness = 0;
  int64_t NanoCpus = 0;
  bool OomKillDisable = false;
  int64_t PidsLimit = 0;
  ApiRestartPolicy RestartPolicy;
  std::vector<ApiUlimit> Ulimits;
};
constexpr auto _CDY_to_json_schema(
    ::CDY::utils::json_tag<ApiContainerUpdateRequest>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("BlkioDeviceReadBps",
                 &ApiContainerUpdateRequest::BlkioDeviceReadBps)
          .optional(),
      json_field("BlkioDeviceReadIOps",
                 &ApiContainerUpdateRequest::BlkioDeviceReadIOps)
          .optional(),
      json_field("BlkioDeviceWriteBps",
                 &ApiContainerUpdateRequest::BlkioDeviceWriteBps)
          .optional(),
      json_field("BlkioDeviceWriteIOps",
                 &ApiContainerUpdateRequest::BlkioDeviceWriteIOps)
          .optional(),
      json_field("BlkioWeight", &ApiContainerUpdateRequest::BlkioWeight)
          .optional(),
      json_field("BlkioWeightDevice",
                 &ApiContainerUpdateRequest::BlkioWeightDevice)
          .optional(),
      json_field("CgroupParent", &ApiContainerUpdateRequest::CgroupParent)
          .optional(),
      json_field("CpuCount", &ApiContainerUpdateRequest::CpuCount).optional(),
      json_field("CpuPercent", &ApiContainerUpdateRequest::CpuPercent)
          .optional(),
      json_field("CpuPeriod", &ApiContainerUpdateRequest::CpuPeriod).optional(),
      json_field("CpuQuota", &ApiContainerUpdateRequest::CpuQuota).optional(),
      json_field("CpuRealtimePeriod",
                 &ApiContainerUpdateRequest::CpuRealtimePeriod)
          .optional(),
      json_field("CpuRealtimeRuntime",
                 &ApiContainerUpdateRequest::CpuRealtimeRuntime)
          .optional(),
      json_field("CpuShares", &ApiContainerUpdateRequest::CpuShares).optional(),
      json_field("CpusetCpus", &ApiContainerUpdateRequest::CpusetCpus)
          .optional(),
      json_field("CpusetMems", &ApiContainerUpdateRequest::CpusetMems)
          .optional(),
      json_field("DeviceCgroupRules",
                 &ApiContainerUpdateRequest::DeviceCgroupRules)
          .optional(),
      json_field("Devices", &ApiContainerUpdateRequest::Devices).optional(),
      json_field("IOMaximumBandwidth",
                 &ApiContainerUpdateRequest::IOMaximumBandwidth)
          .optional(),
      json_field("IOMaximumIOps", &ApiContainerUpdateRequest::IOMaximumIOps)
          .optional(),
      json_field("Memory", &ApiContainerUpdateRequest::Memory).optional(),
      json_field("MemoryReservation",
                 &ApiContainerUpdateRequest::MemoryReservation)
          .optional(),
      json_field("MemorySwap", &ApiContainerUpdateRequest::MemorySwap)
          .optional(),
      json_field("MemorySwappiness",
                 &ApiContainerUpdateRequest::MemorySwappiness)
          .optional(),
      json_field("NanoCpus", &ApiContainerUpdateRequest::NanoCpus).optional(),
      json_field("OomKillDisable", &ApiContainerUpdateRequest::OomKillDisable)
          .optional(),
      json_field("PidsLimit", &ApiContainerUpdateRequest::PidsLimit).optional(),
      json_field("RestartPolicy", &ApiContainerUpdateRequest::RestartPolicy)
          .optional(),
      json_field("Ulimits", &ApiContainerUpdateRequest::Ulimits).optional()};
}

struct ApiIPAMConfig {
  std::map<std::string, std::string> AuxiliaryAddresses;
  std::string Gateway;
  std::string IPRange;
  std::string Subnet;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiIPAMConfig>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("AuxiliaryAddresses", &ApiIPAMConfig::AuxiliaryAddresses)
          .optional(),
      json_field("Gateway", &ApiIPAMConfig::Gateway).optional(),
      json_field("IPRange", &ApiIPAMConfig::IPRange).optional(),
      json_field("Subnet", &ApiIPAMConfig::Subnet).optional()};
}

struct ApiIPAM {
  std::vector<ApiIPAMConfig> Config;
  std::string Driver;
  std::map<std::string, std::string> Options;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ApiIPAM>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{json_field("Config", &ApiIPAM::Config).optional(),
                     json_field("Driver", &ApiIPAM::Driver).optional(),
                     json_field("Options", &ApiIPAM::Options).optional()};
}

struct ApiCreateRequest {
  bool Attachable = false;
  bool ConfigOnly = false;
  std::string Driver;
  bool EnableIPv4 = false;
  bool EnableIPv6 = false;
  ApiIPAM IPAM;
  bool Ingress = false;
  bool Internal = false;
  std::map<std::string, std::string> Labels;
  std::string Name;
  std::map<std::string, std::string> Options;
  std::string Scope;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiCreateRequest>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("Attachable", &ApiCreateRequest::Attachable).optional(),
      json_field("ConfigOnly", &ApiCreateRequest::ConfigOnly).optional(),
      json_field("Driver", &ApiCreateRequest::Driver).optional(),
      json_field("EnableIPv4", &ApiCreateRequest::EnableIPv4).optional(),
      json_field("EnableIPv6", &ApiCreateRequest::EnableIPv6).optional(),
      json_field("IPAM", &ApiCreateRequest::IPAM).optional(),
      json_field("Ingress", &ApiCreateRequest::Ingress).optional(),
      json_field("Internal", &ApiCreateRequest::Internal).optional(),
      json_field("Labels", &ApiCreateRequest::Labels).optional(),
      json_field("Name", &ApiCreateRequest::Name).optional(),
      json_field("Options", &ApiCreateRequest::Options).optional(),
      json_field("Scope", &ApiCreateRequest::Scope).optional()};
}

struct ApiConfig {
  bool ArgsEscaped = false;
  bool AttachStderr = false;
  bool AttachStdin = false;
  bool AttachStdout = false;
  std::vector<std::string> Cmd;
  std::string Domainname;
  std::vector<std::string> Entrypoint;
  std::vector<std::string> Env;
  std::map<std::string, ApiEmpty> ExposedPorts;
  ApiHealthConfig Healthcheck;
  std::string Hostname;
  std::string Image;
  std::map<std::string, std::string> Labels;
  bool NetworkDisabled = false;
  std::vector<std::string> OnBuild;
  bool OpenStdin = false;
  std::vector<std::string> Shell;
  bool StdinOnce = false;
  std::string StopSignal;
  int64_t StopTimeout = 0;
  bool Tty = false;
  std::string User;
  std::map<std::string, ApiEmpty> Volumes;
  std::string WorkingDir;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ApiConfig>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("ArgsEscaped", &ApiConfig::ArgsEscaped).optional(),
      json_field("AttachStderr", &ApiConfig::AttachStderr).optional(),
      json_field("AttachStdin", &ApiConfig::AttachStdin).optional(),
      json_field("AttachStdout", &ApiConfig::AttachStdout).optional(),
      json_field("Cmd", &ApiConfig::Cmd).optional(),
      json_field("Domainname", &ApiConfig::Domainname).optional(),
      json_field("Entrypoint", &ApiConfig::Entrypoint).optional(),
      json_field("Env", &ApiConfig::Env).optional(),
      json_field("ExposedPorts", &ApiConfig::ExposedPorts).optional(),
      json_field("Healthcheck", &ApiConfig::Healthcheck).optional(),
      json_field("Hostname", &ApiConfig::Hostname).optional(),
      json_field("Image", &ApiConfig::Image).optional(),
      json_field("Labels", &ApiConfig::Labels).optional(),
      json_field("NetworkDisabled", &ApiConfig::NetworkDisabled).optional(),
      json_field("OnBuild", &ApiConfig::OnBuild).optional(),
      json_field("OpenStdin", &ApiConfig::OpenStdin).optional(),
      json_field("Shell", &ApiConfig::Shell).optional(),
      json_field("StdinOnce", &ApiConfig::StdinOnce).optional(),
      json_field("StopSignal", &ApiConfig::StopSignal).optional(),
      json_field("StopTimeout", &ApiConfig::StopTimeout).optional(),
      json_field("Tty", &ApiConfig::Tty).optional(),
      json_field("User", &ApiConfig::User).optional(),
      json_field("Volumes", &ApiConfig::Volumes).optional(),
      json_field("WorkingDir", &ApiConfig::WorkingDir).optional()};
}

struct ApiDriverData {
  std::map<std::string, std::string>
      Data;         // Low-level storage metadata, provided as key/value pairs.
  std::string Name; // Name of the storage driver.
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiDriverData>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{json_field("Data", &ApiDriverData::Data).optional(),
                     json_field("Name", &ApiDriverData::Name).optional()};
}

struct ApiMountPoint {
  std::string Destination; // Destination is the path relative to the container
                           // root (`/`) where the
  std::string Driver; // Driver is the volume driver used to create the volume
                      // (if it is a volume).
  std::string Mode; // Mode is a comma separated list of options supplied by the
                    // user when
  std::string Name; // Name is the name reference to the underlying data defined
                    // by `Source`
  std::string Propagation;
  bool RW =
      false; // RW indicates whether the mount is mounted writable (read-write).
  std::string Source; // Source is the source location of the mount.
  std::string Type;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiMountPoint>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("Destination", &ApiMountPoint::Destination).optional(),
      json_field("Driver", &ApiMountPoint::Driver).optional(),
      json_field("Mode", &ApiMountPoint::Mode).optional(),
      json_field("Name", &ApiMountPoint::Name).optional(),
      json_field("Propagation", &ApiMountPoint::Propagation).optional(),
      json_field("RW", &ApiMountPoint::RW).optional(),
      json_field("Source", &ApiMountPoint::Source).optional(),
      json_field("Type", &ApiMountPoint::Type).optional()};
}

struct ApiNetworkSettings {
  std::map<std::string, ApiEndpointSettings> Networks;
  std::map<std::string, std::vector<ApiPortBinding>> Ports;
  std::string SandboxID;
  std::string SandboxKey;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiNetworkSettings>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("Networks", &ApiNetworkSettings::Networks).optional(),
      json_field("Ports", &ApiNetworkSettings::Ports).optional(),
      json_field("SandboxID", &ApiNetworkSettings::SandboxID).optional(),
      json_field("SandboxKey", &ApiNetworkSettings::SandboxKey).optional()};
}

struct ApiHealthcheckResult {
  std::string End;
  int64_t ExitCode = 0;
  std::string Output;
  std::string Start;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiHealthcheckResult>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("End", &ApiHealthcheckResult::End).optional(),
      json_field("ExitCode", &ApiHealthcheckResult::ExitCode).optional(),
      json_field("Output", &ApiHealthcheckResult::Output).optional(),
      json_field("Start", &ApiHealthcheckResult::Start).optional()};
}

struct ApiHealth {
  int64_t FailingStreak = 0;
  std::vector<ApiHealthcheckResult> Log;
  std::string Status;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ApiHealth>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("FailingStreak", &ApiHealth::FailingStreak).optional(),
      json_field("Log", &ApiHealth::Log).optional(),
      json_field("Status", &ApiHealth::Status).optional()};
}

struct ApiState {
  bool Dead = false;
  std::string Error;
  int64_t ExitCode = 0;
  std::string FinishedAt;
  ApiHealth Health;
  bool OOMKilled = false;
  bool Paused = false;
  int64_t Pid = 0;
  bool Restarting = false;
  bool Running = false;
  std::string StartedAt;
  std::string Status;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ApiState>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{json_field("Dead", &ApiState::Dead).optional(),
                     json_field("Error", &ApiState::Error).optional(),
                     json_field("ExitCode", &ApiState::ExitCode).optional(),
                     json_field("FinishedAt", &ApiState::FinishedAt).optional(),
                     json_field("Health", &ApiState::Health).optional(),
                     json_field("OOMKilled", &ApiState::OOMKilled).optional(),
                     json_field("Paused", &ApiState::Paused).optional(),
                     json_field("Pid", &ApiState::Pid).optional(),
                     json_field("Restarting", &ApiState::Restarting).optional(),
                     json_field("Running", &ApiState::Running).optional(),
                     json_field("StartedAt", &ApiState::StartedAt).optional(),
                     json_field("Status", &ApiState::Status).optional()};
}

struct ApiInspectResponse {
  std::string AppArmorProfile;
  std::vector<std::string> Args;
  ApiConfig Config;
  std::string Created;
  std::string Driver;
  std::vector<std::string> ExecIDs;
  ApiDriverData GraphDriver;
  ApiHostConfig HostConfig;
  std::string HostnamePath;
  std::string HostsPath;
  std::string Id;
  std::string Image;
  std::string LogPath;
  std::string MountLabel;
  std::vector<ApiMountPoint> Mounts;
  std::string Name;
  ApiNetworkSettings NetworkSettings;
  std::string Path;
  std::string Platform;
  std::string ProcessLabel;
  std::string ResolvConfPath;
  int64_t RestartCount = 0;
  int64_t SizeRootFs = 0;
  int64_t SizeRw = 0;
  ApiState State;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiInspectResponse>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("AppArmorProfile", &ApiInspectResponse::AppArmorProfile)
          .optional(),
      json_field("Args", &ApiInspectResponse::Args).optional(),
      json_field("Config", &ApiInspectResponse::Config).optional(),
      json_field("Created", &ApiInspectResponse::Created).optional(),
      json_field("Driver", &ApiInspectResponse::Driver).optional(),
      json_field("ExecIDs", &ApiInspectResponse::ExecIDs).optional(),
      json_field("GraphDriver", &ApiInspectResponse::GraphDriver).optional(),
      json_field("HostConfig", &ApiInspectResponse::HostConfig).optional(),
      json_field("HostnamePath", &ApiInspectResponse::HostnamePath).optional(),
      json_field("HostsPath", &ApiInspectResponse::HostsPath).optional(),
      json_field("Id", &ApiInspectResponse::Id).optional(),
      json_field("Image", &ApiInspectResponse::Image).optional(),
      json_field("LogPath", &ApiInspectResponse::LogPath).optional(),
      json_field("MountLabel", &ApiInspectResponse::MountLabel).optional(),
      json_field("Mounts", &ApiInspectResponse::Mounts).optional(),
      json_field("Name", &ApiInspectResponse::Name).optional(),
      json_field("NetworkSettings", &ApiInspectResponse::NetworkSettings)
          .optional(),
      json_field("Path", &ApiInspectResponse::Path).optional(),
      json_field("Platform", &ApiInspectResponse::Platform).optional(),
      json_field("ProcessLabel", &ApiInspectResponse::ProcessLabel).optional(),
      json_field("ResolvConfPath", &ApiInspectResponse::ResolvConfPath)
          .optional(),
      json_field("RestartCount", &ApiInspectResponse::RestartCount).optional(),
      json_field("SizeRootFs", &ApiInspectResponse::SizeRootFs).optional(),
      json_field("SizeRw", &ApiInspectResponse::SizeRw).optional(),
      json_field("State", &ApiInspectResponse::State).optional()};
}

struct ApiEndpointResource {
  std::string EndpointID;  // endpoint ID
  std::string IPv4Address; // IPv4 address
  std::string IPv6Address; // IPv6 address
  std::string MacAddress;  // mac address
  std::string Name;        // name
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiEndpointResource>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("EndpointID", &ApiEndpointResource::EndpointID).optional(),
      json_field("IPv4Address", &ApiEndpointResource::IPv4Address).optional(),
      json_field("IPv6Address", &ApiEndpointResource::IPv6Address).optional(),
      json_field("MacAddress", &ApiEndpointResource::MacAddress).optional(),
      json_field("Name", &ApiEndpointResource::Name).optional()};
}

struct ApiInspect {
  bool Attachable = false; // Whether a global / swarm scope network is manually
                           // attachable by regular
  bool ConfigOnly = false; // Whether the network is a config-only network.
                           // Config-only networks are
  std::map<std::string, ApiEndpointResource>
      Containers;      // Contains endpoints attached to the network.
  std::string Created; // Date and time at which the network was created in
  std::string Driver; // The name of the driver used to create the network (e.g.
                      // `bridge`,
  bool EnableIPv4 = false; // Whether the network was created with IPv4 enabled.
  bool EnableIPv6 = false; // Whether the network was created with IPv6 enabled.
  ApiIPAM IPAM;
  std::string Id; // ID that uniquely identifies a network on a single machine.
  bool Ingress = false; // Whether the network is providing the routing-mesh for
                        // the swarm cluster.
  bool Internal =
      false; // Whether the network is created to only allow internal networking
  std::map<std::string, std::string>
      Labels;       // Metadata specific to the network being created.
  std::string Name; // Name of the network.
  std::map<std::string, std::string>
      Options;       // Network-specific options uses when creating the network.
  std::string Scope; // The level at which the network exists (e.g. `swarm` for
                     // cluster-wide
  std::map<std::string, ApiEmpty>
      Services; // List of services using the network. This field is only
                // present for
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiInspect>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("Attachable", &ApiInspect::Attachable).optional(),
      json_field("ConfigOnly", &ApiInspect::ConfigOnly).optional(),
      json_field("Containers", &ApiInspect::Containers).optional(),
      json_field("Created", &ApiInspect::Created).optional(),
      json_field("Driver", &ApiInspect::Driver).optional(),
      json_field("EnableIPv4", &ApiInspect::EnableIPv4).optional(),
      json_field("EnableIPv6", &ApiInspect::EnableIPv6).optional(),
      json_field("IPAM", &ApiInspect::IPAM).optional(),
      json_field("Id", &ApiInspect::Id).optional(),
      json_field("Ingress", &ApiInspect::Ingress).optional(),
      json_field("Internal", &ApiInspect::Internal).optional(),
      json_field("Labels", &ApiInspect::Labels).optional(),
      json_field("Name", &ApiInspect::Name).optional(),
      json_field("Options", &ApiInspect::Options).optional(),
      json_field("Scope", &ApiInspect::Scope).optional(),
      json_field("Services", &ApiInspect::Services).optional()};
}

struct ApiSummary {
  int64_t Containers = 0; // Number of containers using this image. Includes
                          // both stopped and running
  int64_t Created =
      0; // Date and time at which the image was created as a Unix timestamp
  std::string Id; // ID is the content-addressable ID of an image.
  std::map<std::string, std::string> Labels; // User-defined key/value metadata.
  std::string ParentId;                      // ID of the parent image.
  std::vector<std::string> RepoDigests; // List of content-addressable digests
                                        // of locally available image manifests
  std::vector<std::string> RepoTags;    // List of image names/tags in the local
                                        // image cache that reference this
  int64_t SharedSize = 0; // Total size of image layers that are shared between
                          // this image and other
  int64_t Size =
      0; // Total size of the image including all layers it is composed of.
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiSummary>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("Containers", &ApiSummary::Containers).optional(),
      json_field("Created", &ApiSummary::Created).optional(),
      json_field("Id", &ApiSummary::Id).optional(),
      json_field("Labels", &ApiSummary::Labels).optional(),
      json_field("ParentId", &ApiSummary::ParentId).optional(),
      json_field("RepoDigests", &ApiSummary::RepoDigests).optional(),
      json_field("RepoTags", &ApiSummary::RepoTags).optional(),
      json_field("SharedSize", &ApiSummary::SharedSize).optional(),
      json_field("Size", &ApiSummary::Size).optional()};
}

struct ApiAuthConfig {
  std::string auth;
  std::string email; // Email is an optional value associated with the username.
  std::string
      identitytoken; // IdentityToken is used to authenticate the user and get
  std::string password;
  std::string
      registrytoken; // RegistryToken is a bearer token to be sent to a registry
  std::string serveraddress;
  std::string username;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiAuthConfig>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("auth", &ApiAuthConfig::auth).optional(),
      json_field("email", &ApiAuthConfig::email).optional(),
      json_field("identitytoken", &ApiAuthConfig::identitytoken).optional(),
      json_field("password", &ApiAuthConfig::password).optional(),
      json_field("registrytoken", &ApiAuthConfig::registrytoken).optional(),
      json_field("serveraddress", &ApiAuthConfig::serveraddress).optional(),
      json_field("username", &ApiAuthConfig::username).optional()};
}

// ---- [HAND-WRITTEN] responses the swagger leaves untyped
// ------------------------
struct ApiNetworkCreateResponse {
  std::string Id;
  std::string Warning;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiNetworkCreateResponse>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("Id", &ApiNetworkCreateResponse::Id).optional(),
      json_field("Warning", &ApiNetworkCreateResponse::Warning).optional()};
}

struct ApiWaitError {
  std::string Message;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiWaitError>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{json_field("Message", &ApiWaitError::Message).optional()};
}

struct ApiWaitResponse {
  int64_t StatusCode = 0;
  ApiWaitError Error;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiWaitResponse>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("StatusCode", &ApiWaitResponse::StatusCode).optional(),
      json_field("Error", &ApiWaitResponse::Error).optional()};
}

struct ApiVersionResponse {
  std::string Version;
  std::string ApiVersion;
  std::string MinAPIVersion;
  std::string GitCommit;
  std::string GoVersion;
  std::string Os;
  std::string Arch;
  std::string KernelVersion;
  std::string BuildTime;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiVersionResponse>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("Version", &ApiVersionResponse::Version).optional(),
      json_field("ApiVersion", &ApiVersionResponse::ApiVersion).optional(),
      json_field("MinAPIVersion", &ApiVersionResponse::MinAPIVersion)
          .optional(),
      json_field("GitCommit", &ApiVersionResponse::GitCommit).optional(),
      json_field("GoVersion", &ApiVersionResponse::GoVersion).optional(),
      json_field("Os", &ApiVersionResponse::Os).optional(),
      json_field("Arch", &ApiVersionResponse::Arch).optional(),
      json_field("KernelVersion", &ApiVersionResponse::KernelVersion)
          .optional(),
      json_field("BuildTime", &ApiVersionResponse::BuildTime).optional()};
}

struct ApiInfoResponse {
  std::string ID;
  std::string Driver;
  std::string ServerVersion;
  std::string OperatingSystem;
  std::string OSType;
  std::string KernelVersion;
  std::string Architecture;
  std::string CgroupDriver;
  std::string CgroupVersion;
  std::string DockerRootDir;
  int64_t Containers = 0;
  int64_t ContainersRunning = 0;
  int64_t ContainersPaused = 0;
  int64_t ContainersStopped = 0;
  int64_t Images = 0;
  int64_t NCPU = 0;
  int64_t MemTotal = 0;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiInfoResponse>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("ID", &ApiInfoResponse::ID).optional(),
      json_field("Driver", &ApiInfoResponse::Driver).optional(),
      json_field("ServerVersion", &ApiInfoResponse::ServerVersion).optional(),
      json_field("OperatingSystem", &ApiInfoResponse::OperatingSystem)
          .optional(),
      json_field("OSType", &ApiInfoResponse::OSType).optional(),
      json_field("KernelVersion", &ApiInfoResponse::KernelVersion).optional(),
      json_field("Architecture", &ApiInfoResponse::Architecture).optional(),
      json_field("CgroupDriver", &ApiInfoResponse::CgroupDriver).optional(),
      json_field("CgroupVersion", &ApiInfoResponse::CgroupVersion).optional(),
      json_field("DockerRootDir", &ApiInfoResponse::DockerRootDir).optional(),
      json_field("Containers", &ApiInfoResponse::Containers).optional(),
      json_field("ContainersRunning", &ApiInfoResponse::ContainersRunning)
          .optional(),
      json_field("ContainersPaused", &ApiInfoResponse::ContainersPaused)
          .optional(),
      json_field("ContainersStopped", &ApiInfoResponse::ContainersStopped)
          .optional(),
      json_field("Images", &ApiInfoResponse::Images).optional(),
      json_field("NCPU", &ApiInfoResponse::NCPU).optional(),
      json_field("MemTotal", &ApiInfoResponse::MemTotal).optional()};
}

// GET /containers/{id}/stats?stream=true -> newline-delimited JSON, one object
// per tick (JSON keys are snake_case, so member names are too). blkio_stats is
// not mapped.
struct ApiCpuUsage {
  uint64_t total_usage = 0;
  std::vector<uint64_t> percpu_usage;
  uint64_t usage_in_kernelmode = 0;
  uint64_t usage_in_usermode = 0;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiCpuUsage>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("total_usage", &ApiCpuUsage::total_usage).optional(),
      json_field("percpu_usage", &ApiCpuUsage::percpu_usage).optional(),
      json_field("usage_in_kernelmode", &ApiCpuUsage::usage_in_kernelmode)
          .optional(),
      json_field("usage_in_usermode", &ApiCpuUsage::usage_in_usermode)
          .optional()};
}

struct ApiCpuStats {
  ApiCpuUsage cpu_usage;
  uint64_t system_cpu_usage = 0;
  uint32_t online_cpus = 0;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiCpuStats>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("cpu_usage", &ApiCpuStats::cpu_usage).optional(),
      json_field("system_cpu_usage", &ApiCpuStats::system_cpu_usage).optional(),
      json_field("online_cpus", &ApiCpuStats::online_cpus).optional()};
}

struct ApiMemoryStats {
  uint64_t usage = 0;
  uint64_t max_usage = 0;
  uint64_t limit = 0;
  std::map<std::string, uint64_t> stats;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiMemoryStats>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("usage", &ApiMemoryStats::usage).optional(),
      json_field("max_usage", &ApiMemoryStats::max_usage).optional(),
      json_field("limit", &ApiMemoryStats::limit).optional(),
      json_field("stats", &ApiMemoryStats::stats).optional()};
}

struct ApiNetStats {
  uint64_t rx_bytes = 0;
  uint64_t rx_packets = 0;
  uint64_t rx_errors = 0;
  uint64_t rx_dropped = 0;
  uint64_t tx_bytes = 0;
  uint64_t tx_packets = 0;
  uint64_t tx_errors = 0;
  uint64_t tx_dropped = 0;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiNetStats>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("rx_bytes", &ApiNetStats::rx_bytes).optional(),
      json_field("rx_packets", &ApiNetStats::rx_packets).optional(),
      json_field("rx_errors", &ApiNetStats::rx_errors).optional(),
      json_field("rx_dropped", &ApiNetStats::rx_dropped).optional(),
      json_field("tx_bytes", &ApiNetStats::tx_bytes).optional(),
      json_field("tx_packets", &ApiNetStats::tx_packets).optional(),
      json_field("tx_errors", &ApiNetStats::tx_errors).optional(),
      json_field("tx_dropped", &ApiNetStats::tx_dropped).optional()};
}

struct ApiPidsStats {
  uint64_t current = 0;
  uint64_t limit = 0;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiPidsStats>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{json_field("current", &ApiPidsStats::current).optional(),
                     json_field("limit", &ApiPidsStats::limit).optional()};
}

struct ApiContainerStatsEntry {
  std::string read;
  std::string preread;
  std::string name;
  std::string id;
  ApiPidsStats pids_stats;
  ApiCpuStats cpu_stats;
  ApiCpuStats precpu_stats;
  ApiMemoryStats memory_stats;
  std::map<std::string, ApiNetStats> networks;
};
constexpr auto
_CDY_to_json_schema(::CDY::utils::json_tag<ApiContainerStatsEntry>) noexcept {
  using namespace ::CDY::utils;
  return json_schema{
      json_field("read", &ApiContainerStatsEntry::read).optional(),
      json_field("preread", &ApiContainerStatsEntry::preread).optional(),
      json_field("name", &ApiContainerStatsEntry::name).optional(),
      json_field("id", &ApiContainerStatsEntry::id).optional(),
      json_field("pids_stats", &ApiContainerStatsEntry::pids_stats).optional(),
      json_field("cpu_stats", &ApiContainerStatsEntry::cpu_stats).optional(),
      json_field("precpu_stats", &ApiContainerStatsEntry::precpu_stats)
          .optional(),
      json_field("memory_stats", &ApiContainerStatsEntry::memory_stats)
          .optional(),
      json_field("networks", &ApiContainerStatsEntry::networks).optional()};
}

// ---- Readable aliases for the swagger's generic names
// ---------------------------
using ApiNetworkCreateRequest = ApiCreateRequest; // POST /networks/create body
using ApiNetworkInspectResponse = ApiInspect;     // GET  /networks/{id}
using ApiImageSummary = ApiSummary;               // GET  /images/json item
using ApiContainerConfig = ApiConfig;             // InspectResponse.Config

// ---- Entry points
// ----------------------------------------------------------------
//  POST /containers/create?name=<id>  body ApiCreateContainerConfig ->
//  ApiContainerCreateResponse POST /containers/{id}/update       body
//  ApiContainerUpdateRequest GET  /containers/{id}/json         ->
//  ApiInspectResponse POST /containers/{id}/wait         -> ApiWaitResponse
//  POST /networks/create              body ApiNetworkCreateRequest ->
//  ApiNetworkCreateResponse GET  /networks/{id}                ->
//  ApiNetworkInspectResponse GET  /images/json                  ->
//  std::vector<ApiImageSummary> POST /images/create                header
//  X-Registry-Auth = base64(json_dump(ApiAuthConfig)) GET  /version ->
//  ApiVersionResponse   GET /info -> ApiInfoResponse
//
// Unmapped free-form fields (dropped): ApiMount.ClusterOptions,
// ApiMount.ImageOptions, ApiHostConfig.DeviceRequests,
// ApiContainerUpdateRequest.DeviceRequests, ApiCreateRequest.ConfigFrom,
// ApiInspectResponse.ImageManifestDescriptor, ApiInspectResponse.Storage,
// ApiInspect.ConfigFrom, ApiInspect.Peers, ApiInspect.Status,
// ApiSummary.Descriptor, ApiSummary.Manifests

} // namespace CDY::container_api::types

#endif /* CDY_CONTAINER_API_TYPES_PODMAN */