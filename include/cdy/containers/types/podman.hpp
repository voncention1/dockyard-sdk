#pragma once
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>
#include <cdy/wrappers/json/json.hpp>

namespace CDY::container_api::types::podman {

// ========== IMPORTANT OPENAPI MODELS ===========
struct ErrorModel {
    std::optional<std::string> cause;
    std::optional<std::string> message;
    std::optional<std::int64_t> response;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ErrorModel>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("cause", &ErrorModel::cause),
        ::CDY::utils::json_field("message", &ErrorModel::message),
        ::CDY::utils::json_field("response", &ErrorModel::response)
    };
}

// ===============================================


struct TypeBlock {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TypeBlock>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct TypeMount {
    std::optional<std::string> FsType;
    std::optional<std::vector<std::string>> MountFlags;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TypeMount>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("FsType", &TypeMount::FsType),
        ::CDY::utils::json_field("MountFlags", &TypeMount::MountFlags)
    };
}

struct AccessMode {
    std::optional<::CDY::container_api::types::podman::TypeBlock> BlockVolume;
    std::optional<::CDY::container_api::types::podman::TypeMount> MountVolume;
    std::optional<std::string> Scope;
    std::optional<std::string> Sharing;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<AccessMode>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("BlockVolume", &AccessMode::BlockVolume),
        ::CDY::utils::json_field("MountVolume", &AccessMode::MountVolume),
        ::CDY::utils::json_field("Scope", &AccessMode::Scope),
        ::CDY::utils::json_field("Sharing", &AccessMode::Sharing)
    };
}

struct Address {
    std::optional<std::string> Addr;
    std::optional<std::int64_t> PrefixLength;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Address>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Addr", &Address::Addr),
        ::CDY::utils::json_field("PrefixLength", &Address::PrefixLength)
    };
}

struct ArtifactAddReport {
    std::optional<std::string> ArtifactDigest;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ArtifactAddReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ArtifactDigest", &ArtifactAddReport::ArtifactDigest)
    };
}

struct Platform {
    std::optional<std::string> architecture;
    std::optional<std::string> os;
    std::optional<std::vector<std::string>> os_features;
    std::optional<std::string> os_version;
    std::optional<std::string> variant;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Platform>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("architecture", &Platform::architecture),
        ::CDY::utils::json_field("os", &Platform::os),
        ::CDY::utils::json_field("os.features", &Platform::os_features),
        ::CDY::utils::json_field("os.version", &Platform::os_version),
        ::CDY::utils::json_field("variant", &Platform::variant)
    };
}

struct Descriptor {
    std::optional<std::map<std::string, std::string>> annotations;
    std::optional<std::string> artifactType;
    std::optional<std::string> data;
    std::optional<std::string> digest;
    std::optional<std::string> mediaType;
    std::optional<::CDY::container_api::types::podman::Platform> platform;
    std::optional<std::int64_t> size;
    std::optional<std::vector<std::string>> urls;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Descriptor>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("annotations", &Descriptor::annotations),
        ::CDY::utils::json_field("artifactType", &Descriptor::artifactType),
        ::CDY::utils::json_field("data", &Descriptor::data),
        ::CDY::utils::json_field("digest", &Descriptor::digest),
        ::CDY::utils::json_field("mediaType", &Descriptor::mediaType),
        ::CDY::utils::json_field("platform", &Descriptor::platform),
        ::CDY::utils::json_field("size", &Descriptor::size),
        ::CDY::utils::json_field("urls", &Descriptor::urls)
    };
}

struct OCI1 {
    std::optional<std::map<std::string, std::string>> annotations;
    std::optional<std::string> artifactType;
    std::optional<::CDY::container_api::types::podman::Descriptor> config;
    std::optional<std::vector<::CDY::container_api::types::podman::Descriptor>> layers;
    std::optional<std::string> mediaType;
    std::optional<std::int64_t> schemaVersion;
    std::optional<::CDY::container_api::types::podman::Descriptor> subject;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<OCI1>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("annotations", &OCI1::annotations),
        ::CDY::utils::json_field("artifactType", &OCI1::artifactType),
        ::CDY::utils::json_field("config", &OCI1::config),
        ::CDY::utils::json_field("layers", &OCI1::layers),
        ::CDY::utils::json_field("mediaType", &OCI1::mediaType),
        ::CDY::utils::json_field("schemaVersion", &OCI1::schemaVersion),
        ::CDY::utils::json_field("subject", &OCI1::subject)
    };
}

struct ArtifactInspectReport {
    std::optional<std::string> Digest;
    std::optional<::CDY::container_api::types::podman::OCI1> Manifest;
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ArtifactInspectReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Digest", &ArtifactInspectReport::Digest),
        ::CDY::utils::json_field("Manifest", &ArtifactInspectReport::Manifest),
        ::CDY::utils::json_field("Name", &ArtifactInspectReport::Name)
    };
}

struct ArtifactListReport {
    std::optional<std::string> Digest;
    std::optional<::CDY::container_api::types::podman::OCI1> Manifest;
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ArtifactListReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Digest", &ArtifactListReport::Digest),
        ::CDY::utils::json_field("Manifest", &ArtifactListReport::Manifest),
        ::CDY::utils::json_field("Name", &ArtifactListReport::Name)
    };
}

struct ArtifactPullProgress {
    std::optional<std::uint64_t> current;
    std::optional<std::string> progressComponentID;
    std::optional<std::string> status;
    std::optional<std::int64_t> total;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ArtifactPullProgress>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("current", &ArtifactPullProgress::current),
        ::CDY::utils::json_field("progressComponentID", &ArtifactPullProgress::progressComponentID),
        ::CDY::utils::json_field("status", &ArtifactPullProgress::status),
        ::CDY::utils::json_field("total", &ArtifactPullProgress::total)
    };
}

struct ArtifactPullReport {
    std::optional<std::string> ArtifactDigest;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ArtifactPullReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ArtifactDigest", &ArtifactPullReport::ArtifactDigest)
    };
}

struct ArtifactPushReport {
    std::optional<std::string> ArtifactDigest;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ArtifactPushReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ArtifactDigest", &ArtifactPushReport::ArtifactDigest)
    };
}

struct ArtifactRemoveReport {
    std::optional<std::vector<std::string>> ArtifactDigests;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ArtifactRemoveReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ArtifactDigests", &ArtifactRemoveReport::ArtifactDigests)
    };
}

struct ArtifactVolume {
    std::optional<std::string> destination;
    std::optional<std::string> digest;
    std::optional<std::string> name;
    std::optional<std::string> source;
    std::optional<std::string> title;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ArtifactVolume>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("destination", &ArtifactVolume::destination),
        ::CDY::utils::json_field("digest", &ArtifactVolume::digest),
        ::CDY::utils::json_field("name", &ArtifactVolume::name),
        ::CDY::utils::json_field("source", &ArtifactVolume::source),
        ::CDY::utils::json_field("title", &ArtifactVolume::title)
    };
}

struct AttestationProperties {
    std::optional<std::string> For;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<AttestationProperties>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("For", &AttestationProperties::For)
    };
}

struct AuthConfig {
    std::optional<std::string> auth;
    std::optional<std::string> email;
    std::optional<std::string> identitytoken;
    std::optional<std::string> password;
    std::optional<std::string> registrytoken;
    std::optional<std::string> serveraddress;
    std::optional<std::string> username;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<AuthConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("auth", &AuthConfig::auth),
        ::CDY::utils::json_field("email", &AuthConfig::email),
        ::CDY::utils::json_field("identitytoken", &AuthConfig::identitytoken),
        ::CDY::utils::json_field("password", &AuthConfig::password),
        ::CDY::utils::json_field("registrytoken", &AuthConfig::registrytoken),
        ::CDY::utils::json_field("serveraddress", &AuthConfig::serveraddress),
        ::CDY::utils::json_field("username", &AuthConfig::username)
    };
}

struct AuthReport {
    std::optional<std::string> IdentityToken;
    std::optional<std::string> Status;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<AuthReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("IdentityToken", &AuthReport::IdentityToken),
        ::CDY::utils::json_field("Status", &AuthReport::Status)
    };
}

struct AutoUpdateReport {
    std::optional<std::string> ContainerID;
    std::optional<std::string> ContainerName;
    std::optional<std::string> ImageName;
    std::optional<std::string> Policy;
    std::optional<std::string> SystemdUnit;
    std::optional<std::string> Updated;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<AutoUpdateReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ContainerID", &AutoUpdateReport::ContainerID),
        ::CDY::utils::json_field("ContainerName", &AutoUpdateReport::ContainerName),
        ::CDY::utils::json_field("ImageName", &AutoUpdateReport::ImageName),
        ::CDY::utils::json_field("Policy", &AutoUpdateReport::Policy),
        ::CDY::utils::json_field("SystemdUnit", &AutoUpdateReport::SystemdUnit),
        ::CDY::utils::json_field("Updated", &AutoUpdateReport::Updated)
    };
}

struct IDMap {
    std::optional<std::int64_t> container_id;
    std::optional<std::int64_t> host_id;
    std::optional<std::int64_t> size;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<IDMap>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("container_id", &IDMap::container_id),
        ::CDY::utils::json_field("host_id", &IDMap::host_id),
        ::CDY::utils::json_field("size", &IDMap::size)
    };
}

struct AutoUserNsOptions {
    std::optional<std::vector<::CDY::container_api::types::podman::IDMap>> AdditionalGIDMappings;
    std::optional<std::vector<::CDY::container_api::types::podman::IDMap>> AdditionalUIDMappings;
    std::optional<std::string> GroupFile;
    std::optional<std::uint32_t> InitialSize;
    std::optional<std::string> PasswdFile;
    std::optional<std::uint32_t> Size;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<AutoUserNsOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AdditionalGIDMappings", &AutoUserNsOptions::AdditionalGIDMappings),
        ::CDY::utils::json_field("AdditionalUIDMappings", &AutoUserNsOptions::AdditionalUIDMappings),
        ::CDY::utils::json_field("GroupFile", &AutoUserNsOptions::GroupFile),
        ::CDY::utils::json_field("InitialSize", &AutoUserNsOptions::InitialSize),
        ::CDY::utils::json_field("PasswdFile", &AutoUserNsOptions::PasswdFile),
        ::CDY::utils::json_field("Size", &AutoUserNsOptions::Size)
    };
}

struct BindOptions {
    std::optional<bool> CreateMountpoint;
    std::optional<bool> NonRecursive;
    std::optional<std::string> Propagation;
    std::optional<bool> ReadOnlyForceRecursive;
    std::optional<bool> ReadOnlyNonRecursive;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<BindOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CreateMountpoint", &BindOptions::CreateMountpoint),
        ::CDY::utils::json_field("NonRecursive", &BindOptions::NonRecursive),
        ::CDY::utils::json_field("Propagation", &BindOptions::Propagation),
        ::CDY::utils::json_field("ReadOnlyForceRecursive", &BindOptions::ReadOnlyForceRecursive),
        ::CDY::utils::json_field("ReadOnlyNonRecursive", &BindOptions::ReadOnlyNonRecursive)
    };
}

struct BuildIdentity {
    std::optional<std::string> CreatedAt;
    std::optional<std::string> Ref;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<BuildIdentity>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CreatedAt", &BuildIdentity::CreatedAt),
        ::CDY::utils::json_field("Ref", &BuildIdentity::Ref)
    };
}

struct CPUUsage {
    std::optional<double> idlePercent;
    std::optional<double> systemPercent;
    std::optional<double> userPercent;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<CPUUsage>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("idlePercent", &CPUUsage::idlePercent),
        ::CDY::utils::json_field("systemPercent", &CPUUsage::systemPercent),
        ::CDY::utils::json_field("userPercent", &CPUUsage::userPercent)
    };
}

struct CapacityRange {
    std::optional<std::int64_t> LimitBytes;
    std::optional<std::int64_t> RequiredBytes;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<CapacityRange>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("LimitBytes", &CapacityRange::LimitBytes),
        ::CDY::utils::json_field("RequiredBytes", &CapacityRange::RequiredBytes)
    };
}

struct ClusterOptions {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ClusterOptions>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct Topology {
    std::optional<std::map<std::string, std::string>> Segments;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Topology>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Segments", &Topology::Segments)
    };
}

struct Info {
    std::optional<std::vector<::CDY::container_api::types::podman::Topology>> AccessibleTopology;
    std::optional<std::int64_t> CapacityBytes;
    std::optional<std::map<std::string, std::string>> VolumeContext;
    std::optional<std::string> VolumeID;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Info>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AccessibleTopology", &Info::AccessibleTopology),
        ::CDY::utils::json_field("CapacityBytes", &Info::CapacityBytes),
        ::CDY::utils::json_field("VolumeContext", &Info::VolumeContext),
        ::CDY::utils::json_field("VolumeID", &Info::VolumeID)
    };
}

struct PublishStatus {
    std::optional<std::string> NodeID;
    std::optional<std::map<std::string, std::string>> PublishContext;
    std::optional<std::string> State;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PublishStatus>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("NodeID", &PublishStatus::NodeID),
        ::CDY::utils::json_field("PublishContext", &PublishStatus::PublishContext),
        ::CDY::utils::json_field("State", &PublishStatus::State)
    };
}

struct TopologyRequirement {
    std::optional<std::vector<::CDY::container_api::types::podman::Topology>> Preferred;
    std::optional<std::vector<::CDY::container_api::types::podman::Topology>> Requisite;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TopologyRequirement>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Preferred", &TopologyRequirement::Preferred),
        ::CDY::utils::json_field("Requisite", &TopologyRequirement::Requisite)
    };
}

struct Secret {
    std::optional<std::string> Key;
    std::optional<std::string> Secret_;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Secret>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Key", &Secret::Key),
        ::CDY::utils::json_field("Secret", &Secret::Secret_)
    };
}

struct ClusterVolumeSpec {
    std::optional<::CDY::container_api::types::podman::AccessMode> AccessMode;
    std::optional<::CDY::container_api::types::podman::TopologyRequirement> AccessibilityRequirements;
    std::optional<std::string> Availability;
    std::optional<::CDY::container_api::types::podman::CapacityRange> CapacityRange;
    std::optional<std::string> Group;
    std::optional<std::vector<::CDY::container_api::types::podman::Secret>> Secrets;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ClusterVolumeSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AccessMode", &ClusterVolumeSpec::AccessMode),
        ::CDY::utils::json_field("AccessibilityRequirements", &ClusterVolumeSpec::AccessibilityRequirements),
        ::CDY::utils::json_field("Availability", &ClusterVolumeSpec::Availability),
        ::CDY::utils::json_field("CapacityRange", &ClusterVolumeSpec::CapacityRange),
        ::CDY::utils::json_field("Group", &ClusterVolumeSpec::Group),
        ::CDY::utils::json_field("Secrets", &ClusterVolumeSpec::Secrets)
    };
}

struct Version {
    std::optional<std::uint64_t> Index;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Version>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Index", &Version::Index)
    };
}

struct ClusterVolume {
    std::optional<std::string> CreatedAt;
    std::optional<std::string> ID;
    std::optional<::CDY::container_api::types::podman::Info> Info;
    std::optional<std::vector<::CDY::container_api::types::podman::PublishStatus>> PublishStatus;
    std::optional<::CDY::container_api::types::podman::ClusterVolumeSpec> Spec;
    std::optional<std::string> UpdatedAt;
    std::optional<::CDY::container_api::types::podman::Version> Version;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ClusterVolume>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CreatedAt", &ClusterVolume::CreatedAt),
        ::CDY::utils::json_field("ID", &ClusterVolume::ID),
        ::CDY::utils::json_field("Info", &ClusterVolume::Info),
        ::CDY::utils::json_field("PublishStatus", &ClusterVolume::PublishStatus),
        ::CDY::utils::json_field("Spec", &ClusterVolume::Spec),
        ::CDY::utils::json_field("UpdatedAt", &ClusterVolume::UpdatedAt),
        ::CDY::utils::json_field("Version", &ClusterVolume::Version)
    };
}

struct ComponentVersion {
    std::optional<std::map<std::string, std::string>> Details;
    std::optional<std::string> Name;
    std::optional<std::string> Version;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ComponentVersion>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Details", &ComponentVersion::Details),
        ::CDY::utils::json_field("Name", &ComponentVersion::Name),
        ::CDY::utils::json_field("Version", &ComponentVersion::Version)
    };
}

struct Config_ExposedPorts_Value {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Config_ExposedPorts_Value>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct HealthcheckConfig {
    std::optional<std::int64_t> Interval;
    std::optional<std::int64_t> Retries;
    std::optional<std::int64_t> StartInterval;
    std::optional<std::int64_t> StartPeriod;
    std::optional<std::vector<std::string>> Test;
    std::optional<std::int64_t> Timeout;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<HealthcheckConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Interval", &HealthcheckConfig::Interval),
        ::CDY::utils::json_field("Retries", &HealthcheckConfig::Retries),
        ::CDY::utils::json_field("StartInterval", &HealthcheckConfig::StartInterval),
        ::CDY::utils::json_field("StartPeriod", &HealthcheckConfig::StartPeriod),
        ::CDY::utils::json_field("Test", &HealthcheckConfig::Test),
        ::CDY::utils::json_field("Timeout", &HealthcheckConfig::Timeout)
    };
}

struct Config_Volumes_Value {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Config_Volumes_Value>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct Config {
    std::optional<bool> ArgsEscaped;
    std::optional<bool> AttachStderr;
    std::optional<bool> AttachStdin;
    std::optional<bool> AttachStdout;
    std::optional<std::vector<std::string>> Cmd;
    std::optional<std::string> Domainname;
    std::optional<std::vector<std::string>> Entrypoint;
    std::optional<std::vector<std::string>> Env;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::Config_ExposedPorts_Value>> ExposedPorts;
    std::optional<::CDY::container_api::types::podman::HealthcheckConfig> Healthcheck;
    std::optional<std::string> Hostname;
    std::optional<std::string> Image;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<bool> NetworkDisabled;
    std::optional<std::vector<std::string>> OnBuild;
    std::optional<bool> OpenStdin;
    std::optional<std::vector<std::string>> Shell;
    std::optional<bool> StdinOnce;
    std::optional<std::string> StopSignal;
    std::optional<std::int64_t> StopTimeout;
    std::optional<bool> Tty;
    std::optional<std::string> User;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::Config_Volumes_Value>> Volumes;
    std::optional<std::string> WorkingDir;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Config>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ArgsEscaped", &Config::ArgsEscaped),
        ::CDY::utils::json_field("AttachStderr", &Config::AttachStderr),
        ::CDY::utils::json_field("AttachStdin", &Config::AttachStdin),
        ::CDY::utils::json_field("AttachStdout", &Config::AttachStdout),
        ::CDY::utils::json_field("Cmd", &Config::Cmd),
        ::CDY::utils::json_field("Domainname", &Config::Domainname),
        ::CDY::utils::json_field("Entrypoint", &Config::Entrypoint),
        ::CDY::utils::json_field("Env", &Config::Env),
        ::CDY::utils::json_field("ExposedPorts", &Config::ExposedPorts),
        ::CDY::utils::json_field("Healthcheck", &Config::Healthcheck),
        ::CDY::utils::json_field("Hostname", &Config::Hostname),
        ::CDY::utils::json_field("Image", &Config::Image),
        ::CDY::utils::json_field("Labels", &Config::Labels),
        ::CDY::utils::json_field("NetworkDisabled", &Config::NetworkDisabled),
        ::CDY::utils::json_field("OnBuild", &Config::OnBuild),
        ::CDY::utils::json_field("OpenStdin", &Config::OpenStdin),
        ::CDY::utils::json_field("Shell", &Config::Shell),
        ::CDY::utils::json_field("StdinOnce", &Config::StdinOnce),
        ::CDY::utils::json_field("StopSignal", &Config::StopSignal),
        ::CDY::utils::json_field("StopTimeout", &Config::StopTimeout),
        ::CDY::utils::json_field("Tty", &Config::Tty),
        ::CDY::utils::json_field("User", &Config::User),
        ::CDY::utils::json_field("Volumes", &Config::Volumes),
        ::CDY::utils::json_field("WorkingDir", &Config::WorkingDir)
    };
}

struct ConfigReference {
    std::optional<std::string> Network;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ConfigReference>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Network", &ConfigReference::Network)
    };
}

struct ConmonInfo {
    std::optional<std::string> package;
    std::optional<std::string> path;
    std::optional<std::string> version;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ConmonInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("package", &ConmonInfo::package),
        ::CDY::utils::json_field("path", &ConmonInfo::path),
        ::CDY::utils::json_field("version", &ConmonInfo::version)
    };
}

struct EndpointIPAMConfig {
    std::optional<std::string> IPv4Address;
    std::optional<std::string> IPv6Address;
    std::optional<std::vector<std::string>> LinkLocalIPs;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<EndpointIPAMConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("IPv4Address", &EndpointIPAMConfig::IPv4Address),
        ::CDY::utils::json_field("IPv6Address", &EndpointIPAMConfig::IPv6Address),
        ::CDY::utils::json_field("LinkLocalIPs", &EndpointIPAMConfig::LinkLocalIPs)
    };
}

struct EndpointSettings {
    std::optional<std::vector<std::string>> Aliases;
    std::optional<std::vector<std::string>> DNSNames;
    std::optional<std::map<std::string, std::string>> DriverOpts;
    std::optional<std::string> EndpointID;
    std::optional<std::string> Gateway;
    std::optional<std::string> GlobalIPv6Address;
    std::optional<std::int64_t> GlobalIPv6PrefixLen;
    std::optional<std::int64_t> GwPriority;
    std::optional<::CDY::container_api::types::podman::EndpointIPAMConfig> IPAMConfig;
    std::optional<std::string> IPAddress;
    std::optional<std::int64_t> IPPrefixLen;
    std::optional<std::string> IPv6Gateway;
    std::optional<std::vector<std::string>> Links;
    std::optional<std::string> MacAddress;
    std::optional<std::string> NetworkID;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<EndpointSettings>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Aliases", &EndpointSettings::Aliases),
        ::CDY::utils::json_field("DNSNames", &EndpointSettings::DNSNames),
        ::CDY::utils::json_field("DriverOpts", &EndpointSettings::DriverOpts),
        ::CDY::utils::json_field("EndpointID", &EndpointSettings::EndpointID),
        ::CDY::utils::json_field("Gateway", &EndpointSettings::Gateway),
        ::CDY::utils::json_field("GlobalIPv6Address", &EndpointSettings::GlobalIPv6Address),
        ::CDY::utils::json_field("GlobalIPv6PrefixLen", &EndpointSettings::GlobalIPv6PrefixLen),
        ::CDY::utils::json_field("GwPriority", &EndpointSettings::GwPriority),
        ::CDY::utils::json_field("IPAMConfig", &EndpointSettings::IPAMConfig),
        ::CDY::utils::json_field("IPAddress", &EndpointSettings::IPAddress),
        ::CDY::utils::json_field("IPPrefixLen", &EndpointSettings::IPPrefixLen),
        ::CDY::utils::json_field("IPv6Gateway", &EndpointSettings::IPv6Gateway),
        ::CDY::utils::json_field("Links", &EndpointSettings::Links),
        ::CDY::utils::json_field("MacAddress", &EndpointSettings::MacAddress),
        ::CDY::utils::json_field("NetworkID", &EndpointSettings::NetworkID)
    };
}

struct ConnectRequest {
    std::optional<std::string> Container;
    std::optional<::CDY::container_api::types::podman::EndpointSettings> EndpointConfig;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ConnectRequest>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Container", &ConnectRequest::Container),
        ::CDY::utils::json_field("EndpointConfig", &ConnectRequest::EndpointConfig)
    };
}

struct HealthSummary {
    std::optional<std::int64_t> FailingStreak;
    std::optional<std::string> Status;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<HealthSummary>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("FailingStreak", &HealthSummary::FailingStreak),
        ::CDY::utils::json_field("Status", &HealthSummary::Status)
    };
}

struct Container_HostConfig {
    std::optional<std::map<std::string, std::string>> Annotations;
    std::optional<std::string> NetworkMode;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Container_HostConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Annotations", &Container_HostConfig::Annotations),
        ::CDY::utils::json_field("NetworkMode", &Container_HostConfig::NetworkMode)
    };
}

struct MountPoint {
    std::optional<std::string> Destination;
    std::optional<std::string> Driver;
    std::optional<std::string> Mode;
    std::optional<std::string> Name;
    std::optional<std::string> Propagation;
    std::optional<bool> RW;
    std::optional<std::string> Source;
    std::optional<std::string> Type;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<MountPoint>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Destination", &MountPoint::Destination),
        ::CDY::utils::json_field("Driver", &MountPoint::Driver),
        ::CDY::utils::json_field("Mode", &MountPoint::Mode),
        ::CDY::utils::json_field("Name", &MountPoint::Name),
        ::CDY::utils::json_field("Propagation", &MountPoint::Propagation),
        ::CDY::utils::json_field("RW", &MountPoint::RW),
        ::CDY::utils::json_field("Source", &MountPoint::Source),
        ::CDY::utils::json_field("Type", &MountPoint::Type)
    };
}

struct NetworkSettingsSummary {
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::EndpointSettings>> Networks;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkSettingsSummary>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Networks", &NetworkSettingsSummary::Networks)
    };
}

struct PortSummary {
    std::optional<std::string> IP;
    std::optional<std::uint16_t> PrivatePort;
    std::optional<std::uint16_t> PublicPort;
    std::optional<std::string> Type;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PortSummary>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("IP", &PortSummary::IP),
        ::CDY::utils::json_field("PrivatePort", &PortSummary::PrivatePort),
        ::CDY::utils::json_field("PublicPort", &PortSummary::PublicPort),
        ::CDY::utils::json_field("Type", &PortSummary::Type)
    };
}

struct Container {
    std::optional<std::string> Command;
    std::optional<std::int64_t> Created;
    std::optional<::CDY::container_api::types::podman::HealthSummary> Health;
    std::optional<::CDY::container_api::types::podman::Container_HostConfig> HostConfig;
    std::optional<std::string> Id;
    std::optional<std::string> Image;
    std::optional<std::string> ImageID;
    std::optional<::CDY::container_api::types::podman::Descriptor> ImageManifestDescriptor;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::vector<::CDY::container_api::types::podman::MountPoint>> Mounts;
    std::optional<std::vector<std::string>> Names;
    std::optional<::CDY::container_api::types::podman::NetworkSettingsSummary> NetworkSettings;
    std::optional<std::vector<::CDY::container_api::types::podman::PortSummary>> Ports;
    std::optional<std::int64_t> SizeRootFs;
    std::optional<std::int64_t> SizeRw;
    std::optional<std::string> State;
    std::optional<std::string> Status;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Container>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Command", &Container::Command),
        ::CDY::utils::json_field("Created", &Container::Created),
        ::CDY::utils::json_field("Health", &Container::Health),
        ::CDY::utils::json_field("HostConfig", &Container::HostConfig),
        ::CDY::utils::json_field("Id", &Container::Id),
        ::CDY::utils::json_field("Image", &Container::Image),
        ::CDY::utils::json_field("ImageID", &Container::ImageID),
        ::CDY::utils::json_field("ImageManifestDescriptor", &Container::ImageManifestDescriptor),
        ::CDY::utils::json_field("Labels", &Container::Labels),
        ::CDY::utils::json_field("Mounts", &Container::Mounts),
        ::CDY::utils::json_field("Names", &Container::Names),
        ::CDY::utils::json_field("NetworkSettings", &Container::NetworkSettings),
        ::CDY::utils::json_field("Ports", &Container::Ports),
        ::CDY::utils::json_field("SizeRootFs", &Container::SizeRootFs),
        ::CDY::utils::json_field("SizeRw", &Container::SizeRw),
        ::CDY::utils::json_field("State", &Container::State),
        ::CDY::utils::json_field("Status", &Container::Status)
    };
}

struct LogConfigLibpod {
    std::optional<std::string> driver;
    std::optional<std::map<std::string, std::string>> labels;
    std::optional<std::map<std::string, std::string>> options;
    std::optional<std::string> path;
    std::optional<std::int64_t> size;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LogConfigLibpod>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("driver", &LogConfigLibpod::driver),
        ::CDY::utils::json_field("labels", &LogConfigLibpod::labels),
        ::CDY::utils::json_field("options", &LogConfigLibpod::options),
        ::CDY::utils::json_field("path", &LogConfigLibpod::path),
        ::CDY::utils::json_field("size", &LogConfigLibpod::size)
    };
}

struct LinuxPersonality {
    std::optional<std::string> domain;
    std::optional<std::vector<std::string>> flags;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxPersonality>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("domain", &LinuxPersonality::domain),
        ::CDY::utils::json_field("flags", &LinuxPersonality::flags)
    };
}

struct Namespace {
    std::optional<std::string> nsmode;
    std::optional<std::string> value;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Namespace>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("nsmode", &Namespace::nsmode),
        ::CDY::utils::json_field("value", &Namespace::value)
    };
}

struct ContainerBasicConfig {
    std::optional<std::map<std::string, std::string>> annotations;
    std::optional<std::vector<std::string>> command;
    std::optional<std::string> conmon_pid_file;
    std::optional<std::vector<std::string>> containerCreateCommand;
    std::optional<std::vector<std::string>> dependencyContainers;
    std::optional<std::vector<std::string>> entrypoint;
    std::optional<std::map<std::string, std::string>> env;
    std::optional<bool> env_host;
    std::optional<std::vector<std::string>> envmerge;
    std::optional<std::string> group_entry;
    std::optional<std::string> hostname;
    std::optional<std::vector<std::string>> hostusers;
    std::optional<bool> httpproxy;
    std::optional<std::string> init_container_type;
    std::optional<std::map<std::string, std::string>> labels;
    std::optional<::CDY::container_api::types::podman::LogConfigLibpod> log_configuration;
    std::optional<bool> manage_password;
    std::optional<std::string> name;
    std::optional<std::string> oci_runtime;
    std::optional<std::string> passwd_entry;
    std::optional<::CDY::container_api::types::podman::LinuxPersonality> personality;
    std::optional<::CDY::container_api::types::podman::Namespace> pidns;
    std::optional<std::string> pod;
    std::optional<bool> remove;
    std::optional<bool> removeImage;
    std::optional<std::string> restart_policy;
    std::optional<std::uint64_t> restart_tries;
    std::optional<std::string> sdnotifyMode;
    std::optional<std::map<std::string, std::string>> secret_env;
    std::optional<bool> stdin_;
    std::optional<std::int64_t> stop_signal;
    std::optional<std::uint64_t> stop_timeout;
    std::optional<std::map<std::string, std::string>> sysctl;
    std::optional<std::string> systemd;
    std::optional<bool> terminal;
    std::optional<std::uint64_t> timeout;
    std::optional<std::string> timezone;
    std::optional<std::vector<std::string>> unsetenv;
    std::optional<bool> unsetenvall;
    std::optional<::CDY::container_api::types::podman::Namespace> utsns;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerBasicConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("annotations", &ContainerBasicConfig::annotations),
        ::CDY::utils::json_field("command", &ContainerBasicConfig::command),
        ::CDY::utils::json_field("conmon_pid_file", &ContainerBasicConfig::conmon_pid_file),
        ::CDY::utils::json_field("containerCreateCommand", &ContainerBasicConfig::containerCreateCommand),
        ::CDY::utils::json_field("dependencyContainers", &ContainerBasicConfig::dependencyContainers),
        ::CDY::utils::json_field("entrypoint", &ContainerBasicConfig::entrypoint),
        ::CDY::utils::json_field("env", &ContainerBasicConfig::env),
        ::CDY::utils::json_field("env_host", &ContainerBasicConfig::env_host),
        ::CDY::utils::json_field("envmerge", &ContainerBasicConfig::envmerge),
        ::CDY::utils::json_field("group_entry", &ContainerBasicConfig::group_entry),
        ::CDY::utils::json_field("hostname", &ContainerBasicConfig::hostname),
        ::CDY::utils::json_field("hostusers", &ContainerBasicConfig::hostusers),
        ::CDY::utils::json_field("httpproxy", &ContainerBasicConfig::httpproxy),
        ::CDY::utils::json_field("init_container_type", &ContainerBasicConfig::init_container_type),
        ::CDY::utils::json_field("labels", &ContainerBasicConfig::labels),
        ::CDY::utils::json_field("log_configuration", &ContainerBasicConfig::log_configuration),
        ::CDY::utils::json_field("manage_password", &ContainerBasicConfig::manage_password),
        ::CDY::utils::json_field("name", &ContainerBasicConfig::name),
        ::CDY::utils::json_field("oci_runtime", &ContainerBasicConfig::oci_runtime),
        ::CDY::utils::json_field("passwd_entry", &ContainerBasicConfig::passwd_entry),
        ::CDY::utils::json_field("personality", &ContainerBasicConfig::personality),
        ::CDY::utils::json_field("pidns", &ContainerBasicConfig::pidns),
        ::CDY::utils::json_field("pod", &ContainerBasicConfig::pod),
        ::CDY::utils::json_field("remove", &ContainerBasicConfig::remove),
        ::CDY::utils::json_field("removeImage", &ContainerBasicConfig::removeImage),
        ::CDY::utils::json_field("restart_policy", &ContainerBasicConfig::restart_policy),
        ::CDY::utils::json_field("restart_tries", &ContainerBasicConfig::restart_tries),
        ::CDY::utils::json_field("sdnotifyMode", &ContainerBasicConfig::sdnotifyMode),
        ::CDY::utils::json_field("secret_env", &ContainerBasicConfig::secret_env),
        ::CDY::utils::json_field("stdin", &ContainerBasicConfig::stdin_),
        ::CDY::utils::json_field("stop_signal", &ContainerBasicConfig::stop_signal),
        ::CDY::utils::json_field("stop_timeout", &ContainerBasicConfig::stop_timeout),
        ::CDY::utils::json_field("sysctl", &ContainerBasicConfig::sysctl),
        ::CDY::utils::json_field("systemd", &ContainerBasicConfig::systemd),
        ::CDY::utils::json_field("terminal", &ContainerBasicConfig::terminal),
        ::CDY::utils::json_field("timeout", &ContainerBasicConfig::timeout),
        ::CDY::utils::json_field("timezone", &ContainerBasicConfig::timezone),
        ::CDY::utils::json_field("unsetenv", &ContainerBasicConfig::unsetenv),
        ::CDY::utils::json_field("unsetenvall", &ContainerBasicConfig::unsetenvall),
        ::CDY::utils::json_field("utsns", &ContainerBasicConfig::utsns)
    };
}

struct ContainerCgroupConfig {
    std::optional<std::string> cgroup_parent;
    std::optional<::CDY::container_api::types::podman::Namespace> cgroupns;
    std::optional<std::string> cgroups_mode;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerCgroupConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("cgroup_parent", &ContainerCgroupConfig::cgroup_parent),
        ::CDY::utils::json_field("cgroupns", &ContainerCgroupConfig::cgroupns),
        ::CDY::utils::json_field("cgroups_mode", &ContainerCgroupConfig::cgroups_mode)
    };
}

struct ContainerCreateResponse {
    std::optional<std::string> Id;
    std::optional<std::vector<std::string>> Warnings;
    std::optional<ErrorModel> error = std::nullopt;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerCreateResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &ContainerCreateResponse::Id),
        ::CDY::utils::json_field("Warnings", &ContainerCreateResponse::Warnings)
    };
}

struct Schema2HealthConfig {
    std::optional<std::int64_t> Interval;
    std::optional<std::int64_t> Retries;
    std::optional<std::int64_t> StartInterval;
    std::optional<std::int64_t> StartPeriod;
    std::optional<std::vector<std::string>> Test;
    std::optional<std::int64_t> Timeout;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Schema2HealthConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Interval", &Schema2HealthConfig::Interval),
        ::CDY::utils::json_field("Retries", &Schema2HealthConfig::Retries),
        ::CDY::utils::json_field("StartInterval", &Schema2HealthConfig::StartInterval),
        ::CDY::utils::json_field("StartPeriod", &Schema2HealthConfig::StartPeriod),
        ::CDY::utils::json_field("Test", &Schema2HealthConfig::Test),
        ::CDY::utils::json_field("Timeout", &Schema2HealthConfig::Timeout)
    };
}

struct StartupHealthCheck {
    std::optional<std::int64_t> Interval;
    std::optional<std::int64_t> Retries;
    std::optional<std::int64_t> StartInterval;
    std::optional<std::int64_t> StartPeriod;
    std::optional<std::int64_t> Successes;
    std::optional<std::vector<std::string>> Test;
    std::optional<std::int64_t> Timeout;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<StartupHealthCheck>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Interval", &StartupHealthCheck::Interval),
        ::CDY::utils::json_field("Retries", &StartupHealthCheck::Retries),
        ::CDY::utils::json_field("StartInterval", &StartupHealthCheck::StartInterval),
        ::CDY::utils::json_field("StartPeriod", &StartupHealthCheck::StartPeriod),
        ::CDY::utils::json_field("Successes", &StartupHealthCheck::Successes),
        ::CDY::utils::json_field("Test", &StartupHealthCheck::Test),
        ::CDY::utils::json_field("Timeout", &StartupHealthCheck::Timeout)
    };
}

struct ContainerHealthCheckConfig {
    std::optional<std::int64_t> health_check_on_failure_action;
    std::optional<std::string> healthLogDestination;
    std::optional<std::uint64_t> healthMaxLogCount;
    std::optional<std::uint64_t> healthMaxLogSize;
    std::optional<::CDY::container_api::types::podman::Schema2HealthConfig> healthconfig;
    std::optional<::CDY::container_api::types::podman::StartupHealthCheck> startupHealthConfig;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerHealthCheckConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("health_check_on_failure_action", &ContainerHealthCheckConfig::health_check_on_failure_action),
        ::CDY::utils::json_field("healthLogDestination", &ContainerHealthCheckConfig::healthLogDestination),
        ::CDY::utils::json_field("healthMaxLogCount", &ContainerHealthCheckConfig::healthMaxLogCount),
        ::CDY::utils::json_field("healthMaxLogSize", &ContainerHealthCheckConfig::healthMaxLogSize),
        ::CDY::utils::json_field("healthconfig", &ContainerHealthCheckConfig::healthconfig),
        ::CDY::utils::json_field("startupHealthConfig", &ContainerHealthCheckConfig::startupHealthConfig)
    };
}

struct PerNetworkOptions {
    std::optional<std::vector<std::string>> aliases;
    std::optional<std::string> interface_name;
    std::optional<std::map<std::string, std::string>> options;
    std::optional<std::vector<std::string>> static_ips;
    std::optional<std::string> static_mac;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PerNetworkOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("aliases", &PerNetworkOptions::aliases),
        ::CDY::utils::json_field("interface_name", &PerNetworkOptions::interface_name),
        ::CDY::utils::json_field("options", &PerNetworkOptions::options),
        ::CDY::utils::json_field("static_ips", &PerNetworkOptions::static_ips),
        ::CDY::utils::json_field("static_mac", &PerNetworkOptions::static_mac)
    };
}

struct PortMapping {
    std::optional<std::uint16_t> container_port;
    std::optional<std::string> host_ip;
    std::optional<std::uint16_t> host_port;
    std::optional<std::string> protocol;
    std::optional<std::uint16_t> range;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PortMapping>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("container_port", &PortMapping::container_port),
        ::CDY::utils::json_field("host_ip", &PortMapping::host_ip),
        ::CDY::utils::json_field("host_port", &PortMapping::host_port),
        ::CDY::utils::json_field("protocol", &PortMapping::protocol),
        ::CDY::utils::json_field("range", &PortMapping::range)
    };
}

struct ContainerNetworkConfig {
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::PerNetworkOptions>> Networks;
    std::optional<std::string> base_hosts_file;
    std::optional<std::vector<std::string>> dns_option;
    std::optional<std::vector<std::string>> dns_search;
    std::optional<std::vector<std::string>> dns_server;
    std::optional<std::map<std::string, std::string>> expose;
    std::optional<std::vector<std::string>> hostadd;
    std::optional<::CDY::container_api::types::podman::Namespace> netns;
    std::optional<std::map<std::string, std::optional<std::vector<std::string>>>> network_options;
    std::optional<std::vector<std::string>> networkOrder;
    std::optional<std::vector<::CDY::container_api::types::podman::PortMapping>> portmappings;
    std::optional<bool> publish_image_ports;
    std::optional<bool> use_image_hostname;
    std::optional<bool> use_image_hosts;
    std::optional<bool> use_image_resolve_conf;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerNetworkConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Networks", &ContainerNetworkConfig::Networks),
        ::CDY::utils::json_field("base_hosts_file", &ContainerNetworkConfig::base_hosts_file),
        ::CDY::utils::json_field("dns_option", &ContainerNetworkConfig::dns_option),
        ::CDY::utils::json_field("dns_search", &ContainerNetworkConfig::dns_search),
        ::CDY::utils::json_field("dns_server", &ContainerNetworkConfig::dns_server),
        ::CDY::utils::json_field("expose", &ContainerNetworkConfig::expose),
        ::CDY::utils::json_field("hostadd", &ContainerNetworkConfig::hostadd),
        ::CDY::utils::json_field("netns", &ContainerNetworkConfig::netns),
        ::CDY::utils::json_field("network_options", &ContainerNetworkConfig::network_options),
        ::CDY::utils::json_field("networkOrder", &ContainerNetworkConfig::networkOrder),
        ::CDY::utils::json_field("portmappings", &ContainerNetworkConfig::portmappings),
        ::CDY::utils::json_field("publish_image_ports", &ContainerNetworkConfig::publish_image_ports),
        ::CDY::utils::json_field("use_image_hostname", &ContainerNetworkConfig::use_image_hostname),
        ::CDY::utils::json_field("use_image_hosts", &ContainerNetworkConfig::use_image_hosts),
        ::CDY::utils::json_field("use_image_resolve_conf", &ContainerNetworkConfig::use_image_resolve_conf)
    };
}

struct ContainerNetworkStats {
    std::optional<std::uint64_t> RxBytes;
    std::optional<std::uint64_t> RxDropped;
    std::optional<std::uint64_t> RxErrors;
    std::optional<std::uint64_t> RxPackets;
    std::optional<std::uint64_t> TxBytes;
    std::optional<std::uint64_t> TxDropped;
    std::optional<std::uint64_t> TxErrors;
    std::optional<std::uint64_t> TxPackets;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerNetworkStats>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("RxBytes", &ContainerNetworkStats::RxBytes),
        ::CDY::utils::json_field("RxDropped", &ContainerNetworkStats::RxDropped),
        ::CDY::utils::json_field("RxErrors", &ContainerNetworkStats::RxErrors),
        ::CDY::utils::json_field("RxPackets", &ContainerNetworkStats::RxPackets),
        ::CDY::utils::json_field("TxBytes", &ContainerNetworkStats::TxBytes),
        ::CDY::utils::json_field("TxDropped", &ContainerNetworkStats::TxDropped),
        ::CDY::utils::json_field("TxErrors", &ContainerNetworkStats::TxErrors),
        ::CDY::utils::json_field("TxPackets", &ContainerNetworkStats::TxPackets)
    };
}

struct LinuxIntelRdt {
    std::optional<std::string> closID;
    std::optional<bool> enableMonitoring;
    std::optional<std::string> l3CacheSchema;
    std::optional<std::string> memBwSchema;
    std::optional<std::vector<std::string>> schemata;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxIntelRdt>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("closID", &LinuxIntelRdt::closID),
        ::CDY::utils::json_field("enableMonitoring", &LinuxIntelRdt::enableMonitoring),
        ::CDY::utils::json_field("l3CacheSchema", &LinuxIntelRdt::l3CacheSchema),
        ::CDY::utils::json_field("memBwSchema", &LinuxIntelRdt::memBwSchema),
        ::CDY::utils::json_field("schemata", &LinuxIntelRdt::schemata)
    };
}

struct POSIXRlimit {
    std::optional<std::uint64_t> hard;
    std::optional<std::uint64_t> soft;
    std::optional<std::string> type;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<POSIXRlimit>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("hard", &POSIXRlimit::hard),
        ::CDY::utils::json_field("soft", &POSIXRlimit::soft),
        ::CDY::utils::json_field("type", &POSIXRlimit::type)
    };
}

struct LinuxThrottleDevice {
    std::optional<std::int64_t> major;
    std::optional<std::int64_t> minor;
    std::optional<std::uint64_t> rate;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxThrottleDevice>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("major", &LinuxThrottleDevice::major),
        ::CDY::utils::json_field("minor", &LinuxThrottleDevice::minor),
        ::CDY::utils::json_field("rate", &LinuxThrottleDevice::rate)
    };
}

struct LinuxWeightDevice {
    std::optional<std::uint16_t> leafWeight;
    std::optional<std::int64_t> major;
    std::optional<std::int64_t> minor;
    std::optional<std::uint16_t> weight;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxWeightDevice>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("leafWeight", &LinuxWeightDevice::leafWeight),
        ::CDY::utils::json_field("major", &LinuxWeightDevice::major),
        ::CDY::utils::json_field("minor", &LinuxWeightDevice::minor),
        ::CDY::utils::json_field("weight", &LinuxWeightDevice::weight)
    };
}

struct LinuxBlockIO {
    std::optional<std::uint16_t> leafWeight;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxThrottleDevice>> throttleReadBpsDevice;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxThrottleDevice>> throttleReadIOPSDevice;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxThrottleDevice>> throttleWriteBpsDevice;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxThrottleDevice>> throttleWriteIOPSDevice;
    std::optional<std::uint16_t> weight;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxWeightDevice>> weightDevice;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxBlockIO>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("leafWeight", &LinuxBlockIO::leafWeight),
        ::CDY::utils::json_field("throttleReadBpsDevice", &LinuxBlockIO::throttleReadBpsDevice),
        ::CDY::utils::json_field("throttleReadIOPSDevice", &LinuxBlockIO::throttleReadIOPSDevice),
        ::CDY::utils::json_field("throttleWriteBpsDevice", &LinuxBlockIO::throttleWriteBpsDevice),
        ::CDY::utils::json_field("throttleWriteIOPSDevice", &LinuxBlockIO::throttleWriteIOPSDevice),
        ::CDY::utils::json_field("weight", &LinuxBlockIO::weight),
        ::CDY::utils::json_field("weightDevice", &LinuxBlockIO::weightDevice)
    };
}

struct LinuxCPU {
    std::optional<std::uint64_t> burst;
    std::optional<std::string> cpus;
    std::optional<std::int64_t> idle;
    std::optional<std::string> mems;
    std::optional<std::uint64_t> period;
    std::optional<std::int64_t> quota;
    std::optional<std::uint64_t> realtimePeriod;
    std::optional<std::int64_t> realtimeRuntime;
    std::optional<std::uint64_t> shares;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxCPU>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("burst", &LinuxCPU::burst),
        ::CDY::utils::json_field("cpus", &LinuxCPU::cpus),
        ::CDY::utils::json_field("idle", &LinuxCPU::idle),
        ::CDY::utils::json_field("mems", &LinuxCPU::mems),
        ::CDY::utils::json_field("period", &LinuxCPU::period),
        ::CDY::utils::json_field("quota", &LinuxCPU::quota),
        ::CDY::utils::json_field("realtimePeriod", &LinuxCPU::realtimePeriod),
        ::CDY::utils::json_field("realtimeRuntime", &LinuxCPU::realtimeRuntime),
        ::CDY::utils::json_field("shares", &LinuxCPU::shares)
    };
}

struct LinuxDeviceCgroup {
    std::optional<std::string> access;
    std::optional<bool> allow;
    std::optional<std::int64_t> major;
    std::optional<std::int64_t> minor;
    std::optional<std::string> type;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxDeviceCgroup>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("access", &LinuxDeviceCgroup::access),
        ::CDY::utils::json_field("allow", &LinuxDeviceCgroup::allow),
        ::CDY::utils::json_field("major", &LinuxDeviceCgroup::major),
        ::CDY::utils::json_field("minor", &LinuxDeviceCgroup::minor),
        ::CDY::utils::json_field("type", &LinuxDeviceCgroup::type)
    };
}

struct LinuxHugepageLimit {
    std::optional<std::uint64_t> limit;
    std::optional<std::string> pageSize;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxHugepageLimit>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("limit", &LinuxHugepageLimit::limit),
        ::CDY::utils::json_field("pageSize", &LinuxHugepageLimit::pageSize)
    };
}

struct LinuxMemory {
    std::optional<bool> checkBeforeUpdate;
    std::optional<bool> disableOOMKiller;
    std::optional<std::int64_t> kernel;
    std::optional<std::int64_t> kernelTCP;
    std::optional<std::int64_t> limit;
    std::optional<std::int64_t> reservation;
    std::optional<std::int64_t> swap;
    std::optional<std::uint64_t> swappiness;
    std::optional<bool> useHierarchy;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxMemory>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("checkBeforeUpdate", &LinuxMemory::checkBeforeUpdate),
        ::CDY::utils::json_field("disableOOMKiller", &LinuxMemory::disableOOMKiller),
        ::CDY::utils::json_field("kernel", &LinuxMemory::kernel),
        ::CDY::utils::json_field("kernelTCP", &LinuxMemory::kernelTCP),
        ::CDY::utils::json_field("limit", &LinuxMemory::limit),
        ::CDY::utils::json_field("reservation", &LinuxMemory::reservation),
        ::CDY::utils::json_field("swap", &LinuxMemory::swap),
        ::CDY::utils::json_field("swappiness", &LinuxMemory::swappiness),
        ::CDY::utils::json_field("useHierarchy", &LinuxMemory::useHierarchy)
    };
}

struct LinuxInterfacePriority {
    std::optional<std::string> name;
    std::optional<std::uint32_t> priority;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxInterfacePriority>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("name", &LinuxInterfacePriority::name),
        ::CDY::utils::json_field("priority", &LinuxInterfacePriority::priority)
    };
}

struct LinuxNetwork {
    std::optional<std::uint32_t> classID;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxInterfacePriority>> priorities;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxNetwork>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("classID", &LinuxNetwork::classID),
        ::CDY::utils::json_field("priorities", &LinuxNetwork::priorities)
    };
}

struct LinuxPids {
    std::optional<std::int64_t> limit;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxPids>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("limit", &LinuxPids::limit)
    };
}

struct LinuxRdma {
    std::optional<std::uint32_t> hcaHandles;
    std::optional<std::uint32_t> hcaObjects;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxRdma>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("hcaHandles", &LinuxRdma::hcaHandles),
        ::CDY::utils::json_field("hcaObjects", &LinuxRdma::hcaObjects)
    };
}

struct LinuxResources {
    std::optional<::CDY::container_api::types::podman::LinuxBlockIO> blockIO;
    std::optional<::CDY::container_api::types::podman::LinuxCPU> cpu;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxDeviceCgroup>> devices;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxHugepageLimit>> hugepageLimits;
    std::optional<::CDY::container_api::types::podman::LinuxMemory> memory;
    std::optional<::CDY::container_api::types::podman::LinuxNetwork> network;
    std::optional<::CDY::container_api::types::podman::LinuxPids> pids;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::LinuxRdma>> rdma;
    std::optional<std::map<std::string, std::string>> unified;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxResources>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("blockIO", &LinuxResources::blockIO),
        ::CDY::utils::json_field("cpu", &LinuxResources::cpu),
        ::CDY::utils::json_field("devices", &LinuxResources::devices),
        ::CDY::utils::json_field("hugepageLimits", &LinuxResources::hugepageLimits),
        ::CDY::utils::json_field("memory", &LinuxResources::memory),
        ::CDY::utils::json_field("network", &LinuxResources::network),
        ::CDY::utils::json_field("pids", &LinuxResources::pids),
        ::CDY::utils::json_field("rdma", &LinuxResources::rdma),
        ::CDY::utils::json_field("unified", &LinuxResources::unified)
    };
}

struct ContainerResourceConfig {
    std::optional<::CDY::container_api::types::podman::LinuxIntelRdt> intelRdt;
    std::optional<std::int64_t> oom_score_adj;
    std::optional<std::vector<::CDY::container_api::types::podman::POSIXRlimit>> r_limits;
    std::optional<::CDY::container_api::types::podman::LinuxResources> resource_limits;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::LinuxThrottleDevice>> throttleReadBpsDevice;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::LinuxThrottleDevice>> throttleReadIOPSDevice;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::LinuxThrottleDevice>> throttleWriteBpsDevice;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::LinuxThrottleDevice>> throttleWriteIOPSDevice;
    std::optional<std::map<std::string, std::string>> unified;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::LinuxWeightDevice>> weightDevice;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerResourceConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("intelRdt", &ContainerResourceConfig::intelRdt),
        ::CDY::utils::json_field("oom_score_adj", &ContainerResourceConfig::oom_score_adj),
        ::CDY::utils::json_field("r_limits", &ContainerResourceConfig::r_limits),
        ::CDY::utils::json_field("resource_limits", &ContainerResourceConfig::resource_limits),
        ::CDY::utils::json_field("throttleReadBpsDevice", &ContainerResourceConfig::throttleReadBpsDevice),
        ::CDY::utils::json_field("throttleReadIOPSDevice", &ContainerResourceConfig::throttleReadIOPSDevice),
        ::CDY::utils::json_field("throttleWriteBpsDevice", &ContainerResourceConfig::throttleWriteBpsDevice),
        ::CDY::utils::json_field("throttleWriteIOPSDevice", &ContainerResourceConfig::throttleWriteIOPSDevice),
        ::CDY::utils::json_field("unified", &ContainerResourceConfig::unified),
        ::CDY::utils::json_field("weightDevice", &ContainerResourceConfig::weightDevice)
    };
}

struct IDMappingOptions {
    std::optional<bool> AutoUserNs;
    std::optional<::CDY::container_api::types::podman::AutoUserNsOptions> AutoUserNsOpts;
    std::optional<std::vector<::CDY::container_api::types::podman::IDMap>> GIDMap;
    std::optional<bool> HostGIDMapping;
    std::optional<bool> HostUIDMapping;
    std::optional<std::vector<::CDY::container_api::types::podman::IDMap>> UIDMap;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<IDMappingOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AutoUserNs", &IDMappingOptions::AutoUserNs),
        ::CDY::utils::json_field("AutoUserNsOpts", &IDMappingOptions::AutoUserNsOpts),
        ::CDY::utils::json_field("GIDMap", &IDMappingOptions::GIDMap),
        ::CDY::utils::json_field("HostGIDMapping", &IDMappingOptions::HostGIDMapping),
        ::CDY::utils::json_field("HostUIDMapping", &IDMappingOptions::HostUIDMapping),
        ::CDY::utils::json_field("UIDMap", &IDMappingOptions::UIDMap)
    };
}

struct ContainerSecurityConfig {
    std::optional<std::string> apparmor_profile;
    std::optional<std::vector<std::string>> cap_add;
    std::optional<std::vector<std::string>> cap_drop;
    std::optional<std::vector<std::string>> groups;
    std::optional<::CDY::container_api::types::podman::IDMappingOptions> idmappings;
    std::optional<bool> label_nested;
    std::optional<std::vector<std::string>> mask;
    std::optional<bool> no_new_privileges;
    std::optional<bool> privileged;
    std::optional<std::vector<std::string>> procfs_opts;
    std::optional<bool> read_only_filesystem;
    std::optional<bool> read_write_tmpfs;
    std::optional<std::string> seccomp_policy;
    std::optional<std::string> seccomp_profile;
    std::optional<std::string> seccomp_profile_path;
    std::optional<std::vector<std::string>> selinux_opts;
    std::optional<std::string> umask;
    std::optional<std::vector<std::string>> unmask;
    std::optional<std::string> user;
    std::optional<::CDY::container_api::types::podman::Namespace> userns;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerSecurityConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("apparmor_profile", &ContainerSecurityConfig::apparmor_profile),
        ::CDY::utils::json_field("cap_add", &ContainerSecurityConfig::cap_add),
        ::CDY::utils::json_field("cap_drop", &ContainerSecurityConfig::cap_drop),
        ::CDY::utils::json_field("groups", &ContainerSecurityConfig::groups),
        ::CDY::utils::json_field("idmappings", &ContainerSecurityConfig::idmappings),
        ::CDY::utils::json_field("label_nested", &ContainerSecurityConfig::label_nested),
        ::CDY::utils::json_field("mask", &ContainerSecurityConfig::mask),
        ::CDY::utils::json_field("no_new_privileges", &ContainerSecurityConfig::no_new_privileges),
        ::CDY::utils::json_field("privileged", &ContainerSecurityConfig::privileged),
        ::CDY::utils::json_field("procfs_opts", &ContainerSecurityConfig::procfs_opts),
        ::CDY::utils::json_field("read_only_filesystem", &ContainerSecurityConfig::read_only_filesystem),
        ::CDY::utils::json_field("read_write_tmpfs", &ContainerSecurityConfig::read_write_tmpfs),
        ::CDY::utils::json_field("seccomp_policy", &ContainerSecurityConfig::seccomp_policy),
        ::CDY::utils::json_field("seccomp_profile", &ContainerSecurityConfig::seccomp_profile),
        ::CDY::utils::json_field("seccomp_profile_path", &ContainerSecurityConfig::seccomp_profile_path),
        ::CDY::utils::json_field("selinux_opts", &ContainerSecurityConfig::selinux_opts),
        ::CDY::utils::json_field("umask", &ContainerSecurityConfig::umask),
        ::CDY::utils::json_field("unmask", &ContainerSecurityConfig::unmask),
        ::CDY::utils::json_field("user", &ContainerSecurityConfig::user),
        ::CDY::utils::json_field("userns", &ContainerSecurityConfig::userns)
    };
}

struct ContainerSize {
    std::optional<std::int64_t> rootFsSize;
    std::optional<std::int64_t> rwSize;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerSize>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("rootFsSize", &ContainerSize::rootFsSize),
        ::CDY::utils::json_field("rwSize", &ContainerSize::rwSize)
    };
}

struct ContainerStats {
    std::optional<double> AvgCPU;
    std::optional<std::uint64_t> BlockInput;
    std::optional<std::uint64_t> BlockOutput;
    std::optional<double> CPU;
    std::optional<std::uint64_t> CPUNano;
    std::optional<std::uint64_t> CPUSystemNano;
    std::optional<std::string> ContainerID;
    std::optional<std::uint64_t> Duration;
    std::optional<std::uint64_t> MemLimit;
    std::optional<double> MemPerc;
    std::optional<std::uint64_t> MemUsage;
    std::optional<std::string> Name;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::ContainerNetworkStats>> Network;
    std::optional<std::uint64_t> PIDs;
    std::optional<std::uint64_t> SystemNano;
    std::optional<std::int64_t> UpTime;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerStats>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AvgCPU", &ContainerStats::AvgCPU),
        ::CDY::utils::json_field("BlockInput", &ContainerStats::BlockInput),
        ::CDY::utils::json_field("BlockOutput", &ContainerStats::BlockOutput),
        ::CDY::utils::json_field("CPU", &ContainerStats::CPU),
        ::CDY::utils::json_field("CPUNano", &ContainerStats::CPUNano),
        ::CDY::utils::json_field("CPUSystemNano", &ContainerStats::CPUSystemNano),
        ::CDY::utils::json_field("ContainerID", &ContainerStats::ContainerID),
        ::CDY::utils::json_field("Duration", &ContainerStats::Duration),
        ::CDY::utils::json_field("MemLimit", &ContainerStats::MemLimit),
        ::CDY::utils::json_field("MemPerc", &ContainerStats::MemPerc),
        ::CDY::utils::json_field("MemUsage", &ContainerStats::MemUsage),
        ::CDY::utils::json_field("Name", &ContainerStats::Name),
        ::CDY::utils::json_field("Network", &ContainerStats::Network),
        ::CDY::utils::json_field("PIDs", &ContainerStats::PIDs),
        ::CDY::utils::json_field("SystemNano", &ContainerStats::SystemNano),
        ::CDY::utils::json_field("UpTime", &ContainerStats::UpTime)
    };
}

struct LinuxDevice {
    std::optional<std::uint32_t> fileMode;
    std::optional<std::uint32_t> gid;
    std::optional<std::int64_t> major;
    std::optional<std::int64_t> minor;
    std::optional<std::string> path;
    std::optional<std::string> type;
    std::optional<std::uint32_t> uid;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxDevice>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("fileMode", &LinuxDevice::fileMode),
        ::CDY::utils::json_field("gid", &LinuxDevice::gid),
        ::CDY::utils::json_field("major", &LinuxDevice::major),
        ::CDY::utils::json_field("minor", &LinuxDevice::minor),
        ::CDY::utils::json_field("path", &LinuxDevice::path),
        ::CDY::utils::json_field("type", &LinuxDevice::type),
        ::CDY::utils::json_field("uid", &LinuxDevice::uid)
    };
}

struct ImageVolume {
    std::optional<std::string> Destination;
    std::optional<bool> ReadWrite;
    std::optional<std::string> Source;
    std::optional<std::string> subPath;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageVolume>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Destination", &ImageVolume::Destination),
        ::CDY::utils::json_field("ReadWrite", &ImageVolume::ReadWrite),
        ::CDY::utils::json_field("Source", &ImageVolume::Source),
        ::CDY::utils::json_field("subPath", &ImageVolume::subPath)
    };
}

struct LinuxIDMapping {
    std::optional<std::uint32_t> containerID;
    std::optional<std::uint32_t> hostID;
    std::optional<std::uint32_t> size;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LinuxIDMapping>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("containerID", &LinuxIDMapping::containerID),
        ::CDY::utils::json_field("hostID", &LinuxIDMapping::hostID),
        ::CDY::utils::json_field("size", &LinuxIDMapping::size)
    };
}

struct SpecsGoMount {
    std::optional<std::string> destination;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxIDMapping>> gidMappings;
    std::optional<std::vector<std::string>> options;
    std::optional<std::string> source;
    std::optional<std::string> type;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxIDMapping>> uidMappings;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SpecsGoMount>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("destination", &SpecsGoMount::destination),
        ::CDY::utils::json_field("gidMappings", &SpecsGoMount::gidMappings),
        ::CDY::utils::json_field("options", &SpecsGoMount::options),
        ::CDY::utils::json_field("source", &SpecsGoMount::source),
        ::CDY::utils::json_field("type", &SpecsGoMount::type),
        ::CDY::utils::json_field("uidMappings", &SpecsGoMount::uidMappings)
    };
}

struct OverlayVolume {
    std::optional<std::string> destination;
    std::optional<std::vector<std::string>> options;
    std::optional<std::string> source;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<OverlayVolume>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("destination", &OverlayVolume::destination),
        ::CDY::utils::json_field("options", &OverlayVolume::options),
        ::CDY::utils::json_field("source", &OverlayVolume::source)
    };
}

struct SpecgenSecret {
    std::optional<std::uint32_t> GID;
    std::optional<std::uint32_t> Mode;
    std::optional<std::string> Source;
    std::optional<std::string> Target;
    std::optional<std::uint32_t> UID;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SpecgenSecret>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("GID", &SpecgenSecret::GID),
        ::CDY::utils::json_field("Mode", &SpecgenSecret::Mode),
        ::CDY::utils::json_field("Source", &SpecgenSecret::Source),
        ::CDY::utils::json_field("Target", &SpecgenSecret::Target),
        ::CDY::utils::json_field("UID", &SpecgenSecret::UID)
    };
}

struct NamedVolume {
    std::optional<std::string> Dest;
    std::optional<bool> IsAnonymous;
    std::optional<std::string> Name;
    std::optional<std::vector<std::string>> Options;
    std::optional<std::string> SubPath;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NamedVolume>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Dest", &NamedVolume::Dest),
        ::CDY::utils::json_field("IsAnonymous", &NamedVolume::IsAnonymous),
        ::CDY::utils::json_field("Name", &NamedVolume::Name),
        ::CDY::utils::json_field("Options", &NamedVolume::Options),
        ::CDY::utils::json_field("SubPath", &NamedVolume::SubPath)
    };
}

struct ContainerStorageConfig {
    std::optional<std::vector<::CDY::container_api::types::podman::ArtifactVolume>> artifact_volumes;
    std::optional<std::vector<std::string>> chroot_directories;
    std::optional<bool> create_working_dir;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxDeviceCgroup>> device_cgroup_rule;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxDevice>> devices;
    std::optional<std::vector<std::string>> devices_from;
    std::optional<std::vector<std::string>> gpus;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxDevice>> host_device_list;
    std::optional<std::string> image;
    std::optional<std::string> image_arch;
    std::optional<std::string> image_os;
    std::optional<std::string> image_variant;
    std::optional<std::string> image_volume_mode;
    std::optional<std::vector<::CDY::container_api::types::podman::ImageVolume>> image_volumes;
    std::optional<bool> init;
    std::optional<std::string> init_path;
    std::optional<::CDY::container_api::types::podman::Namespace> ipcns;
    std::optional<std::vector<::CDY::container_api::types::podman::SpecsGoMount>> mounts;
    std::optional<std::vector<::CDY::container_api::types::podman::OverlayVolume>> overlay_volumes;
    std::optional<std::string> raw_image_name;
    std::optional<std::string> rootfs;
    std::optional<std::string> rootfs_mapping;
    std::optional<bool> rootfs_overlay;
    std::optional<std::string> rootfs_propagation;
    std::optional<std::vector<::CDY::container_api::types::podman::SpecgenSecret>> secrets;
    std::optional<std::int64_t> shm_size;
    std::optional<std::int64_t> shm_size_systemd;
    std::optional<std::map<std::string, std::string>> storage_opts;
    std::optional<bool> volatile_;
    std::optional<std::vector<::CDY::container_api::types::podman::NamedVolume>> volumes;
    std::optional<std::vector<std::string>> volumes_from;
    std::optional<std::string> work_dir;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerStorageConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("artifact_volumes", &ContainerStorageConfig::artifact_volumes),
        ::CDY::utils::json_field("chroot_directories", &ContainerStorageConfig::chroot_directories),
        ::CDY::utils::json_field("create_working_dir", &ContainerStorageConfig::create_working_dir),
        ::CDY::utils::json_field("device_cgroup_rule", &ContainerStorageConfig::device_cgroup_rule),
        ::CDY::utils::json_field("devices", &ContainerStorageConfig::devices),
        ::CDY::utils::json_field("devices_from", &ContainerStorageConfig::devices_from),
        ::CDY::utils::json_field("gpus", &ContainerStorageConfig::gpus),
        ::CDY::utils::json_field("host_device_list", &ContainerStorageConfig::host_device_list),
        ::CDY::utils::json_field("image", &ContainerStorageConfig::image),
        ::CDY::utils::json_field("image_arch", &ContainerStorageConfig::image_arch),
        ::CDY::utils::json_field("image_os", &ContainerStorageConfig::image_os),
        ::CDY::utils::json_field("image_variant", &ContainerStorageConfig::image_variant),
        ::CDY::utils::json_field("image_volume_mode", &ContainerStorageConfig::image_volume_mode),
        ::CDY::utils::json_field("image_volumes", &ContainerStorageConfig::image_volumes),
        ::CDY::utils::json_field("init", &ContainerStorageConfig::init),
        ::CDY::utils::json_field("init_path", &ContainerStorageConfig::init_path),
        ::CDY::utils::json_field("ipcns", &ContainerStorageConfig::ipcns),
        ::CDY::utils::json_field("mounts", &ContainerStorageConfig::mounts),
        ::CDY::utils::json_field("overlay_volumes", &ContainerStorageConfig::overlay_volumes),
        ::CDY::utils::json_field("raw_image_name", &ContainerStorageConfig::raw_image_name),
        ::CDY::utils::json_field("rootfs", &ContainerStorageConfig::rootfs),
        ::CDY::utils::json_field("rootfs_mapping", &ContainerStorageConfig::rootfs_mapping),
        ::CDY::utils::json_field("rootfs_overlay", &ContainerStorageConfig::rootfs_overlay),
        ::CDY::utils::json_field("rootfs_propagation", &ContainerStorageConfig::rootfs_propagation),
        ::CDY::utils::json_field("secrets", &ContainerStorageConfig::secrets),
        ::CDY::utils::json_field("shm_size", &ContainerStorageConfig::shm_size),
        ::CDY::utils::json_field("shm_size_systemd", &ContainerStorageConfig::shm_size_systemd),
        ::CDY::utils::json_field("storage_opts", &ContainerStorageConfig::storage_opts),
        ::CDY::utils::json_field("volatile", &ContainerStorageConfig::volatile_),
        ::CDY::utils::json_field("volumes", &ContainerStorageConfig::volumes),
        ::CDY::utils::json_field("volumes_from", &ContainerStorageConfig::volumes_from),
        ::CDY::utils::json_field("work_dir", &ContainerStorageConfig::work_dir)
    };
}

struct ContainerStore {
    std::optional<std::int64_t> number;
    std::optional<std::int64_t> paused;
    std::optional<std::int64_t> running;
    std::optional<std::int64_t> stopped;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerStore>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("number", &ContainerStore::number),
        ::CDY::utils::json_field("paused", &ContainerStore::paused),
        ::CDY::utils::json_field("running", &ContainerStore::running),
        ::CDY::utils::json_field("stopped", &ContainerStore::stopped)
    };
}

struct ContainerTopOKBody {
    std::optional<std::vector<std::vector<std::string>>> Processes;
    std::optional<std::vector<std::string>> Titles;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerTopOKBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Processes", &ContainerTopOKBody::Processes),
        ::CDY::utils::json_field("Titles", &ContainerTopOKBody::Titles)
    };
}

struct ContainersPruneReport {
    std::optional<std::vector<std::string>> ContainersDeleted;
    std::optional<std::uint64_t> SpaceReclaimed;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainersPruneReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ContainersDeleted", &ContainersPruneReport::ContainersDeleted),
        ::CDY::utils::json_field("SpaceReclaimed", &ContainersPruneReport::SpaceReclaimed)
    };
}

struct ContainersPruneReportLibpod {
    std::optional<std::string> Err;
    std::optional<std::string> Id;
    std::optional<std::int64_t> Size;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainersPruneReportLibpod>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Err", &ContainersPruneReportLibpod::Err),
        ::CDY::utils::json_field("Id", &ContainersPruneReportLibpod::Id),
        ::CDY::utils::json_field("Size", &ContainersPruneReportLibpod::Size)
    };
}

struct CreateContainerConfig_ExposedPorts_Value {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<CreateContainerConfig_ExposedPorts_Value>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct ThrottleDevice {
    std::optional<std::string> Path;
    std::optional<std::uint64_t> Rate;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ThrottleDevice>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Path", &ThrottleDevice::Path),
        ::CDY::utils::json_field("Rate", &ThrottleDevice::Rate)
    };
}

struct WeightDevice {
    std::optional<std::string> Path;
    std::optional<std::uint16_t> Weight;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<WeightDevice>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Path", &WeightDevice::Path),
        ::CDY::utils::json_field("Weight", &WeightDevice::Weight)
    };
}

struct DeviceRequest {
    std::optional<std::vector<std::vector<std::string>>> Capabilities;
    std::optional<std::int64_t> Count;
    std::optional<std::vector<std::string>> DeviceIDs;
    std::optional<std::string> Driver;
    std::optional<std::map<std::string, std::string>> Options;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DeviceRequest>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Capabilities", &DeviceRequest::Capabilities),
        ::CDY::utils::json_field("Count", &DeviceRequest::Count),
        ::CDY::utils::json_field("DeviceIDs", &DeviceRequest::DeviceIDs),
        ::CDY::utils::json_field("Driver", &DeviceRequest::Driver),
        ::CDY::utils::json_field("Options", &DeviceRequest::Options)
    };
}

struct DeviceMapping {
    std::optional<std::string> CgroupPermissions;
    std::optional<std::string> PathInContainer;
    std::optional<std::string> PathOnHost;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DeviceMapping>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CgroupPermissions", &DeviceMapping::CgroupPermissions),
        ::CDY::utils::json_field("PathInContainer", &DeviceMapping::PathInContainer),
        ::CDY::utils::json_field("PathOnHost", &DeviceMapping::PathOnHost)
    };
}

struct LogConfig {
    std::optional<std::map<std::string, std::string>> Config;
    std::optional<std::string> Type;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LogConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Config", &LogConfig::Config),
        ::CDY::utils::json_field("Type", &LogConfig::Type)
    };
}

struct ImageOptions {
    std::optional<std::string> Subpath;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Subpath", &ImageOptions::Subpath)
    };
}

struct TmpfsOptions {
    std::optional<std::uint32_t> Mode;
    std::optional<std::vector<std::vector<std::string>>> Options;
    std::optional<std::int64_t> SizeBytes;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TmpfsOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Mode", &TmpfsOptions::Mode),
        ::CDY::utils::json_field("Options", &TmpfsOptions::Options),
        ::CDY::utils::json_field("SizeBytes", &TmpfsOptions::SizeBytes)
    };
}

struct Driver {
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Options;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Driver>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &Driver::Name),
        ::CDY::utils::json_field("Options", &Driver::Options)
    };
}

struct VolumeOptions {
    std::optional<::CDY::container_api::types::podman::Driver> DriverConfig;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<bool> NoCopy;
    std::optional<std::string> Subpath;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<VolumeOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("DriverConfig", &VolumeOptions::DriverConfig),
        ::CDY::utils::json_field("Labels", &VolumeOptions::Labels),
        ::CDY::utils::json_field("NoCopy", &VolumeOptions::NoCopy),
        ::CDY::utils::json_field("Subpath", &VolumeOptions::Subpath)
    };
}

struct MountMount {
    std::optional<::CDY::container_api::types::podman::BindOptions> BindOptions;
    std::optional<::CDY::container_api::types::podman::ClusterOptions> ClusterOptions;
    std::optional<std::string> Consistency;
    std::optional<::CDY::container_api::types::podman::ImageOptions> ImageOptions;
    std::optional<bool> ReadOnly;
    std::optional<std::string> Source;
    std::optional<std::string> Target;
    std::optional<::CDY::container_api::types::podman::TmpfsOptions> TmpfsOptions;
    std::optional<std::string> Type;
    std::optional<::CDY::container_api::types::podman::VolumeOptions> VolumeOptions;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<MountMount>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("BindOptions", &MountMount::BindOptions),
        ::CDY::utils::json_field("ClusterOptions", &MountMount::ClusterOptions),
        ::CDY::utils::json_field("Consistency", &MountMount::Consistency),
        ::CDY::utils::json_field("ImageOptions", &MountMount::ImageOptions),
        ::CDY::utils::json_field("ReadOnly", &MountMount::ReadOnly),
        ::CDY::utils::json_field("Source", &MountMount::Source),
        ::CDY::utils::json_field("Target", &MountMount::Target),
        ::CDY::utils::json_field("TmpfsOptions", &MountMount::TmpfsOptions),
        ::CDY::utils::json_field("Type", &MountMount::Type),
        ::CDY::utils::json_field("VolumeOptions", &MountMount::VolumeOptions)
    };
}

struct PortBinding {
    std::optional<std::string> HostIp;
    std::optional<std::string> HostPort;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PortBinding>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("HostIp", &PortBinding::HostIp),
        ::CDY::utils::json_field("HostPort", &PortBinding::HostPort)
    };
}

struct RestartPolicy {
    std::optional<std::int64_t> MaximumRetryCount;
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<RestartPolicy>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("MaximumRetryCount", &RestartPolicy::MaximumRetryCount),
        ::CDY::utils::json_field("Name", &RestartPolicy::Name)
    };
}

struct Ulimit {
    std::optional<std::int64_t> Hard;
    std::optional<std::string> Name;
    std::optional<std::int64_t> Soft;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Ulimit>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Hard", &Ulimit::Hard),
        ::CDY::utils::json_field("Name", &Ulimit::Name),
        ::CDY::utils::json_field("Soft", &Ulimit::Soft)
    };
}

struct HostConfig {
    std::optional<std::map<std::string, std::string>> Annotations;
    std::optional<bool> AutoRemove;
    std::optional<std::vector<std::string>> Binds;
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceReadBps;
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceReadIOps;
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceWriteBps;
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceWriteIOps;
    std::optional<std::uint16_t> BlkioWeight;
    std::optional<std::vector<::CDY::container_api::types::podman::WeightDevice>> BlkioWeightDevice;
    std::optional<std::vector<std::string>> CapAdd;
    std::optional<std::vector<std::string>> CapDrop;
    std::optional<std::string> Cgroup;
    std::optional<std::string> CgroupParent;
    std::optional<std::string> CgroupnsMode;
    std::optional<std::vector<std::uint64_t>> ConsoleSize;
    std::optional<std::string> ContainerIDFile;
    std::optional<std::int64_t> CpuCount;
    std::optional<std::int64_t> CpuPercent;
    std::optional<std::int64_t> CpuPeriod;
    std::optional<std::int64_t> CpuQuota;
    std::optional<std::int64_t> CpuRealtimePeriod;
    std::optional<std::int64_t> CpuRealtimeRuntime;
    std::optional<std::int64_t> CpuShares;
    std::optional<std::string> CpusetCpus;
    std::optional<std::string> CpusetMems;
    std::optional<std::vector<std::string>> DeviceCgroupRules;
    std::optional<std::vector<::CDY::container_api::types::podman::DeviceRequest>> DeviceRequests;
    std::optional<std::vector<::CDY::container_api::types::podman::DeviceMapping>> Devices;
    std::optional<std::vector<std::string>> Dns;
    std::optional<std::vector<std::string>> DnsOptions;
    std::optional<std::vector<std::string>> DnsSearch;
    std::optional<std::vector<std::string>> ExtraHosts;
    std::optional<std::vector<std::string>> GroupAdd;
    std::optional<std::uint64_t> IOMaximumBandwidth;
    std::optional<std::uint64_t> IOMaximumIOps;
    std::optional<bool> Init;
    std::optional<std::string> IpcMode;
    std::optional<std::string> Isolation;
    std::optional<std::vector<std::string>> Links;
    std::optional<::CDY::container_api::types::podman::LogConfig> LogConfig;
    std::optional<std::vector<std::string>> MaskedPaths;
    std::optional<std::int64_t> Memory;
    std::optional<std::int64_t> MemoryReservation;
    std::optional<std::int64_t> MemorySwap;
    std::optional<std::int64_t> MemorySwappiness;
    std::optional<std::vector<::CDY::container_api::types::podman::MountMount>> Mounts;
    std::optional<std::int64_t> NanoCpus;
    std::optional<std::string> NetworkMode;
    std::optional<bool> OomKillDisable;
    std::optional<std::int64_t> OomScoreAdj;
    std::optional<std::string> PidMode;
    std::optional<std::int64_t> PidsLimit;
    std::optional<std::map<std::string, std::optional<std::vector<::CDY::container_api::types::podman::PortBinding>>>> PortBindings;
    std::optional<bool> Privileged;
    std::optional<bool> PublishAllPorts;
    std::optional<std::vector<std::string>> ReadonlyPaths;
    std::optional<bool> ReadonlyRootfs;
    std::optional<::CDY::container_api::types::podman::RestartPolicy> RestartPolicy;
    std::optional<std::string> Runtime;
    std::optional<std::vector<std::string>> SecurityOpt;
    std::optional<std::int64_t> ShmSize;
    std::optional<std::map<std::string, std::string>> StorageOpt;
    std::optional<std::map<std::string, std::string>> Sysctls;
    std::optional<std::map<std::string, std::string>> Tmpfs;
    std::optional<std::string> UTSMode;
    std::optional<std::vector<::CDY::container_api::types::podman::Ulimit>> Ulimits;
    std::optional<std::uint32_t> Umask;
    std::optional<std::string> UsernsMode;
    std::optional<std::string> VolumeDriver;
    std::optional<std::vector<std::string>> VolumesFrom;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<HostConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Annotations", &HostConfig::Annotations),
        ::CDY::utils::json_field("AutoRemove", &HostConfig::AutoRemove),
        ::CDY::utils::json_field("Binds", &HostConfig::Binds),
        ::CDY::utils::json_field("BlkioDeviceReadBps", &HostConfig::BlkioDeviceReadBps),
        ::CDY::utils::json_field("BlkioDeviceReadIOps", &HostConfig::BlkioDeviceReadIOps),
        ::CDY::utils::json_field("BlkioDeviceWriteBps", &HostConfig::BlkioDeviceWriteBps),
        ::CDY::utils::json_field("BlkioDeviceWriteIOps", &HostConfig::BlkioDeviceWriteIOps),
        ::CDY::utils::json_field("BlkioWeight", &HostConfig::BlkioWeight),
        ::CDY::utils::json_field("BlkioWeightDevice", &HostConfig::BlkioWeightDevice),
        ::CDY::utils::json_field("CapAdd", &HostConfig::CapAdd),
        ::CDY::utils::json_field("CapDrop", &HostConfig::CapDrop),
        ::CDY::utils::json_field("Cgroup", &HostConfig::Cgroup),
        ::CDY::utils::json_field("CgroupParent", &HostConfig::CgroupParent),
        ::CDY::utils::json_field("CgroupnsMode", &HostConfig::CgroupnsMode),
        ::CDY::utils::json_field("ConsoleSize", &HostConfig::ConsoleSize),
        ::CDY::utils::json_field("ContainerIDFile", &HostConfig::ContainerIDFile),
        ::CDY::utils::json_field("CpuCount", &HostConfig::CpuCount),
        ::CDY::utils::json_field("CpuPercent", &HostConfig::CpuPercent),
        ::CDY::utils::json_field("CpuPeriod", &HostConfig::CpuPeriod),
        ::CDY::utils::json_field("CpuQuota", &HostConfig::CpuQuota),
        ::CDY::utils::json_field("CpuRealtimePeriod", &HostConfig::CpuRealtimePeriod),
        ::CDY::utils::json_field("CpuRealtimeRuntime", &HostConfig::CpuRealtimeRuntime),
        ::CDY::utils::json_field("CpuShares", &HostConfig::CpuShares),
        ::CDY::utils::json_field("CpusetCpus", &HostConfig::CpusetCpus),
        ::CDY::utils::json_field("CpusetMems", &HostConfig::CpusetMems),
        ::CDY::utils::json_field("DeviceCgroupRules", &HostConfig::DeviceCgroupRules),
        ::CDY::utils::json_field("DeviceRequests", &HostConfig::DeviceRequests),
        ::CDY::utils::json_field("Devices", &HostConfig::Devices),
        ::CDY::utils::json_field("Dns", &HostConfig::Dns),
        ::CDY::utils::json_field("DnsOptions", &HostConfig::DnsOptions),
        ::CDY::utils::json_field("DnsSearch", &HostConfig::DnsSearch),
        ::CDY::utils::json_field("ExtraHosts", &HostConfig::ExtraHosts),
        ::CDY::utils::json_field("GroupAdd", &HostConfig::GroupAdd),
        ::CDY::utils::json_field("IOMaximumBandwidth", &HostConfig::IOMaximumBandwidth),
        ::CDY::utils::json_field("IOMaximumIOps", &HostConfig::IOMaximumIOps),
        ::CDY::utils::json_field("Init", &HostConfig::Init),
        ::CDY::utils::json_field("IpcMode", &HostConfig::IpcMode),
        ::CDY::utils::json_field("Isolation", &HostConfig::Isolation),
        ::CDY::utils::json_field("Links", &HostConfig::Links),
        ::CDY::utils::json_field("LogConfig", &HostConfig::LogConfig),
        ::CDY::utils::json_field("MaskedPaths", &HostConfig::MaskedPaths),
        ::CDY::utils::json_field("Memory", &HostConfig::Memory),
        ::CDY::utils::json_field("MemoryReservation", &HostConfig::MemoryReservation),
        ::CDY::utils::json_field("MemorySwap", &HostConfig::MemorySwap),
        ::CDY::utils::json_field("MemorySwappiness", &HostConfig::MemorySwappiness),
        ::CDY::utils::json_field("Mounts", &HostConfig::Mounts),
        ::CDY::utils::json_field("NanoCpus", &HostConfig::NanoCpus),
        ::CDY::utils::json_field("NetworkMode", &HostConfig::NetworkMode),
        ::CDY::utils::json_field("OomKillDisable", &HostConfig::OomKillDisable),
        ::CDY::utils::json_field("OomScoreAdj", &HostConfig::OomScoreAdj),
        ::CDY::utils::json_field("PidMode", &HostConfig::PidMode),
        ::CDY::utils::json_field("PidsLimit", &HostConfig::PidsLimit),
        ::CDY::utils::json_field("PortBindings", &HostConfig::PortBindings),
        ::CDY::utils::json_field("Privileged", &HostConfig::Privileged),
        ::CDY::utils::json_field("PublishAllPorts", &HostConfig::PublishAllPorts),
        ::CDY::utils::json_field("ReadonlyPaths", &HostConfig::ReadonlyPaths),
        ::CDY::utils::json_field("ReadonlyRootfs", &HostConfig::ReadonlyRootfs),
        ::CDY::utils::json_field("RestartPolicy", &HostConfig::RestartPolicy),
        ::CDY::utils::json_field("Runtime", &HostConfig::Runtime),
        ::CDY::utils::json_field("SecurityOpt", &HostConfig::SecurityOpt),
        ::CDY::utils::json_field("ShmSize", &HostConfig::ShmSize),
        ::CDY::utils::json_field("StorageOpt", &HostConfig::StorageOpt),
        ::CDY::utils::json_field("Sysctls", &HostConfig::Sysctls),
        ::CDY::utils::json_field("Tmpfs", &HostConfig::Tmpfs),
        ::CDY::utils::json_field("UTSMode", &HostConfig::UTSMode),
        ::CDY::utils::json_field("Ulimits", &HostConfig::Ulimits),
        ::CDY::utils::json_field("Umask", &HostConfig::Umask),
        ::CDY::utils::json_field("UsernsMode", &HostConfig::UsernsMode),
        ::CDY::utils::json_field("VolumeDriver", &HostConfig::VolumeDriver),
        ::CDY::utils::json_field("VolumesFrom", &HostConfig::VolumesFrom)
    };
}

struct NetworkingConfig {
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::EndpointSettings>> EndpointsConfig;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkingConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("EndpointsConfig", &NetworkingConfig::EndpointsConfig)
    };
}

struct CreateContainerConfig_Volumes_Value {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<CreateContainerConfig_Volumes_Value>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct CreateContainerConfig {
    std::optional<bool> ArgsEscaped;
    std::optional<bool> AttachStderr;
    std::optional<bool> AttachStdin;
    std::optional<bool> AttachStdout;
    std::optional<std::vector<std::string>> Cmd;
    std::optional<std::string> Domainname;
    std::optional<std::vector<std::string>> Entrypoint;
    std::optional<std::vector<std::string>> Env;
    std::optional<std::vector<std::string>> EnvMerge;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::CreateContainerConfig_ExposedPorts_Value>> ExposedPorts;
    std::optional<::CDY::container_api::types::podman::HealthcheckConfig> Healthcheck;
    std::optional<::CDY::container_api::types::podman::HostConfig> HostConfig;
    std::optional<std::string> Hostname;
    std::optional<std::string> Image;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> MacAddress;
    std::optional<std::string> Name;
    std::optional<bool> NetworkDisabled;
    std::optional<::CDY::container_api::types::podman::NetworkingConfig> NetworkingConfig;
    std::optional<std::vector<std::string>> OnBuild;
    std::optional<bool> OpenStdin;
    std::optional<std::vector<std::string>> Shell;
    std::optional<bool> StdinOnce;
    std::optional<std::string> StopSignal;
    std::optional<std::int64_t> StopTimeout;
    std::optional<bool> Tty;
    std::optional<std::vector<std::string>> UnsetEnv;
    std::optional<bool> UnsetEnvAll;
    std::optional<std::string> User;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::CreateContainerConfig_Volumes_Value>> Volumes;
    std::optional<std::string> WorkingDir;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<CreateContainerConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ArgsEscaped", &CreateContainerConfig::ArgsEscaped),
        ::CDY::utils::json_field("AttachStderr", &CreateContainerConfig::AttachStderr),
        ::CDY::utils::json_field("AttachStdin", &CreateContainerConfig::AttachStdin),
        ::CDY::utils::json_field("AttachStdout", &CreateContainerConfig::AttachStdout),
        ::CDY::utils::json_field("Cmd", &CreateContainerConfig::Cmd),
        ::CDY::utils::json_field("Domainname", &CreateContainerConfig::Domainname),
        ::CDY::utils::json_field("Entrypoint", &CreateContainerConfig::Entrypoint),
        ::CDY::utils::json_field("Env", &CreateContainerConfig::Env),
        ::CDY::utils::json_field("EnvMerge", &CreateContainerConfig::EnvMerge),
        ::CDY::utils::json_field("ExposedPorts", &CreateContainerConfig::ExposedPorts),
        ::CDY::utils::json_field("Healthcheck", &CreateContainerConfig::Healthcheck),
        ::CDY::utils::json_field("HostConfig", &CreateContainerConfig::HostConfig),
        ::CDY::utils::json_field("Hostname", &CreateContainerConfig::Hostname),
        ::CDY::utils::json_field("Image", &CreateContainerConfig::Image),
        ::CDY::utils::json_field("Labels", &CreateContainerConfig::Labels),
        ::CDY::utils::json_field("MacAddress", &CreateContainerConfig::MacAddress),
        ::CDY::utils::json_field("Name", &CreateContainerConfig::Name),
        ::CDY::utils::json_field("NetworkDisabled", &CreateContainerConfig::NetworkDisabled),
        ::CDY::utils::json_field("NetworkingConfig", &CreateContainerConfig::NetworkingConfig),
        ::CDY::utils::json_field("OnBuild", &CreateContainerConfig::OnBuild),
        ::CDY::utils::json_field("OpenStdin", &CreateContainerConfig::OpenStdin),
        ::CDY::utils::json_field("Shell", &CreateContainerConfig::Shell),
        ::CDY::utils::json_field("StdinOnce", &CreateContainerConfig::StdinOnce),
        ::CDY::utils::json_field("StopSignal", &CreateContainerConfig::StopSignal),
        ::CDY::utils::json_field("StopTimeout", &CreateContainerConfig::StopTimeout),
        ::CDY::utils::json_field("Tty", &CreateContainerConfig::Tty),
        ::CDY::utils::json_field("UnsetEnv", &CreateContainerConfig::UnsetEnv),
        ::CDY::utils::json_field("UnsetEnvAll", &CreateContainerConfig::UnsetEnvAll),
        ::CDY::utils::json_field("User", &CreateContainerConfig::User),
        ::CDY::utils::json_field("Volumes", &CreateContainerConfig::Volumes),
        ::CDY::utils::json_field("WorkingDir", &CreateContainerConfig::WorkingDir)
    };
}

struct IPAMConfig {
    std::optional<std::map<std::string, std::string>> AuxiliaryAddresses;
    std::optional<std::string> Gateway;
    std::optional<std::string> IPRange;
    std::optional<std::string> Subnet;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<IPAMConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AuxiliaryAddresses", &IPAMConfig::AuxiliaryAddresses),
        ::CDY::utils::json_field("Gateway", &IPAMConfig::Gateway),
        ::CDY::utils::json_field("IPRange", &IPAMConfig::IPRange),
        ::CDY::utils::json_field("Subnet", &IPAMConfig::Subnet)
    };
}

struct IPAM {
    std::optional<std::vector<::CDY::container_api::types::podman::IPAMConfig>> Config;
    std::optional<std::string> Driver;
    std::optional<std::map<std::string, std::string>> Options;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<IPAM>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Config", &IPAM::Config),
        ::CDY::utils::json_field("Driver", &IPAM::Driver),
        ::CDY::utils::json_field("Options", &IPAM::Options)
    };
}

struct CreateRequest {
    std::optional<bool> Attachable;
    std::optional<::CDY::container_api::types::podman::ConfigReference> ConfigFrom;
    std::optional<bool> ConfigOnly;
    std::optional<std::string> Driver;
    std::optional<bool> EnableIPv4;
    std::optional<bool> EnableIPv6;
    std::optional<::CDY::container_api::types::podman::IPAM> IPAM;
    std::optional<bool> Ingress;
    std::optional<bool> Internal;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Options;
    std::optional<std::string> Scope;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<CreateRequest>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Attachable", &CreateRequest::Attachable),
        ::CDY::utils::json_field("ConfigFrom", &CreateRequest::ConfigFrom),
        ::CDY::utils::json_field("ConfigOnly", &CreateRequest::ConfigOnly),
        ::CDY::utils::json_field("Driver", &CreateRequest::Driver),
        ::CDY::utils::json_field("EnableIPv4", &CreateRequest::EnableIPv4),
        ::CDY::utils::json_field("EnableIPv6", &CreateRequest::EnableIPv6),
        ::CDY::utils::json_field("IPAM", &CreateRequest::IPAM),
        ::CDY::utils::json_field("Ingress", &CreateRequest::Ingress),
        ::CDY::utils::json_field("Internal", &CreateRequest::Internal),
        ::CDY::utils::json_field("Labels", &CreateRequest::Labels),
        ::CDY::utils::json_field("Name", &CreateRequest::Name),
        ::CDY::utils::json_field("Options", &CreateRequest::Options),
        ::CDY::utils::json_field("Scope", &CreateRequest::Scope)
    };
}

struct DNSNetworkInfo {
    std::optional<std::string> package;
    std::optional<std::string> path;
    std::optional<std::string> version;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DNSNetworkInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("package", &DNSNetworkInfo::package),
        ::CDY::utils::json_field("path", &DNSNetworkInfo::path),
        ::CDY::utils::json_field("version", &DNSNetworkInfo::version)
    };
}

struct DeviceInfo {
    std::optional<std::string> id;
    std::optional<std::string> source;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DeviceInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("id", &DeviceInfo::id),
        ::CDY::utils::json_field("source", &DeviceInfo::source)
    };
}

struct DisconnectRequest {
    std::optional<std::string> Container;
    std::optional<bool> Force;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DisconnectRequest>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Container", &DisconnectRequest::Container),
        ::CDY::utils::json_field("Force", &DisconnectRequest::Force)
    };
}

struct DistributionInfo {
    std::optional<std::string> codename;
    std::optional<std::string> distribution;
    std::optional<std::string> variant;
    std::optional<std::string> version;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DistributionInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("codename", &DistributionInfo::codename),
        ::CDY::utils::json_field("distribution", &DistributionInfo::distribution),
        ::CDY::utils::json_field("variant", &DistributionInfo::variant),
        ::CDY::utils::json_field("version", &DistributionInfo::version)
    };
}

struct DistributionInspect {
    std::optional<::CDY::container_api::types::podman::Descriptor> Descriptor;
    std::optional<std::vector<::CDY::container_api::types::podman::Platform>> Platforms;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DistributionInspect>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Descriptor", &DistributionInspect::Descriptor),
        ::CDY::utils::json_field("Platforms", &DistributionInspect::Platforms)
    };
}

struct DockerOCIImageConfig_ExposedPorts_Value {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DockerOCIImageConfig_ExposedPorts_Value>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct DockerOCIImageConfig_Volumes_Value {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DockerOCIImageConfig_Volumes_Value>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct DockerOCIImageConfig {
    std::optional<bool> ArgsEscaped;
    std::optional<std::vector<std::string>> Cmd;
    std::optional<std::vector<std::string>> Entrypoint;
    std::optional<std::vector<std::string>> Env;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::DockerOCIImageConfig_ExposedPorts_Value>> ExposedPorts;
    std::optional<::CDY::container_api::types::podman::HealthcheckConfig> Healthcheck;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::vector<std::string>> OnBuild;
    std::optional<std::vector<std::string>> Shell;
    std::optional<std::string> StopSignal;
    std::optional<std::string> User;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::DockerOCIImageConfig_Volumes_Value>> Volumes;
    std::optional<std::string> WorkingDir;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DockerOCIImageConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ArgsEscaped", &DockerOCIImageConfig::ArgsEscaped),
        ::CDY::utils::json_field("Cmd", &DockerOCIImageConfig::Cmd),
        ::CDY::utils::json_field("Entrypoint", &DockerOCIImageConfig::Entrypoint),
        ::CDY::utils::json_field("Env", &DockerOCIImageConfig::Env),
        ::CDY::utils::json_field("ExposedPorts", &DockerOCIImageConfig::ExposedPorts),
        ::CDY::utils::json_field("Healthcheck", &DockerOCIImageConfig::Healthcheck),
        ::CDY::utils::json_field("Labels", &DockerOCIImageConfig::Labels),
        ::CDY::utils::json_field("OnBuild", &DockerOCIImageConfig::OnBuild),
        ::CDY::utils::json_field("Shell", &DockerOCIImageConfig::Shell),
        ::CDY::utils::json_field("StopSignal", &DockerOCIImageConfig::StopSignal),
        ::CDY::utils::json_field("User", &DockerOCIImageConfig::User),
        ::CDY::utils::json_field("Volumes", &DockerOCIImageConfig::Volumes),
        ::CDY::utils::json_field("WorkingDir", &DockerOCIImageConfig::WorkingDir)
    };
}

struct DriverData {
    std::optional<std::map<std::string, std::string>> Data;
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DriverData>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Data", &DriverData::Data),
        ::CDY::utils::json_field("Name", &DriverData::Name)
    };
}

struct EndpointResource {
    std::optional<std::string> EndpointID;
    std::optional<std::string> IPv4Address;
    std::optional<std::string> IPv6Address;
    std::optional<std::string> MacAddress;
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<EndpointResource>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("EndpointID", &EndpointResource::EndpointID),
        ::CDY::utils::json_field("IPv4Address", &EndpointResource::IPv4Address),
        ::CDY::utils::json_field("IPv6Address", &EndpointResource::IPv6Address),
        ::CDY::utils::json_field("MacAddress", &EndpointResource::MacAddress),
        ::CDY::utils::json_field("Name", &EndpointResource::Name)
    };
}

struct HealthcheckResult {
    std::optional<std::string> End;
    std::optional<std::int64_t> ExitCode;
    std::optional<std::string> Output;
    std::optional<std::string> Start;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<HealthcheckResult>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("End", &HealthcheckResult::End),
        ::CDY::utils::json_field("ExitCode", &HealthcheckResult::ExitCode),
        ::CDY::utils::json_field("Output", &HealthcheckResult::Output),
        ::CDY::utils::json_field("Start", &HealthcheckResult::Start)
    };
}

struct Health {
    std::optional<std::int64_t> FailingStreak;
    std::optional<std::vector<::CDY::container_api::types::podman::HealthcheckResult>> Log;
    std::optional<std::string> Status;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Health>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("FailingStreak", &Health::FailingStreak),
        ::CDY::utils::json_field("Log", &Health::Log),
        ::CDY::utils::json_field("Status", &Health::Status)
    };
}

struct HealthCheckLog {
    std::optional<std::string> End;
    std::optional<std::int64_t> ExitCode;
    std::optional<std::string> Output;
    std::optional<std::string> Start;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<HealthCheckLog>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("End", &HealthCheckLog::End),
        ::CDY::utils::json_field("ExitCode", &HealthCheckLog::ExitCode),
        ::CDY::utils::json_field("Output", &HealthCheckLog::Output),
        ::CDY::utils::json_field("Start", &HealthCheckLog::Start)
    };
}

struct HealthCheckResults {
    std::optional<std::int64_t> FailingStreak;
    std::optional<std::vector<::CDY::container_api::types::podman::HealthCheckLog>> Log;
    std::optional<std::string> Status;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<HealthCheckResults>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("FailingStreak", &HealthCheckResults::FailingStreak),
        ::CDY::utils::json_field("Log", &HealthCheckResults::Log),
        ::CDY::utils::json_field("Status", &HealthCheckResults::Status)
    };
}

struct History {
    std::optional<std::string> author;
    std::optional<std::string> comment;
    std::optional<std::string> created;
    std::optional<std::string> created_by;
    std::optional<bool> empty_layer;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<History>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("author", &History::author),
        ::CDY::utils::json_field("comment", &History::comment),
        ::CDY::utils::json_field("created", &History::created),
        ::CDY::utils::json_field("created_by", &History::created_by),
        ::CDY::utils::json_field("empty_layer", &History::empty_layer)
    };
}

struct HistoryResponse {
    std::optional<std::string> Comment;
    std::optional<std::int64_t> Created;
    std::optional<std::string> CreatedBy;
    std::optional<std::string> Id;
    std::optional<std::int64_t> Size;
    std::optional<std::vector<std::string>> Tags;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<HistoryResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Comment", &HistoryResponse::Comment),
        ::CDY::utils::json_field("Created", &HistoryResponse::Created),
        ::CDY::utils::json_field("CreatedBy", &HistoryResponse::CreatedBy),
        ::CDY::utils::json_field("Id", &HistoryResponse::Id),
        ::CDY::utils::json_field("Size", &HistoryResponse::Size),
        ::CDY::utils::json_field("Tags", &HistoryResponse::Tags)
    };
}

struct IDMappings {
    std::optional<std::vector<::CDY::container_api::types::podman::IDMap>> gidmap;
    std::optional<std::vector<::CDY::container_api::types::podman::IDMap>> uidmap;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<IDMappings>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("gidmap", &IDMappings::gidmap),
        ::CDY::utils::json_field("uidmap", &IDMappings::uidmap)
    };
}

struct NetworkInfo {
    std::optional<std::string> backend;
    std::optional<std::string> defaultNetwork;
    std::optional<::CDY::container_api::types::podman::DNSNetworkInfo> dns;
    std::optional<std::string> package;
    std::optional<std::string> path;
    std::optional<std::string> version;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("backend", &NetworkInfo::backend),
        ::CDY::utils::json_field("defaultNetwork", &NetworkInfo::defaultNetwork),
        ::CDY::utils::json_field("dns", &NetworkInfo::dns),
        ::CDY::utils::json_field("package", &NetworkInfo::package),
        ::CDY::utils::json_field("path", &NetworkInfo::path),
        ::CDY::utils::json_field("version", &NetworkInfo::version)
    };
}

struct OCIRuntimeInfo {
    std::optional<std::string> features;
    std::optional<std::string> name;
    std::optional<std::string> package;
    std::optional<std::string> path;
    std::optional<std::string> version;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<OCIRuntimeInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("features", &OCIRuntimeInfo::features),
        ::CDY::utils::json_field("name", &OCIRuntimeInfo::name),
        ::CDY::utils::json_field("package", &OCIRuntimeInfo::package),
        ::CDY::utils::json_field("path", &OCIRuntimeInfo::path),
        ::CDY::utils::json_field("version", &OCIRuntimeInfo::version)
    };
}

struct PastaInfo {
    std::optional<std::string> executable;
    std::optional<std::string> package;
    std::optional<std::string> version;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PastaInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("executable", &PastaInfo::executable),
        ::CDY::utils::json_field("package", &PastaInfo::package),
        ::CDY::utils::json_field("version", &PastaInfo::version)
    };
}

struct RemoteSocket {
    std::optional<bool> exists;
    std::optional<std::string> path;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<RemoteSocket>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("exists", &RemoteSocket::exists),
        ::CDY::utils::json_field("path", &RemoteSocket::path)
    };
}

struct SecurityInfo {
    std::optional<bool> apparmorEnabled;
    std::optional<std::string> capabilities;
    std::optional<bool> rootless;
    std::optional<bool> seccompEnabled;
    std::optional<std::string> seccompProfilePath;
    std::optional<bool> selinuxEnabled;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SecurityInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("apparmorEnabled", &SecurityInfo::apparmorEnabled),
        ::CDY::utils::json_field("capabilities", &SecurityInfo::capabilities),
        ::CDY::utils::json_field("rootless", &SecurityInfo::rootless),
        ::CDY::utils::json_field("seccompEnabled", &SecurityInfo::seccompEnabled),
        ::CDY::utils::json_field("seccompProfilePath", &SecurityInfo::seccompProfilePath),
        ::CDY::utils::json_field("selinuxEnabled", &SecurityInfo::selinuxEnabled)
    };
}

struct HostInfo {
    std::optional<std::string> arch;
    std::optional<std::string> buildahVersion;
    std::optional<std::vector<std::string>> cdiSpecDirs;
    std::optional<std::vector<std::string>> cgroupControllers;
    std::optional<std::string> cgroupManager;
    std::optional<std::string> cgroupVersion;
    std::optional<::CDY::container_api::types::podman::ConmonInfo> conmon;
    std::optional<::CDY::container_api::types::podman::CPUUsage> cpuUtilization;
    std::optional<std::int64_t> cpus;
    std::optional<std::string> databaseBackend;
    std::optional<std::vector<::CDY::container_api::types::podman::DeviceInfo>> discoveredDevices;
    std::optional<::CDY::container_api::types::podman::DistributionInfo> distribution;
    std::optional<std::vector<std::string>> emulatedArchitectures;
    std::optional<std::string> eventLogger;
    std::optional<std::uint32_t> freeLocks;
    std::optional<std::string> hostname;
    std::optional<::CDY::container_api::types::podman::IDMappings> idMappings;
    std::optional<std::string> kernel;
    std::optional<std::string> linkmode;
    std::optional<std::string> logDriver;
    std::optional<std::int64_t> memAvailable;
    std::optional<std::int64_t> memFree;
    std::optional<std::int64_t> memTotal;
    std::optional<std::string> networkBackend;
    std::optional<::CDY::container_api::types::podman::NetworkInfo> networkBackendInfo;
    std::optional<::CDY::container_api::types::podman::OCIRuntimeInfo> ociRuntime;
    std::optional<std::string> os;
    std::optional<::CDY::container_api::types::podman::PastaInfo> pasta;
    std::optional<::CDY::container_api::types::podman::RemoteSocket> remoteSocket;
    std::optional<std::string> rootlessNetworkCmd;
    std::optional<std::string> rootlessPortForwarder;
    // omitted: runtimeInfo (free-form, error or recursive)
    std::optional<::CDY::container_api::types::podman::SecurityInfo> security;
    std::optional<bool> serviceIsRemote;
    std::optional<std::int64_t> swapFree;
    std::optional<std::int64_t> swapTotal;
    std::optional<std::string> uptime;
    std::optional<std::string> variant;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<HostInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("arch", &HostInfo::arch),
        ::CDY::utils::json_field("buildahVersion", &HostInfo::buildahVersion),
        ::CDY::utils::json_field("cdiSpecDirs", &HostInfo::cdiSpecDirs),
        ::CDY::utils::json_field("cgroupControllers", &HostInfo::cgroupControllers),
        ::CDY::utils::json_field("cgroupManager", &HostInfo::cgroupManager),
        ::CDY::utils::json_field("cgroupVersion", &HostInfo::cgroupVersion),
        ::CDY::utils::json_field("conmon", &HostInfo::conmon),
        ::CDY::utils::json_field("cpuUtilization", &HostInfo::cpuUtilization),
        ::CDY::utils::json_field("cpus", &HostInfo::cpus),
        ::CDY::utils::json_field("databaseBackend", &HostInfo::databaseBackend),
        ::CDY::utils::json_field("discoveredDevices", &HostInfo::discoveredDevices),
        ::CDY::utils::json_field("distribution", &HostInfo::distribution),
        ::CDY::utils::json_field("emulatedArchitectures", &HostInfo::emulatedArchitectures),
        ::CDY::utils::json_field("eventLogger", &HostInfo::eventLogger),
        ::CDY::utils::json_field("freeLocks", &HostInfo::freeLocks),
        ::CDY::utils::json_field("hostname", &HostInfo::hostname),
        ::CDY::utils::json_field("idMappings", &HostInfo::idMappings),
        ::CDY::utils::json_field("kernel", &HostInfo::kernel),
        ::CDY::utils::json_field("linkmode", &HostInfo::linkmode),
        ::CDY::utils::json_field("logDriver", &HostInfo::logDriver),
        ::CDY::utils::json_field("memAvailable", &HostInfo::memAvailable),
        ::CDY::utils::json_field("memFree", &HostInfo::memFree),
        ::CDY::utils::json_field("memTotal", &HostInfo::memTotal),
        ::CDY::utils::json_field("networkBackend", &HostInfo::networkBackend),
        ::CDY::utils::json_field("networkBackendInfo", &HostInfo::networkBackendInfo),
        ::CDY::utils::json_field("ociRuntime", &HostInfo::ociRuntime),
        ::CDY::utils::json_field("os", &HostInfo::os),
        ::CDY::utils::json_field("pasta", &HostInfo::pasta),
        ::CDY::utils::json_field("remoteSocket", &HostInfo::remoteSocket),
        ::CDY::utils::json_field("rootlessNetworkCmd", &HostInfo::rootlessNetworkCmd),
        ::CDY::utils::json_field("rootlessPortForwarder", &HostInfo::rootlessPortForwarder),
        ::CDY::utils::json_field("security", &HostInfo::security),
        ::CDY::utils::json_field("serviceIsRemote", &HostInfo::serviceIsRemote),
        ::CDY::utils::json_field("swapFree", &HostInfo::swapFree),
        ::CDY::utils::json_field("swapTotal", &HostInfo::swapTotal),
        ::CDY::utils::json_field("uptime", &HostInfo::uptime),
        ::CDY::utils::json_field("variant", &HostInfo::variant)
    };
}

struct IDResponse {
    std::optional<std::string> Id;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<IDResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &IDResponse::Id)
    };
}

struct SubnetStatus {
    std::optional<std::uint64_t> DynamicIPsAvailable;
    std::optional<std::uint64_t> IPsInUse;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SubnetStatus>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("DynamicIPsAvailable", &SubnetStatus::DynamicIPsAvailable),
        ::CDY::utils::json_field("IPsInUse", &SubnetStatus::IPsInUse)
    };
}

struct IPAMStatus {
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::SubnetStatus>> Subnets;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<IPAMStatus>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Subnets", &IPAMStatus::Subnets)
    };
}

struct PullIdentity {
    std::optional<std::string> Repository;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PullIdentity>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Repository", &PullIdentity::Repository)
    };
}

struct SignerIdentity {
    std::optional<std::string> BuildConfigDigest;
    std::optional<std::string> BuildConfigURI;
    std::optional<std::string> BuildSignerDigest;
    std::optional<std::string> BuildSignerURI;
    std::optional<std::string> BuildTrigger;
    std::optional<std::string> CertificateIssuer;
    std::optional<std::string> Issuer;
    std::optional<std::string> RunInvocationURI;
    std::optional<std::string> RunnerEnvironment;
    std::optional<std::string> SourceRepositoryDigest;
    std::optional<std::string> SourceRepositoryIdentifier;
    std::optional<std::string> SourceRepositoryOwnerIdentifier;
    std::optional<std::string> SourceRepositoryOwnerURI;
    std::optional<std::string> SourceRepositoryRef;
    std::optional<std::string> SourceRepositoryURI;
    std::optional<std::string> SourceRepositoryVisibilityAtSigning;
    std::optional<std::string> SubjectAlternativeName;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SignerIdentity>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("BuildConfigDigest", &SignerIdentity::BuildConfigDigest),
        ::CDY::utils::json_field("BuildConfigURI", &SignerIdentity::BuildConfigURI),
        ::CDY::utils::json_field("BuildSignerDigest", &SignerIdentity::BuildSignerDigest),
        ::CDY::utils::json_field("BuildSignerURI", &SignerIdentity::BuildSignerURI),
        ::CDY::utils::json_field("BuildTrigger", &SignerIdentity::BuildTrigger),
        ::CDY::utils::json_field("CertificateIssuer", &SignerIdentity::CertificateIssuer),
        ::CDY::utils::json_field("Issuer", &SignerIdentity::Issuer),
        ::CDY::utils::json_field("RunInvocationURI", &SignerIdentity::RunInvocationURI),
        ::CDY::utils::json_field("RunnerEnvironment", &SignerIdentity::RunnerEnvironment),
        ::CDY::utils::json_field("SourceRepositoryDigest", &SignerIdentity::SourceRepositoryDigest),
        ::CDY::utils::json_field("SourceRepositoryIdentifier", &SignerIdentity::SourceRepositoryIdentifier),
        ::CDY::utils::json_field("SourceRepositoryOwnerIdentifier", &SignerIdentity::SourceRepositoryOwnerIdentifier),
        ::CDY::utils::json_field("SourceRepositoryOwnerURI", &SignerIdentity::SourceRepositoryOwnerURI),
        ::CDY::utils::json_field("SourceRepositoryRef", &SignerIdentity::SourceRepositoryRef),
        ::CDY::utils::json_field("SourceRepositoryURI", &SignerIdentity::SourceRepositoryURI),
        ::CDY::utils::json_field("SourceRepositoryVisibilityAtSigning", &SignerIdentity::SourceRepositoryVisibilityAtSigning),
        ::CDY::utils::json_field("SubjectAlternativeName", &SignerIdentity::SubjectAlternativeName)
    };
}

struct SignatureTimestamp {
    std::optional<std::string> Timestamp;
    std::optional<std::string> Type;
    std::optional<std::string> URI;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SignatureTimestamp>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Timestamp", &SignatureTimestamp::Timestamp),
        ::CDY::utils::json_field("Type", &SignatureTimestamp::Type),
        ::CDY::utils::json_field("URI", &SignatureTimestamp::URI)
    };
}

struct SignatureIdentity {
    std::optional<std::string> DockerReference;
    std::optional<std::string> Error;
    std::optional<std::string> KnownSigner;
    std::optional<std::string> Name;
    std::optional<std::string> SignatureType;
    std::optional<::CDY::container_api::types::podman::SignerIdentity> Signer;
    std::optional<std::vector<::CDY::container_api::types::podman::SignatureTimestamp>> Timestamps;
    std::optional<std::vector<std::string>> Warnings;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SignatureIdentity>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("DockerReference", &SignatureIdentity::DockerReference),
        ::CDY::utils::json_field("Error", &SignatureIdentity::Error),
        ::CDY::utils::json_field("KnownSigner", &SignatureIdentity::KnownSigner),
        ::CDY::utils::json_field("Name", &SignatureIdentity::Name),
        ::CDY::utils::json_field("SignatureType", &SignatureIdentity::SignatureType),
        ::CDY::utils::json_field("Signer", &SignatureIdentity::Signer),
        ::CDY::utils::json_field("Timestamps", &SignatureIdentity::Timestamps),
        ::CDY::utils::json_field("Warnings", &SignatureIdentity::Warnings)
    };
}

struct Identity {
    std::optional<std::vector<::CDY::container_api::types::podman::BuildIdentity>> Build;
    std::optional<std::vector<::CDY::container_api::types::podman::PullIdentity>> Pull;
    std::optional<std::vector<::CDY::container_api::types::podman::SignatureIdentity>> Signature;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Identity>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Build", &Identity::Build),
        ::CDY::utils::json_field("Pull", &Identity::Pull),
        ::CDY::utils::json_field("Signature", &Identity::Signature)
    };
}

struct ImageConfig_ExposedPorts_Value {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageConfig_ExposedPorts_Value>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct ImageConfig_Volumes_Value {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageConfig_Volumes_Value>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct ImageConfig {
    std::optional<bool> ArgsEscaped;
    std::optional<std::vector<std::string>> Cmd;
    std::optional<std::vector<std::string>> Entrypoint;
    std::optional<std::vector<std::string>> Env;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::ImageConfig_ExposedPorts_Value>> ExposedPorts;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> StopSignal;
    std::optional<std::string> User;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::ImageConfig_Volumes_Value>> Volumes;
    std::optional<std::string> WorkingDir;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ArgsEscaped", &ImageConfig::ArgsEscaped),
        ::CDY::utils::json_field("Cmd", &ImageConfig::Cmd),
        ::CDY::utils::json_field("Entrypoint", &ImageConfig::Entrypoint),
        ::CDY::utils::json_field("Env", &ImageConfig::Env),
        ::CDY::utils::json_field("ExposedPorts", &ImageConfig::ExposedPorts),
        ::CDY::utils::json_field("Labels", &ImageConfig::Labels),
        ::CDY::utils::json_field("StopSignal", &ImageConfig::StopSignal),
        ::CDY::utils::json_field("User", &ImageConfig::User),
        ::CDY::utils::json_field("Volumes", &ImageConfig::Volumes),
        ::CDY::utils::json_field("WorkingDir", &ImageConfig::WorkingDir)
    };
}

struct LibpodDriverData {
    std::optional<std::map<std::string, std::string>> Data;
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LibpodDriverData>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Data", &LibpodDriverData::Data),
        ::CDY::utils::json_field("Name", &LibpodDriverData::Name)
    };
}

struct InspectRootFS {
    std::optional<std::vector<std::string>> Layers;
    std::optional<std::string> Type;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectRootFS>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Layers", &InspectRootFS::Layers),
        ::CDY::utils::json_field("Type", &InspectRootFS::Type)
    };
}

struct ImageData {
    std::optional<std::map<std::string, std::string>> Annotations;
    std::optional<std::string> Architecture;
    std::optional<std::string> Author;
    std::optional<std::string> Comment;
    std::optional<::CDY::container_api::types::podman::ImageConfig> Config;
    std::optional<std::string> Created;
    std::optional<std::string> Digest;
    std::optional<::CDY::container_api::types::podman::LibpodDriverData> GraphDriver;
    std::optional<::CDY::container_api::types::podman::Schema2HealthConfig> Healthcheck;
    std::optional<std::vector<::CDY::container_api::types::podman::History>> History;
    std::optional<std::string> Id;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> ManifestType;
    std::optional<std::vector<std::string>> NamesHistory;
    std::optional<std::string> Os;
    std::optional<std::string> Parent;
    std::optional<std::vector<std::string>> RepoDigests;
    std::optional<std::vector<std::string>> RepoTags;
    std::optional<::CDY::container_api::types::podman::InspectRootFS> RootFS;
    std::optional<std::int64_t> Size;
    std::optional<std::string> User;
    std::optional<std::string> Version;
    std::optional<std::int64_t> VirtualSize;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageData>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Annotations", &ImageData::Annotations),
        ::CDY::utils::json_field("Architecture", &ImageData::Architecture),
        ::CDY::utils::json_field("Author", &ImageData::Author),
        ::CDY::utils::json_field("Comment", &ImageData::Comment),
        ::CDY::utils::json_field("Config", &ImageData::Config),
        ::CDY::utils::json_field("Created", &ImageData::Created),
        ::CDY::utils::json_field("Digest", &ImageData::Digest),
        ::CDY::utils::json_field("GraphDriver", &ImageData::GraphDriver),
        ::CDY::utils::json_field("Healthcheck", &ImageData::Healthcheck),
        ::CDY::utils::json_field("History", &ImageData::History),
        ::CDY::utils::json_field("Id", &ImageData::Id),
        ::CDY::utils::json_field("Labels", &ImageData::Labels),
        ::CDY::utils::json_field("ManifestType", &ImageData::ManifestType),
        ::CDY::utils::json_field("NamesHistory", &ImageData::NamesHistory),
        ::CDY::utils::json_field("Os", &ImageData::Os),
        ::CDY::utils::json_field("Parent", &ImageData::Parent),
        ::CDY::utils::json_field("RepoDigests", &ImageData::RepoDigests),
        ::CDY::utils::json_field("RepoTags", &ImageData::RepoTags),
        ::CDY::utils::json_field("RootFS", &ImageData::RootFS),
        ::CDY::utils::json_field("Size", &ImageData::Size),
        ::CDY::utils::json_field("User", &ImageData::User),
        ::CDY::utils::json_field("Version", &ImageData::Version),
        ::CDY::utils::json_field("VirtualSize", &ImageData::VirtualSize)
    };
}

struct ImageImportReport {
    std::optional<std::string> Id;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageImportReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &ImageImportReport::Id)
    };
}

struct ImageProperties_Size {
    std::optional<std::int64_t> Unpacked;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageProperties_Size>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Unpacked", &ImageProperties_Size::Unpacked)
    };
}

struct ImageProperties {
    std::optional<std::vector<std::string>> Containers;
    std::optional<::CDY::container_api::types::podman::Identity> Identity;
    std::optional<::CDY::container_api::types::podman::Platform> Platform;
    std::optional<::CDY::container_api::types::podman::ImageProperties_Size> Size;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageProperties>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Containers", &ImageProperties::Containers),
        ::CDY::utils::json_field("Identity", &ImageProperties::Identity),
        ::CDY::utils::json_field("Platform", &ImageProperties::Platform),
        ::CDY::utils::json_field("Size", &ImageProperties::Size)
    };
}

struct ManifestSummary_Size {
    std::optional<std::int64_t> Content;
    std::optional<std::int64_t> Total;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ManifestSummary_Size>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Content", &ManifestSummary_Size::Content),
        ::CDY::utils::json_field("Total", &ManifestSummary_Size::Total)
    };
}

struct ManifestSummary {
    std::optional<::CDY::container_api::types::podman::AttestationProperties> AttestationData;
    std::optional<bool> Available;
    std::optional<::CDY::container_api::types::podman::Descriptor> Descriptor;
    std::optional<std::string> ID;
    std::optional<::CDY::container_api::types::podman::ImageProperties> ImageData;
    std::optional<std::string> Kind;
    std::optional<::CDY::container_api::types::podman::ManifestSummary_Size> Size;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ManifestSummary>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AttestationData", &ManifestSummary::AttestationData),
        ::CDY::utils::json_field("Available", &ManifestSummary::Available),
        ::CDY::utils::json_field("Descriptor", &ManifestSummary::Descriptor),
        ::CDY::utils::json_field("ID", &ManifestSummary::ID),
        ::CDY::utils::json_field("ImageData", &ManifestSummary::ImageData),
        ::CDY::utils::json_field("Kind", &ManifestSummary::Kind),
        ::CDY::utils::json_field("Size", &ManifestSummary::Size)
    };
}

struct Metadata {
    std::optional<std::string> LastTagTime;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Metadata>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("LastTagTime", &Metadata::LastTagTime)
    };
}

struct RootFS {
    std::optional<std::vector<std::string>> Layers;
    std::optional<std::string> Type;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<RootFS>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Layers", &RootFS::Layers),
        ::CDY::utils::json_field("Type", &RootFS::Type)
    };
}

struct ImageInspect {
    std::optional<std::string> Architecture;
    std::optional<std::string> Author;
    std::optional<std::string> Comment;
    std::optional<::CDY::container_api::types::podman::DockerOCIImageConfig> Config;
    std::optional<std::string> Container;
    std::optional<::CDY::container_api::types::podman::Config> ContainerConfig;
    std::optional<std::string> Created;
    std::optional<::CDY::container_api::types::podman::Descriptor> Descriptor;
    std::optional<std::string> DockerVersion;
    std::optional<::CDY::container_api::types::podman::DriverData> GraphDriver;
    std::optional<std::string> Id;
    std::optional<::CDY::container_api::types::podman::Identity> Identity;
    std::optional<std::vector<::CDY::container_api::types::podman::ManifestSummary>> Manifests;
    std::optional<::CDY::container_api::types::podman::Metadata> Metadata;
    std::optional<std::string> Os;
    std::optional<std::string> OsVersion;
    std::optional<std::string> Parent;
    std::optional<std::vector<std::string>> RepoDigests;
    std::optional<std::vector<std::string>> RepoTags;
    std::optional<::CDY::container_api::types::podman::RootFS> RootFS;
    std::optional<std::int64_t> Size;
    std::optional<std::string> Variant;
    std::optional<std::int64_t> VirtualSize;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageInspect>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Architecture", &ImageInspect::Architecture),
        ::CDY::utils::json_field("Author", &ImageInspect::Author),
        ::CDY::utils::json_field("Comment", &ImageInspect::Comment),
        ::CDY::utils::json_field("Config", &ImageInspect::Config),
        ::CDY::utils::json_field("Container", &ImageInspect::Container),
        ::CDY::utils::json_field("ContainerConfig", &ImageInspect::ContainerConfig),
        ::CDY::utils::json_field("Created", &ImageInspect::Created),
        ::CDY::utils::json_field("Descriptor", &ImageInspect::Descriptor),
        ::CDY::utils::json_field("DockerVersion", &ImageInspect::DockerVersion),
        ::CDY::utils::json_field("GraphDriver", &ImageInspect::GraphDriver),
        ::CDY::utils::json_field("Id", &ImageInspect::Id),
        ::CDY::utils::json_field("Identity", &ImageInspect::Identity),
        ::CDY::utils::json_field("Manifests", &ImageInspect::Manifests),
        ::CDY::utils::json_field("Metadata", &ImageInspect::Metadata),
        ::CDY::utils::json_field("Os", &ImageInspect::Os),
        ::CDY::utils::json_field("OsVersion", &ImageInspect::OsVersion),
        ::CDY::utils::json_field("Parent", &ImageInspect::Parent),
        ::CDY::utils::json_field("RepoDigests", &ImageInspect::RepoDigests),
        ::CDY::utils::json_field("RepoTags", &ImageInspect::RepoTags),
        ::CDY::utils::json_field("RootFS", &ImageInspect::RootFS),
        ::CDY::utils::json_field("Size", &ImageInspect::Size),
        ::CDY::utils::json_field("Variant", &ImageInspect::Variant),
        ::CDY::utils::json_field("VirtualSize", &ImageInspect::VirtualSize)
    };
}

struct ImageLoadReport {
    std::optional<std::vector<std::string>> Names;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageLoadReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Names", &ImageLoadReport::Names)
    };
}

struct ImageSearchReport {
    std::optional<std::string> Automated;
    std::optional<std::string> Description;
    std::optional<std::string> Index;
    std::optional<std::string> Name;
    std::optional<std::string> Official;
    std::optional<std::int64_t> Stars;
    std::optional<std::string> Tag;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageSearchReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Automated", &ImageSearchReport::Automated),
        ::CDY::utils::json_field("Description", &ImageSearchReport::Description),
        ::CDY::utils::json_field("Index", &ImageSearchReport::Index),
        ::CDY::utils::json_field("Name", &ImageSearchReport::Name),
        ::CDY::utils::json_field("Official", &ImageSearchReport::Official),
        ::CDY::utils::json_field("Stars", &ImageSearchReport::Stars),
        ::CDY::utils::json_field("Tag", &ImageSearchReport::Tag)
    };
}

struct ImageStore {
    std::optional<std::int64_t> number;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageStore>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("number", &ImageStore::number)
    };
}

struct ImageSummary {
    std::optional<std::int64_t> Containers;
    std::optional<std::int64_t> Created;
    std::optional<::CDY::container_api::types::podman::Descriptor> Descriptor;
    std::optional<std::string> Id;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::vector<::CDY::container_api::types::podman::ManifestSummary>> Manifests;
    std::optional<std::string> ParentId;
    std::optional<std::vector<std::string>> RepoDigests;
    std::optional<std::vector<std::string>> RepoTags;
    std::optional<std::int64_t> SharedSize;
    std::optional<std::int64_t> Size;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageSummary>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Containers", &ImageSummary::Containers),
        ::CDY::utils::json_field("Created", &ImageSummary::Created),
        ::CDY::utils::json_field("Descriptor", &ImageSummary::Descriptor),
        ::CDY::utils::json_field("Id", &ImageSummary::Id),
        ::CDY::utils::json_field("Labels", &ImageSummary::Labels),
        ::CDY::utils::json_field("Manifests", &ImageSummary::Manifests),
        ::CDY::utils::json_field("ParentId", &ImageSummary::ParentId),
        ::CDY::utils::json_field("RepoDigests", &ImageSummary::RepoDigests),
        ::CDY::utils::json_field("RepoTags", &ImageSummary::RepoTags),
        ::CDY::utils::json_field("SharedSize", &ImageSummary::SharedSize),
        ::CDY::utils::json_field("Size", &ImageSummary::Size)
    };
}

struct ImageTreeReport {
    std::optional<std::string> Tree;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageTreeReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Tree", &ImageTreeReport::Tree)
    };
}

struct PeerInfo {
    std::optional<std::string> IP;
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PeerInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("IP", &PeerInfo::IP),
        ::CDY::utils::json_field("Name", &PeerInfo::Name)
    };
}

struct Task {
    std::optional<std::string> EndpointID;
    std::optional<std::string> EndpointIP;
    std::optional<std::map<std::string, std::string>> Info;
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Task>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("EndpointID", &Task::EndpointID),
        ::CDY::utils::json_field("EndpointIP", &Task::EndpointIP),
        ::CDY::utils::json_field("Info", &Task::Info),
        ::CDY::utils::json_field("Name", &Task::Name)
    };
}

struct ServiceInfo {
    std::optional<std::int64_t> LocalLBIndex;
    std::optional<std::vector<std::string>> Ports;
    std::optional<std::vector<::CDY::container_api::types::podman::Task>> Tasks;
    std::optional<std::string> VIP;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("LocalLBIndex", &ServiceInfo::LocalLBIndex),
        ::CDY::utils::json_field("Ports", &ServiceInfo::Ports),
        ::CDY::utils::json_field("Tasks", &ServiceInfo::Tasks),
        ::CDY::utils::json_field("VIP", &ServiceInfo::VIP)
    };
}

struct Status {
    std::optional<::CDY::container_api::types::podman::IPAMStatus> IPAM;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Status>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("IPAM", &Status::IPAM)
    };
}

struct Inspect {
    std::optional<bool> Attachable;
    std::optional<::CDY::container_api::types::podman::ConfigReference> ConfigFrom;
    std::optional<bool> ConfigOnly;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::EndpointResource>> Containers;
    std::optional<std::string> Created;
    std::optional<std::string> Driver;
    std::optional<bool> EnableIPv4;
    std::optional<bool> EnableIPv6;
    std::optional<::CDY::container_api::types::podman::IPAM> IPAM;
    std::optional<std::string> Id;
    std::optional<bool> Ingress;
    std::optional<bool> Internal;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Options;
    std::optional<std::vector<::CDY::container_api::types::podman::PeerInfo>> Peers;
    std::optional<std::string> Scope;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::ServiceInfo>> Services;
    std::optional<::CDY::container_api::types::podman::Status> Status;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Inspect>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Attachable", &Inspect::Attachable),
        ::CDY::utils::json_field("ConfigFrom", &Inspect::ConfigFrom),
        ::CDY::utils::json_field("ConfigOnly", &Inspect::ConfigOnly),
        ::CDY::utils::json_field("Containers", &Inspect::Containers),
        ::CDY::utils::json_field("Created", &Inspect::Created),
        ::CDY::utils::json_field("Driver", &Inspect::Driver),
        ::CDY::utils::json_field("EnableIPv4", &Inspect::EnableIPv4),
        ::CDY::utils::json_field("EnableIPv6", &Inspect::EnableIPv6),
        ::CDY::utils::json_field("IPAM", &Inspect::IPAM),
        ::CDY::utils::json_field("Id", &Inspect::Id),
        ::CDY::utils::json_field("Ingress", &Inspect::Ingress),
        ::CDY::utils::json_field("Internal", &Inspect::Internal),
        ::CDY::utils::json_field("Labels", &Inspect::Labels),
        ::CDY::utils::json_field("Name", &Inspect::Name),
        ::CDY::utils::json_field("Options", &Inspect::Options),
        ::CDY::utils::json_field("Peers", &Inspect::Peers),
        ::CDY::utils::json_field("Scope", &Inspect::Scope),
        ::CDY::utils::json_field("Services", &Inspect::Services),
        ::CDY::utils::json_field("Status", &Inspect::Status)
    };
}

struct InspectAdditionalNetwork {
    std::optional<std::vector<std::string>> AdditionalMACAddresses;
    std::optional<std::vector<std::string>> Aliases;
    std::optional<std::vector<std::string>> DNSNames;
    std::optional<std::map<std::string, std::string>> DriverOpts;
    std::optional<std::string> EndpointID;
    std::optional<std::string> Gateway;
    std::optional<std::string> GlobalIPv6Address;
    std::optional<std::int64_t> GlobalIPv6PrefixLen;
    std::optional<std::map<std::string, std::string>> IPAMConfig;
    std::optional<std::string> IPAddress;
    std::optional<std::int64_t> IPPrefixLen;
    std::optional<std::string> IPv6Gateway;
    std::optional<std::vector<std::string>> Links;
    std::optional<std::string> MacAddress;
    std::optional<std::string> NetworkID;
    std::optional<std::vector<::CDY::container_api::types::podman::Address>> SecondaryIPAddresses;
    std::optional<std::vector<::CDY::container_api::types::podman::Address>> SecondaryIPv6Addresses;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectAdditionalNetwork>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AdditionalMACAddresses", &InspectAdditionalNetwork::AdditionalMACAddresses),
        ::CDY::utils::json_field("Aliases", &InspectAdditionalNetwork::Aliases),
        ::CDY::utils::json_field("DNSNames", &InspectAdditionalNetwork::DNSNames),
        ::CDY::utils::json_field("DriverOpts", &InspectAdditionalNetwork::DriverOpts),
        ::CDY::utils::json_field("EndpointID", &InspectAdditionalNetwork::EndpointID),
        ::CDY::utils::json_field("Gateway", &InspectAdditionalNetwork::Gateway),
        ::CDY::utils::json_field("GlobalIPv6Address", &InspectAdditionalNetwork::GlobalIPv6Address),
        ::CDY::utils::json_field("GlobalIPv6PrefixLen", &InspectAdditionalNetwork::GlobalIPv6PrefixLen),
        ::CDY::utils::json_field("IPAMConfig", &InspectAdditionalNetwork::IPAMConfig),
        ::CDY::utils::json_field("IPAddress", &InspectAdditionalNetwork::IPAddress),
        ::CDY::utils::json_field("IPPrefixLen", &InspectAdditionalNetwork::IPPrefixLen),
        ::CDY::utils::json_field("IPv6Gateway", &InspectAdditionalNetwork::IPv6Gateway),
        ::CDY::utils::json_field("Links", &InspectAdditionalNetwork::Links),
        ::CDY::utils::json_field("MacAddress", &InspectAdditionalNetwork::MacAddress),
        ::CDY::utils::json_field("NetworkID", &InspectAdditionalNetwork::NetworkID),
        ::CDY::utils::json_field("SecondaryIPAddresses", &InspectAdditionalNetwork::SecondaryIPAddresses),
        ::CDY::utils::json_field("SecondaryIPv6Addresses", &InspectAdditionalNetwork::SecondaryIPv6Addresses)
    };
}

struct InspectBlkioThrottleDevice {
    std::optional<std::string> Path;
    std::optional<std::uint64_t> Rate;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectBlkioThrottleDevice>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Path", &InspectBlkioThrottleDevice::Path),
        ::CDY::utils::json_field("Rate", &InspectBlkioThrottleDevice::Rate)
    };
}

struct InspectBlkioWeightDevice {
    std::optional<std::string> Path;
    std::optional<std::uint16_t> Weight;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectBlkioWeightDevice>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Path", &InspectBlkioWeightDevice::Path),
        ::CDY::utils::json_field("Weight", &InspectBlkioWeightDevice::Weight)
    };
}

struct InspectContainerConfig_ExposedPorts_Value {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectContainerConfig_ExposedPorts_Value>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct InspectSecret {
    std::optional<std::uint32_t> GID;
    std::optional<std::string> ID;
    std::optional<std::uint32_t> Mode;
    std::optional<std::string> Name;
    std::optional<std::uint32_t> UID;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectSecret>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("GID", &InspectSecret::GID),
        ::CDY::utils::json_field("ID", &InspectSecret::ID),
        ::CDY::utils::json_field("Mode", &InspectSecret::Mode),
        ::CDY::utils::json_field("Name", &InspectSecret::Name),
        ::CDY::utils::json_field("UID", &InspectSecret::UID)
    };
}

struct InspectContainerConfig_Volumes_Value {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectContainerConfig_Volumes_Value>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct InspectContainerConfig {
    std::optional<std::map<std::string, std::string>> Annotations;
    std::optional<bool> AttachStderr;
    std::optional<bool> AttachStdin;
    std::optional<bool> AttachStdout;
    std::optional<std::vector<std::string>> ChrootDirs;
    std::optional<std::vector<std::string>> Cmd;
    std::optional<std::vector<std::string>> CreateCommand;
    std::optional<std::string> Domainname;
    std::optional<std::vector<std::string>> Entrypoint;
    std::optional<std::vector<std::string>> Env;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::InspectContainerConfig_ExposedPorts_Value>> ExposedPorts;
    std::optional<std::string> HealthLogDestination;
    std::optional<::CDY::container_api::types::podman::Schema2HealthConfig> Healthcheck;
    std::optional<std::uint64_t> HealthcheckMaxLogCount;
    std::optional<std::uint64_t> HealthcheckMaxLogSize;
    std::optional<std::string> HealthcheckOnFailureAction;
    std::optional<std::string> Hostname;
    std::optional<std::string> Image;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> OnBuild;
    std::optional<bool> OpenStdin;
    std::optional<bool> Passwd;
    std::optional<std::vector<::CDY::container_api::types::podman::InspectSecret>> Secrets;
    std::optional<::CDY::container_api::types::podman::StartupHealthCheck> StartupHealthCheck;
    std::optional<bool> StdinOnce;
    std::optional<std::string> StopSignal;
    std::optional<std::uint64_t> StopTimeout;
    std::optional<bool> SystemdMode;
    std::optional<std::uint64_t> Timeout;
    std::optional<std::string> Timezone;
    std::optional<bool> Tty;
    std::optional<std::string> Umask;
    std::optional<std::string> User;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::InspectContainerConfig_Volumes_Value>> Volumes;
    std::optional<std::string> WorkingDir;
    std::optional<std::string> sdNotifyMode;
    std::optional<std::string> sdNotifySocket;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectContainerConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Annotations", &InspectContainerConfig::Annotations),
        ::CDY::utils::json_field("AttachStderr", &InspectContainerConfig::AttachStderr),
        ::CDY::utils::json_field("AttachStdin", &InspectContainerConfig::AttachStdin),
        ::CDY::utils::json_field("AttachStdout", &InspectContainerConfig::AttachStdout),
        ::CDY::utils::json_field("ChrootDirs", &InspectContainerConfig::ChrootDirs),
        ::CDY::utils::json_field("Cmd", &InspectContainerConfig::Cmd),
        ::CDY::utils::json_field("CreateCommand", &InspectContainerConfig::CreateCommand),
        ::CDY::utils::json_field("Domainname", &InspectContainerConfig::Domainname),
        ::CDY::utils::json_field("Entrypoint", &InspectContainerConfig::Entrypoint),
        ::CDY::utils::json_field("Env", &InspectContainerConfig::Env),
        ::CDY::utils::json_field("ExposedPorts", &InspectContainerConfig::ExposedPorts),
        ::CDY::utils::json_field("HealthLogDestination", &InspectContainerConfig::HealthLogDestination),
        ::CDY::utils::json_field("Healthcheck", &InspectContainerConfig::Healthcheck),
        ::CDY::utils::json_field("HealthcheckMaxLogCount", &InspectContainerConfig::HealthcheckMaxLogCount),
        ::CDY::utils::json_field("HealthcheckMaxLogSize", &InspectContainerConfig::HealthcheckMaxLogSize),
        ::CDY::utils::json_field("HealthcheckOnFailureAction", &InspectContainerConfig::HealthcheckOnFailureAction),
        ::CDY::utils::json_field("Hostname", &InspectContainerConfig::Hostname),
        ::CDY::utils::json_field("Image", &InspectContainerConfig::Image),
        ::CDY::utils::json_field("Labels", &InspectContainerConfig::Labels),
        ::CDY::utils::json_field("OnBuild", &InspectContainerConfig::OnBuild),
        ::CDY::utils::json_field("OpenStdin", &InspectContainerConfig::OpenStdin),
        ::CDY::utils::json_field("Passwd", &InspectContainerConfig::Passwd),
        ::CDY::utils::json_field("Secrets", &InspectContainerConfig::Secrets),
        ::CDY::utils::json_field("StartupHealthCheck", &InspectContainerConfig::StartupHealthCheck),
        ::CDY::utils::json_field("StdinOnce", &InspectContainerConfig::StdinOnce),
        ::CDY::utils::json_field("StopSignal", &InspectContainerConfig::StopSignal),
        ::CDY::utils::json_field("StopTimeout", &InspectContainerConfig::StopTimeout),
        ::CDY::utils::json_field("SystemdMode", &InspectContainerConfig::SystemdMode),
        ::CDY::utils::json_field("Timeout", &InspectContainerConfig::Timeout),
        ::CDY::utils::json_field("Timezone", &InspectContainerConfig::Timezone),
        ::CDY::utils::json_field("Tty", &InspectContainerConfig::Tty),
        ::CDY::utils::json_field("Umask", &InspectContainerConfig::Umask),
        ::CDY::utils::json_field("User", &InspectContainerConfig::User),
        ::CDY::utils::json_field("Volumes", &InspectContainerConfig::Volumes),
        ::CDY::utils::json_field("WorkingDir", &InspectContainerConfig::WorkingDir),
        ::CDY::utils::json_field("sdNotifyMode", &InspectContainerConfig::sdNotifyMode),
        ::CDY::utils::json_field("sdNotifySocket", &InspectContainerConfig::sdNotifySocket)
    };
}

struct InspectDevice {
    std::optional<std::string> CgroupPermissions;
    std::optional<std::string> PathInContainer;
    std::optional<std::string> PathOnHost;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectDevice>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CgroupPermissions", &InspectDevice::CgroupPermissions),
        ::CDY::utils::json_field("PathInContainer", &InspectDevice::PathInContainer),
        ::CDY::utils::json_field("PathOnHost", &InspectDevice::PathOnHost)
    };
}

struct InspectIDMappings {
    std::optional<std::vector<std::string>> GidMap;
    std::optional<std::vector<std::string>> UidMap;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectIDMappings>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("GidMap", &InspectIDMappings::GidMap),
        ::CDY::utils::json_field("UidMap", &InspectIDMappings::UidMap)
    };
}

struct InspectLogConfig {
    std::optional<std::map<std::string, std::string>> Config;
    std::optional<std::string> Path;
    std::optional<std::string> Size;
    std::optional<std::string> Tag;
    std::optional<std::string> Type;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectLogConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Config", &InspectLogConfig::Config),
        ::CDY::utils::json_field("Path", &InspectLogConfig::Path),
        ::CDY::utils::json_field("Size", &InspectLogConfig::Size),
        ::CDY::utils::json_field("Tag", &InspectLogConfig::Tag),
        ::CDY::utils::json_field("Type", &InspectLogConfig::Type)
    };
}

struct InspectHostPort {
    std::optional<std::string> HostIp;
    std::optional<std::string> HostPort;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectHostPort>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("HostIp", &InspectHostPort::HostIp),
        ::CDY::utils::json_field("HostPort", &InspectHostPort::HostPort)
    };
}

struct InspectRestartPolicy {
    std::optional<std::uint64_t> MaximumRetryCount;
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectRestartPolicy>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("MaximumRetryCount", &InspectRestartPolicy::MaximumRetryCount),
        ::CDY::utils::json_field("Name", &InspectRestartPolicy::Name)
    };
}

struct InspectUlimit {
    std::optional<std::int64_t> Hard;
    std::optional<std::string> Name;
    std::optional<std::int64_t> Soft;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectUlimit>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Hard", &InspectUlimit::Hard),
        ::CDY::utils::json_field("Name", &InspectUlimit::Name),
        ::CDY::utils::json_field("Soft", &InspectUlimit::Soft)
    };
}

struct InspectContainerHostConfig {
    std::optional<std::map<std::string, std::string>> Annotations;
    std::optional<bool> AutoRemove;
    std::optional<bool> AutoRemoveImage;
    std::optional<std::vector<std::string>> Binds;
    std::optional<std::vector<::CDY::container_api::types::podman::InspectBlkioThrottleDevice>> BlkioDeviceReadBps;
    std::optional<std::vector<::CDY::container_api::types::podman::InspectBlkioThrottleDevice>> BlkioDeviceReadIOps;
    std::optional<std::vector<::CDY::container_api::types::podman::InspectBlkioThrottleDevice>> BlkioDeviceWriteBps;
    std::optional<std::vector<::CDY::container_api::types::podman::InspectBlkioThrottleDevice>> BlkioDeviceWriteIOps;
    std::optional<std::uint16_t> BlkioWeight;
    std::optional<std::vector<::CDY::container_api::types::podman::InspectBlkioWeightDevice>> BlkioWeightDevice;
    std::optional<std::vector<std::string>> CapAdd;
    std::optional<std::vector<std::string>> CapDrop;
    std::optional<std::string> Cgroup;
    std::optional<std::map<std::string, std::string>> CgroupConf;
    std::optional<std::string> CgroupManager;
    std::optional<std::string> CgroupMode;
    std::optional<std::string> CgroupParent;
    std::optional<std::string> Cgroups;
    std::optional<std::vector<std::uint64_t>> ConsoleSize;
    std::optional<std::string> ContainerIDFile;
    std::optional<std::uint64_t> CpuCount;
    std::optional<std::uint64_t> CpuPercent;
    std::optional<std::uint64_t> CpuPeriod;
    std::optional<std::int64_t> CpuQuota;
    std::optional<std::uint64_t> CpuRealtimePeriod;
    std::optional<std::int64_t> CpuRealtimeRuntime;
    std::optional<std::uint64_t> CpuShares;
    std::optional<std::string> CpusetCpus;
    std::optional<std::string> CpusetMems;
    std::optional<std::vector<::CDY::container_api::types::podman::InspectDevice>> Devices;
    std::optional<std::uint64_t> DiskQuota;
    std::optional<std::vector<std::string>> Dns;
    std::optional<std::vector<std::string>> DnsOptions;
    std::optional<std::vector<std::string>> DnsSearch;
    std::optional<std::vector<std::string>> ExtraHosts;
    std::optional<std::vector<std::string>> GroupAdd;
    std::optional<std::string> HostsFile;
    std::optional<::CDY::container_api::types::podman::InspectIDMappings> IDMappings;
    std::optional<std::uint64_t> IOMaximumBandwidth;
    std::optional<std::uint64_t> IOMaximumIOps;
    std::optional<bool> Init;
    std::optional<std::string> IntelRdtClosID;
    std::optional<std::string> IpcMode;
    std::optional<std::string> Isolation;
    std::optional<std::int64_t> KernelMemory;
    std::optional<std::vector<std::string>> Links;
    std::optional<::CDY::container_api::types::podman::InspectLogConfig> LogConfig;
    std::optional<std::int64_t> Memory;
    std::optional<std::int64_t> MemoryReservation;
    std::optional<std::int64_t> MemorySwap;
    std::optional<std::int64_t> MemorySwappiness;
    std::optional<std::int64_t> NanoCpus;
    std::optional<std::string> NetworkMode;
    std::optional<bool> OomKillDisable;
    std::optional<std::int64_t> OomScoreAdj;
    std::optional<std::string> PidMode;
    std::optional<std::int64_t> PidsLimit;
    std::optional<std::map<std::string, std::optional<std::vector<::CDY::container_api::types::podman::InspectHostPort>>>> PortBindings;
    std::optional<bool> Privileged;
    std::optional<bool> PublishAllPorts;
    std::optional<bool> ReadonlyRootfs;
    std::optional<::CDY::container_api::types::podman::InspectRestartPolicy> RestartPolicy;
    std::optional<std::string> Runtime;
    std::optional<std::vector<std::string>> SecurityOpt;
    std::optional<std::int64_t> ShmSize;
    std::optional<std::map<std::string, std::string>> Tmpfs;
    std::optional<std::string> UTSMode;
    std::optional<std::vector<::CDY::container_api::types::podman::InspectUlimit>> Ulimits;
    std::optional<std::string> UsernsMode;
    std::optional<std::string> VolumeDriver;
    std::optional<std::vector<std::string>> VolumesFrom;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectContainerHostConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Annotations", &InspectContainerHostConfig::Annotations),
        ::CDY::utils::json_field("AutoRemove", &InspectContainerHostConfig::AutoRemove),
        ::CDY::utils::json_field("AutoRemoveImage", &InspectContainerHostConfig::AutoRemoveImage),
        ::CDY::utils::json_field("Binds", &InspectContainerHostConfig::Binds),
        ::CDY::utils::json_field("BlkioDeviceReadBps", &InspectContainerHostConfig::BlkioDeviceReadBps),
        ::CDY::utils::json_field("BlkioDeviceReadIOps", &InspectContainerHostConfig::BlkioDeviceReadIOps),
        ::CDY::utils::json_field("BlkioDeviceWriteBps", &InspectContainerHostConfig::BlkioDeviceWriteBps),
        ::CDY::utils::json_field("BlkioDeviceWriteIOps", &InspectContainerHostConfig::BlkioDeviceWriteIOps),
        ::CDY::utils::json_field("BlkioWeight", &InspectContainerHostConfig::BlkioWeight),
        ::CDY::utils::json_field("BlkioWeightDevice", &InspectContainerHostConfig::BlkioWeightDevice),
        ::CDY::utils::json_field("CapAdd", &InspectContainerHostConfig::CapAdd),
        ::CDY::utils::json_field("CapDrop", &InspectContainerHostConfig::CapDrop),
        ::CDY::utils::json_field("Cgroup", &InspectContainerHostConfig::Cgroup),
        ::CDY::utils::json_field("CgroupConf", &InspectContainerHostConfig::CgroupConf),
        ::CDY::utils::json_field("CgroupManager", &InspectContainerHostConfig::CgroupManager),
        ::CDY::utils::json_field("CgroupMode", &InspectContainerHostConfig::CgroupMode),
        ::CDY::utils::json_field("CgroupParent", &InspectContainerHostConfig::CgroupParent),
        ::CDY::utils::json_field("Cgroups", &InspectContainerHostConfig::Cgroups),
        ::CDY::utils::json_field("ConsoleSize", &InspectContainerHostConfig::ConsoleSize),
        ::CDY::utils::json_field("ContainerIDFile", &InspectContainerHostConfig::ContainerIDFile),
        ::CDY::utils::json_field("CpuCount", &InspectContainerHostConfig::CpuCount),
        ::CDY::utils::json_field("CpuPercent", &InspectContainerHostConfig::CpuPercent),
        ::CDY::utils::json_field("CpuPeriod", &InspectContainerHostConfig::CpuPeriod),
        ::CDY::utils::json_field("CpuQuota", &InspectContainerHostConfig::CpuQuota),
        ::CDY::utils::json_field("CpuRealtimePeriod", &InspectContainerHostConfig::CpuRealtimePeriod),
        ::CDY::utils::json_field("CpuRealtimeRuntime", &InspectContainerHostConfig::CpuRealtimeRuntime),
        ::CDY::utils::json_field("CpuShares", &InspectContainerHostConfig::CpuShares),
        ::CDY::utils::json_field("CpusetCpus", &InspectContainerHostConfig::CpusetCpus),
        ::CDY::utils::json_field("CpusetMems", &InspectContainerHostConfig::CpusetMems),
        ::CDY::utils::json_field("Devices", &InspectContainerHostConfig::Devices),
        ::CDY::utils::json_field("DiskQuota", &InspectContainerHostConfig::DiskQuota),
        ::CDY::utils::json_field("Dns", &InspectContainerHostConfig::Dns),
        ::CDY::utils::json_field("DnsOptions", &InspectContainerHostConfig::DnsOptions),
        ::CDY::utils::json_field("DnsSearch", &InspectContainerHostConfig::DnsSearch),
        ::CDY::utils::json_field("ExtraHosts", &InspectContainerHostConfig::ExtraHosts),
        ::CDY::utils::json_field("GroupAdd", &InspectContainerHostConfig::GroupAdd),
        ::CDY::utils::json_field("HostsFile", &InspectContainerHostConfig::HostsFile),
        ::CDY::utils::json_field("IDMappings", &InspectContainerHostConfig::IDMappings),
        ::CDY::utils::json_field("IOMaximumBandwidth", &InspectContainerHostConfig::IOMaximumBandwidth),
        ::CDY::utils::json_field("IOMaximumIOps", &InspectContainerHostConfig::IOMaximumIOps),
        ::CDY::utils::json_field("Init", &InspectContainerHostConfig::Init),
        ::CDY::utils::json_field("IntelRdtClosID", &InspectContainerHostConfig::IntelRdtClosID),
        ::CDY::utils::json_field("IpcMode", &InspectContainerHostConfig::IpcMode),
        ::CDY::utils::json_field("Isolation", &InspectContainerHostConfig::Isolation),
        ::CDY::utils::json_field("KernelMemory", &InspectContainerHostConfig::KernelMemory),
        ::CDY::utils::json_field("Links", &InspectContainerHostConfig::Links),
        ::CDY::utils::json_field("LogConfig", &InspectContainerHostConfig::LogConfig),
        ::CDY::utils::json_field("Memory", &InspectContainerHostConfig::Memory),
        ::CDY::utils::json_field("MemoryReservation", &InspectContainerHostConfig::MemoryReservation),
        ::CDY::utils::json_field("MemorySwap", &InspectContainerHostConfig::MemorySwap),
        ::CDY::utils::json_field("MemorySwappiness", &InspectContainerHostConfig::MemorySwappiness),
        ::CDY::utils::json_field("NanoCpus", &InspectContainerHostConfig::NanoCpus),
        ::CDY::utils::json_field("NetworkMode", &InspectContainerHostConfig::NetworkMode),
        ::CDY::utils::json_field("OomKillDisable", &InspectContainerHostConfig::OomKillDisable),
        ::CDY::utils::json_field("OomScoreAdj", &InspectContainerHostConfig::OomScoreAdj),
        ::CDY::utils::json_field("PidMode", &InspectContainerHostConfig::PidMode),
        ::CDY::utils::json_field("PidsLimit", &InspectContainerHostConfig::PidsLimit),
        ::CDY::utils::json_field("PortBindings", &InspectContainerHostConfig::PortBindings),
        ::CDY::utils::json_field("Privileged", &InspectContainerHostConfig::Privileged),
        ::CDY::utils::json_field("PublishAllPorts", &InspectContainerHostConfig::PublishAllPorts),
        ::CDY::utils::json_field("ReadonlyRootfs", &InspectContainerHostConfig::ReadonlyRootfs),
        ::CDY::utils::json_field("RestartPolicy", &InspectContainerHostConfig::RestartPolicy),
        ::CDY::utils::json_field("Runtime", &InspectContainerHostConfig::Runtime),
        ::CDY::utils::json_field("SecurityOpt", &InspectContainerHostConfig::SecurityOpt),
        ::CDY::utils::json_field("ShmSize", &InspectContainerHostConfig::ShmSize),
        ::CDY::utils::json_field("Tmpfs", &InspectContainerHostConfig::Tmpfs),
        ::CDY::utils::json_field("UTSMode", &InspectContainerHostConfig::UTSMode),
        ::CDY::utils::json_field("Ulimits", &InspectContainerHostConfig::Ulimits),
        ::CDY::utils::json_field("UsernsMode", &InspectContainerHostConfig::UsernsMode),
        ::CDY::utils::json_field("VolumeDriver", &InspectContainerHostConfig::VolumeDriver),
        ::CDY::utils::json_field("VolumesFrom", &InspectContainerHostConfig::VolumesFrom)
    };
}

struct InspectMount {
    std::optional<std::string> Destination;
    std::optional<std::string> Driver;
    std::optional<std::string> Mode;
    std::optional<std::string> Name;
    std::optional<std::vector<std::string>> Options;
    std::optional<std::string> Propagation;
    std::optional<bool> RW;
    std::optional<std::string> Source;
    std::optional<std::string> SubPath;
    std::optional<std::string> Type;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectMount>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Destination", &InspectMount::Destination),
        ::CDY::utils::json_field("Driver", &InspectMount::Driver),
        ::CDY::utils::json_field("Mode", &InspectMount::Mode),
        ::CDY::utils::json_field("Name", &InspectMount::Name),
        ::CDY::utils::json_field("Options", &InspectMount::Options),
        ::CDY::utils::json_field("Propagation", &InspectMount::Propagation),
        ::CDY::utils::json_field("RW", &InspectMount::RW),
        ::CDY::utils::json_field("Source", &InspectMount::Source),
        ::CDY::utils::json_field("SubPath", &InspectMount::SubPath),
        ::CDY::utils::json_field("Type", &InspectMount::Type)
    };
}

struct InspectNetworkSettings {
    std::optional<std::vector<std::string>> AdditionalMACAddresses;
    std::optional<std::string> Bridge;
    std::optional<std::string> EndpointID;
    std::optional<std::string> Gateway;
    std::optional<std::string> GlobalIPv6Address;
    std::optional<std::int64_t> GlobalIPv6PrefixLen;
    std::optional<bool> HairpinMode;
    std::optional<std::string> IPAddress;
    std::optional<std::int64_t> IPPrefixLen;
    std::optional<std::string> IPv6Gateway;
    std::optional<std::string> LinkLocalIPv6Address;
    std::optional<std::int64_t> LinkLocalIPv6PrefixLen;
    std::optional<std::string> MacAddress;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::InspectAdditionalNetwork>> Networks;
    std::optional<std::map<std::string, std::optional<std::vector<::CDY::container_api::types::podman::InspectHostPort>>>> Ports;
    std::optional<std::string> SandboxID;
    std::optional<std::string> SandboxKey;
    std::optional<std::vector<::CDY::container_api::types::podman::Address>> SecondaryIPAddresses;
    std::optional<std::vector<::CDY::container_api::types::podman::Address>> SecondaryIPv6Addresses;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectNetworkSettings>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AdditionalMACAddresses", &InspectNetworkSettings::AdditionalMACAddresses),
        ::CDY::utils::json_field("Bridge", &InspectNetworkSettings::Bridge),
        ::CDY::utils::json_field("EndpointID", &InspectNetworkSettings::EndpointID),
        ::CDY::utils::json_field("Gateway", &InspectNetworkSettings::Gateway),
        ::CDY::utils::json_field("GlobalIPv6Address", &InspectNetworkSettings::GlobalIPv6Address),
        ::CDY::utils::json_field("GlobalIPv6PrefixLen", &InspectNetworkSettings::GlobalIPv6PrefixLen),
        ::CDY::utils::json_field("HairpinMode", &InspectNetworkSettings::HairpinMode),
        ::CDY::utils::json_field("IPAddress", &InspectNetworkSettings::IPAddress),
        ::CDY::utils::json_field("IPPrefixLen", &InspectNetworkSettings::IPPrefixLen),
        ::CDY::utils::json_field("IPv6Gateway", &InspectNetworkSettings::IPv6Gateway),
        ::CDY::utils::json_field("LinkLocalIPv6Address", &InspectNetworkSettings::LinkLocalIPv6Address),
        ::CDY::utils::json_field("LinkLocalIPv6PrefixLen", &InspectNetworkSettings::LinkLocalIPv6PrefixLen),
        ::CDY::utils::json_field("MacAddress", &InspectNetworkSettings::MacAddress),
        ::CDY::utils::json_field("Networks", &InspectNetworkSettings::Networks),
        ::CDY::utils::json_field("Ports", &InspectNetworkSettings::Ports),
        ::CDY::utils::json_field("SandboxID", &InspectNetworkSettings::SandboxID),
        ::CDY::utils::json_field("SandboxKey", &InspectNetworkSettings::SandboxKey),
        ::CDY::utils::json_field("SecondaryIPAddresses", &InspectNetworkSettings::SecondaryIPAddresses),
        ::CDY::utils::json_field("SecondaryIPv6Addresses", &InspectNetworkSettings::SecondaryIPv6Addresses)
    };
}

struct InspectContainerState {
    std::optional<std::string> CgroupPath;
    std::optional<std::string> CheckpointLog;
    std::optional<std::string> CheckpointPath;
    std::optional<bool> Checkpointed;
    std::optional<std::string> CheckpointedAt;
    std::optional<std::int64_t> ConmonPid;
    std::optional<bool> Dead;
    std::optional<std::string> Error;
    std::optional<std::int32_t> ExitCode;
    std::optional<std::string> FinishedAt;
    std::optional<::CDY::container_api::types::podman::HealthCheckResults> Health;
    std::optional<bool> OOMKilled;
    std::optional<std::string> OciVersion;
    std::optional<bool> Paused;
    std::optional<std::int64_t> Pid;
    std::optional<bool> Restarting;
    std::optional<std::string> RestoreLog;
    std::optional<bool> Restored;
    std::optional<std::string> RestoredAt;
    std::optional<bool> Running;
    std::optional<std::string> StartedAt;
    std::optional<std::string> Status;
    std::optional<bool> StoppedByUser;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectContainerState>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CgroupPath", &InspectContainerState::CgroupPath),
        ::CDY::utils::json_field("CheckpointLog", &InspectContainerState::CheckpointLog),
        ::CDY::utils::json_field("CheckpointPath", &InspectContainerState::CheckpointPath),
        ::CDY::utils::json_field("Checkpointed", &InspectContainerState::Checkpointed),
        ::CDY::utils::json_field("CheckpointedAt", &InspectContainerState::CheckpointedAt),
        ::CDY::utils::json_field("ConmonPid", &InspectContainerState::ConmonPid),
        ::CDY::utils::json_field("Dead", &InspectContainerState::Dead),
        ::CDY::utils::json_field("Error", &InspectContainerState::Error),
        ::CDY::utils::json_field("ExitCode", &InspectContainerState::ExitCode),
        ::CDY::utils::json_field("FinishedAt", &InspectContainerState::FinishedAt),
        ::CDY::utils::json_field("Health", &InspectContainerState::Health),
        ::CDY::utils::json_field("OOMKilled", &InspectContainerState::OOMKilled),
        ::CDY::utils::json_field("OciVersion", &InspectContainerState::OciVersion),
        ::CDY::utils::json_field("Paused", &InspectContainerState::Paused),
        ::CDY::utils::json_field("Pid", &InspectContainerState::Pid),
        ::CDY::utils::json_field("Restarting", &InspectContainerState::Restarting),
        ::CDY::utils::json_field("RestoreLog", &InspectContainerState::RestoreLog),
        ::CDY::utils::json_field("Restored", &InspectContainerState::Restored),
        ::CDY::utils::json_field("RestoredAt", &InspectContainerState::RestoredAt),
        ::CDY::utils::json_field("Running", &InspectContainerState::Running),
        ::CDY::utils::json_field("StartedAt", &InspectContainerState::StartedAt),
        ::CDY::utils::json_field("Status", &InspectContainerState::Status),
        ::CDY::utils::json_field("StoppedByUser", &InspectContainerState::StoppedByUser)
    };
}

struct InspectContainerData {
    std::optional<std::string> AppArmorProfile;
    std::optional<std::vector<std::string>> Args;
    std::optional<std::vector<std::string>> BoundingCaps;
    std::optional<::CDY::container_api::types::podman::InspectContainerConfig> Config;
    std::optional<std::string> ConmonPidFile;
    std::optional<std::string> Created;
    std::optional<std::vector<std::string>> Dependencies;
    std::optional<std::string> Driver;
    std::optional<std::vector<std::string>> EffectiveCaps;
    std::optional<std::vector<std::string>> ExecIDs;
    std::optional<::CDY::container_api::types::podman::LibpodDriverData> GraphDriver;
    std::optional<::CDY::container_api::types::podman::InspectContainerHostConfig> HostConfig;
    std::optional<std::string> HostnamePath;
    std::optional<std::string> HostsPath;
    std::optional<std::string> Id;
    std::optional<std::string> Image;
    std::optional<std::string> ImageDigest;
    std::optional<std::string> ImageName;
    std::optional<std::string> InitContainerType;
    std::optional<bool> IsInfra;
    std::optional<bool> IsInitCtr;
    std::optional<bool> IsService;
    std::optional<std::string> KubeExitCodePropagation;
    std::optional<std::string> MountLabel;
    std::optional<std::vector<::CDY::container_api::types::podman::InspectMount>> Mounts;
    std::optional<std::string> Name;
    std::optional<std::string> Namespace;
    std::optional<::CDY::container_api::types::podman::InspectNetworkSettings> NetworkSettings;
    std::optional<std::string> OCIConfigPath;
    std::optional<std::string> OCIRuntime;
    std::optional<std::string> Path;
    std::optional<std::string> PidFile;
    std::optional<std::string> Pod;
    std::optional<std::string> ProcessLabel;
    std::optional<std::string> ResolvConfPath;
    std::optional<std::int32_t> RestartCount;
    std::optional<std::string> Rootfs;
    std::optional<std::int64_t> SizeRootFs;
    std::optional<std::int64_t> SizeRw;
    std::optional<::CDY::container_api::types::podman::InspectContainerState> State;
    std::optional<std::string> StaticDir;
    std::optional<bool> UseImageHostname;
    std::optional<bool> UseImageHosts;
    std::optional<std::uint32_t> lockNumber;
    std::optional<ErrorModel> error = std::nullopt;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectContainerData>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AppArmorProfile", &InspectContainerData::AppArmorProfile),
        ::CDY::utils::json_field("Args", &InspectContainerData::Args),
        ::CDY::utils::json_field("BoundingCaps", &InspectContainerData::BoundingCaps),
        ::CDY::utils::json_field("Config", &InspectContainerData::Config),
        ::CDY::utils::json_field("ConmonPidFile", &InspectContainerData::ConmonPidFile),
        ::CDY::utils::json_field("Created", &InspectContainerData::Created),
        ::CDY::utils::json_field("Dependencies", &InspectContainerData::Dependencies),
        ::CDY::utils::json_field("Driver", &InspectContainerData::Driver),
        ::CDY::utils::json_field("EffectiveCaps", &InspectContainerData::EffectiveCaps),
        ::CDY::utils::json_field("ExecIDs", &InspectContainerData::ExecIDs),
        ::CDY::utils::json_field("GraphDriver", &InspectContainerData::GraphDriver),
        ::CDY::utils::json_field("HostConfig", &InspectContainerData::HostConfig),
        ::CDY::utils::json_field("HostnamePath", &InspectContainerData::HostnamePath),
        ::CDY::utils::json_field("HostsPath", &InspectContainerData::HostsPath),
        ::CDY::utils::json_field("Id", &InspectContainerData::Id),
        ::CDY::utils::json_field("Image", &InspectContainerData::Image),
        ::CDY::utils::json_field("ImageDigest", &InspectContainerData::ImageDigest),
        ::CDY::utils::json_field("ImageName", &InspectContainerData::ImageName),
        ::CDY::utils::json_field("InitContainerType", &InspectContainerData::InitContainerType),
        ::CDY::utils::json_field("IsInfra", &InspectContainerData::IsInfra),
        ::CDY::utils::json_field("IsInitCtr", &InspectContainerData::IsInitCtr),
        ::CDY::utils::json_field("IsService", &InspectContainerData::IsService),
        ::CDY::utils::json_field("KubeExitCodePropagation", &InspectContainerData::KubeExitCodePropagation),
        ::CDY::utils::json_field("MountLabel", &InspectContainerData::MountLabel),
        ::CDY::utils::json_field("Mounts", &InspectContainerData::Mounts),
        ::CDY::utils::json_field("Name", &InspectContainerData::Name),
        ::CDY::utils::json_field("Namespace", &InspectContainerData::Namespace),
        ::CDY::utils::json_field("NetworkSettings", &InspectContainerData::NetworkSettings),
        ::CDY::utils::json_field("OCIConfigPath", &InspectContainerData::OCIConfigPath),
        ::CDY::utils::json_field("OCIRuntime", &InspectContainerData::OCIRuntime),
        ::CDY::utils::json_field("Path", &InspectContainerData::Path),
        ::CDY::utils::json_field("PidFile", &InspectContainerData::PidFile),
        ::CDY::utils::json_field("Pod", &InspectContainerData::Pod),
        ::CDY::utils::json_field("ProcessLabel", &InspectContainerData::ProcessLabel),
        ::CDY::utils::json_field("ResolvConfPath", &InspectContainerData::ResolvConfPath),
        ::CDY::utils::json_field("RestartCount", &InspectContainerData::RestartCount),
        ::CDY::utils::json_field("Rootfs", &InspectContainerData::Rootfs),
        ::CDY::utils::json_field("SizeRootFs", &InspectContainerData::SizeRootFs),
        ::CDY::utils::json_field("SizeRw", &InspectContainerData::SizeRw),
        ::CDY::utils::json_field("State", &InspectContainerData::State),
        ::CDY::utils::json_field("StaticDir", &InspectContainerData::StaticDir),
        ::CDY::utils::json_field("UseImageHostname", &InspectContainerData::UseImageHostname),
        ::CDY::utils::json_field("UseImageHosts", &InspectContainerData::UseImageHosts),
        ::CDY::utils::json_field("lockNumber", &InspectContainerData::lockNumber)
    };
}

struct InspectExecProcess {
    std::optional<std::vector<std::string>> arguments;
    std::optional<std::string> entrypoint;
    std::optional<bool> privileged;
    std::optional<bool> tty;
    std::optional<std::string> user;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectExecProcess>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("arguments", &InspectExecProcess::arguments),
        ::CDY::utils::json_field("entrypoint", &InspectExecProcess::entrypoint),
        ::CDY::utils::json_field("privileged", &InspectExecProcess::privileged),
        ::CDY::utils::json_field("tty", &InspectExecProcess::tty),
        ::CDY::utils::json_field("user", &InspectExecProcess::user)
    };
}

struct InspectExecSession {
    std::optional<bool> CanRemove;
    std::optional<std::string> ContainerID;
    std::optional<std::string> DetachKeys;
    std::optional<std::int64_t> ExitCode;
    std::optional<std::string> ID;
    std::optional<bool> OpenStderr;
    std::optional<bool> OpenStdin;
    std::optional<bool> OpenStdout;
    std::optional<std::int64_t> Pid;
    std::optional<::CDY::container_api::types::podman::InspectExecProcess> ProcessConfig;
    std::optional<bool> Running;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectExecSession>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CanRemove", &InspectExecSession::CanRemove),
        ::CDY::utils::json_field("ContainerID", &InspectExecSession::ContainerID),
        ::CDY::utils::json_field("DetachKeys", &InspectExecSession::DetachKeys),
        ::CDY::utils::json_field("ExitCode", &InspectExecSession::ExitCode),
        ::CDY::utils::json_field("ID", &InspectExecSession::ID),
        ::CDY::utils::json_field("OpenStderr", &InspectExecSession::OpenStderr),
        ::CDY::utils::json_field("OpenStdin", &InspectExecSession::OpenStdin),
        ::CDY::utils::json_field("OpenStdout", &InspectExecSession::OpenStdout),
        ::CDY::utils::json_field("Pid", &InspectExecSession::Pid),
        ::CDY::utils::json_field("ProcessConfig", &InspectExecSession::ProcessConfig),
        ::CDY::utils::json_field("Running", &InspectExecSession::Running)
    };
}

struct InspectPodContainerInfo {
    std::optional<std::string> Id;
    std::optional<std::string> Name;
    std::optional<std::string> State;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectPodContainerInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &InspectPodContainerInfo::Id),
        ::CDY::utils::json_field("Name", &InspectPodContainerInfo::Name),
        ::CDY::utils::json_field("State", &InspectPodContainerInfo::State)
    };
}

struct InspectPodInfraConfig {
    std::optional<std::vector<std::string>> DNSOption;
    std::optional<std::vector<std::string>> DNSSearch;
    std::optional<std::vector<std::string>> DNSServer;
    std::optional<std::vector<std::string>> HostAdd;
    std::optional<bool> HostNetwork;
    std::optional<std::string> HostsFile;
    std::optional<std::map<std::string, std::optional<std::vector<std::string>>>> NetworkOptions;
    std::optional<std::vector<std::string>> Networks;
    std::optional<bool> NoManageHostname;
    std::optional<bool> NoManageHosts;
    std::optional<bool> NoManageResolvConf;
    std::optional<std::map<std::string, std::optional<std::vector<::CDY::container_api::types::podman::InspectHostPort>>>> PortBindings;
    std::optional<std::string> StaticIP;
    std::optional<std::string> StaticMAC;
    std::optional<std::uint64_t> cpu_period;
    std::optional<std::int64_t> cpu_quota;
    std::optional<std::string> cpuset_cpus;
    std::optional<std::string> pid_ns;
    std::optional<std::string> userns;
    std::optional<std::string> uts_ns;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectPodInfraConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("DNSOption", &InspectPodInfraConfig::DNSOption),
        ::CDY::utils::json_field("DNSSearch", &InspectPodInfraConfig::DNSSearch),
        ::CDY::utils::json_field("DNSServer", &InspectPodInfraConfig::DNSServer),
        ::CDY::utils::json_field("HostAdd", &InspectPodInfraConfig::HostAdd),
        ::CDY::utils::json_field("HostNetwork", &InspectPodInfraConfig::HostNetwork),
        ::CDY::utils::json_field("HostsFile", &InspectPodInfraConfig::HostsFile),
        ::CDY::utils::json_field("NetworkOptions", &InspectPodInfraConfig::NetworkOptions),
        ::CDY::utils::json_field("Networks", &InspectPodInfraConfig::Networks),
        ::CDY::utils::json_field("NoManageHostname", &InspectPodInfraConfig::NoManageHostname),
        ::CDY::utils::json_field("NoManageHosts", &InspectPodInfraConfig::NoManageHosts),
        ::CDY::utils::json_field("NoManageResolvConf", &InspectPodInfraConfig::NoManageResolvConf),
        ::CDY::utils::json_field("PortBindings", &InspectPodInfraConfig::PortBindings),
        ::CDY::utils::json_field("StaticIP", &InspectPodInfraConfig::StaticIP),
        ::CDY::utils::json_field("StaticMAC", &InspectPodInfraConfig::StaticMAC),
        ::CDY::utils::json_field("cpu_period", &InspectPodInfraConfig::cpu_period),
        ::CDY::utils::json_field("cpu_quota", &InspectPodInfraConfig::cpu_quota),
        ::CDY::utils::json_field("cpuset_cpus", &InspectPodInfraConfig::cpuset_cpus),
        ::CDY::utils::json_field("pid_ns", &InspectPodInfraConfig::pid_ns),
        ::CDY::utils::json_field("userns", &InspectPodInfraConfig::userns),
        ::CDY::utils::json_field("uts_ns", &InspectPodInfraConfig::uts_ns)
    };
}

struct InspectPodData {
    std::optional<std::string> CgroupParent;
    std::optional<std::string> CgroupPath;
    std::optional<std::vector<::CDY::container_api::types::podman::InspectPodContainerInfo>> Containers;
    std::optional<bool> CreateCgroup;
    std::optional<std::vector<std::string>> CreateCommand;
    std::optional<bool> CreateInfra;
    std::optional<std::string> Created;
    std::optional<std::string> ExitPolicy;
    std::optional<std::string> Hostname;
    std::optional<std::string> Id;
    std::optional<::CDY::container_api::types::podman::InspectPodInfraConfig> InfraConfig;
    std::optional<std::string> InfraContainerID;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::uint32_t> LockNumber;
    std::optional<std::string> Name;
    std::optional<std::string> Namespace;
    std::optional<std::uint64_t> NumContainers;
    std::optional<std::string> RestartPolicy;
    std::optional<std::vector<std::string>> SharedNamespaces;
    std::optional<std::string> State;
    std::optional<std::uint64_t> blkio_weight;
    std::optional<std::vector<::CDY::container_api::types::podman::InspectBlkioWeightDevice>> blkio_weight_device;
    std::optional<std::uint64_t> cpu_period;
    std::optional<std::int64_t> cpu_quota;
    std::optional<std::uint64_t> cpu_shares;
    std::optional<std::string> cpuset_cpus;
    std::optional<std::string> cpuset_mems;
    std::optional<std::vector<::CDY::container_api::types::podman::InspectBlkioThrottleDevice>> device_read_bps;
    std::optional<std::vector<::CDY::container_api::types::podman::InspectBlkioThrottleDevice>> device_write_bps;
    std::optional<std::vector<::CDY::container_api::types::podman::InspectDevice>> devices;
    std::optional<std::uint64_t> memory_limit;
    std::optional<std::uint64_t> memory_swap;
    std::optional<std::vector<::CDY::container_api::types::podman::InspectMount>> mounts;
    std::optional<std::vector<std::string>> security_opt;
    std::optional<std::vector<std::string>> volumes_from;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectPodData>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CgroupParent", &InspectPodData::CgroupParent),
        ::CDY::utils::json_field("CgroupPath", &InspectPodData::CgroupPath),
        ::CDY::utils::json_field("Containers", &InspectPodData::Containers),
        ::CDY::utils::json_field("CreateCgroup", &InspectPodData::CreateCgroup),
        ::CDY::utils::json_field("CreateCommand", &InspectPodData::CreateCommand),
        ::CDY::utils::json_field("CreateInfra", &InspectPodData::CreateInfra),
        ::CDY::utils::json_field("Created", &InspectPodData::Created),
        ::CDY::utils::json_field("ExitPolicy", &InspectPodData::ExitPolicy),
        ::CDY::utils::json_field("Hostname", &InspectPodData::Hostname),
        ::CDY::utils::json_field("Id", &InspectPodData::Id),
        ::CDY::utils::json_field("InfraConfig", &InspectPodData::InfraConfig),
        ::CDY::utils::json_field("InfraContainerID", &InspectPodData::InfraContainerID),
        ::CDY::utils::json_field("Labels", &InspectPodData::Labels),
        ::CDY::utils::json_field("LockNumber", &InspectPodData::LockNumber),
        ::CDY::utils::json_field("Name", &InspectPodData::Name),
        ::CDY::utils::json_field("Namespace", &InspectPodData::Namespace),
        ::CDY::utils::json_field("NumContainers", &InspectPodData::NumContainers),
        ::CDY::utils::json_field("RestartPolicy", &InspectPodData::RestartPolicy),
        ::CDY::utils::json_field("SharedNamespaces", &InspectPodData::SharedNamespaces),
        ::CDY::utils::json_field("State", &InspectPodData::State),
        ::CDY::utils::json_field("blkio_weight", &InspectPodData::blkio_weight),
        ::CDY::utils::json_field("blkio_weight_device", &InspectPodData::blkio_weight_device),
        ::CDY::utils::json_field("cpu_period", &InspectPodData::cpu_period),
        ::CDY::utils::json_field("cpu_quota", &InspectPodData::cpu_quota),
        ::CDY::utils::json_field("cpu_shares", &InspectPodData::cpu_shares),
        ::CDY::utils::json_field("cpuset_cpus", &InspectPodData::cpuset_cpus),
        ::CDY::utils::json_field("cpuset_mems", &InspectPodData::cpuset_mems),
        ::CDY::utils::json_field("device_read_bps", &InspectPodData::device_read_bps),
        ::CDY::utils::json_field("device_write_bps", &InspectPodData::device_write_bps),
        ::CDY::utils::json_field("devices", &InspectPodData::devices),
        ::CDY::utils::json_field("memory_limit", &InspectPodData::memory_limit),
        ::CDY::utils::json_field("memory_swap", &InspectPodData::memory_swap),
        ::CDY::utils::json_field("mounts", &InspectPodData::mounts),
        ::CDY::utils::json_field("security_opt", &InspectPodData::security_opt),
        ::CDY::utils::json_field("volumes_from", &InspectPodData::volumes_from)
    };
}

struct NetworkSettings {
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::EndpointSettings>> Networks;
    std::optional<std::map<std::string, std::optional<std::vector<::CDY::container_api::types::podman::PortBinding>>>> Ports;
    std::optional<std::string> SandboxID;
    std::optional<std::string> SandboxKey;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkSettings>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Networks", &NetworkSettings::Networks),
        ::CDY::utils::json_field("Ports", &NetworkSettings::Ports),
        ::CDY::utils::json_field("SandboxID", &NetworkSettings::SandboxID),
        ::CDY::utils::json_field("SandboxKey", &NetworkSettings::SandboxKey)
    };
}

struct State {
    std::optional<bool> Dead;
    std::optional<std::string> Error;
    std::optional<std::int64_t> ExitCode;
    std::optional<std::string> FinishedAt;
    std::optional<::CDY::container_api::types::podman::Health> Health;
    std::optional<bool> OOMKilled;
    std::optional<bool> Paused;
    std::optional<std::int64_t> Pid;
    std::optional<bool> Restarting;
    std::optional<bool> Running;
    std::optional<std::string> StartedAt;
    std::optional<std::string> Status;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<State>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Dead", &State::Dead),
        ::CDY::utils::json_field("Error", &State::Error),
        ::CDY::utils::json_field("ExitCode", &State::ExitCode),
        ::CDY::utils::json_field("FinishedAt", &State::FinishedAt),
        ::CDY::utils::json_field("Health", &State::Health),
        ::CDY::utils::json_field("OOMKilled", &State::OOMKilled),
        ::CDY::utils::json_field("Paused", &State::Paused),
        ::CDY::utils::json_field("Pid", &State::Pid),
        ::CDY::utils::json_field("Restarting", &State::Restarting),
        ::CDY::utils::json_field("Running", &State::Running),
        ::CDY::utils::json_field("StartedAt", &State::StartedAt),
        ::CDY::utils::json_field("Status", &State::Status)
    };
}

struct RootFSStorageSnapshot {
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<RootFSStorageSnapshot>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &RootFSStorageSnapshot::Name)
    };
}

struct RootFSStorage {
    std::optional<::CDY::container_api::types::podman::RootFSStorageSnapshot> Snapshot;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<RootFSStorage>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Snapshot", &RootFSStorage::Snapshot)
    };
}

struct Storage {
    std::optional<::CDY::container_api::types::podman::RootFSStorage> RootFS;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Storage>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("RootFS", &Storage::RootFS)
    };
}

struct InspectResponse {
    std::optional<std::string> AppArmorProfile;
    std::optional<std::vector<std::string>> Args;
    std::optional<::CDY::container_api::types::podman::Config> Config;
    std::optional<std::string> Created;
    std::optional<std::string> Driver;
    std::optional<std::vector<std::string>> ExecIDs;
    std::optional<::CDY::container_api::types::podman::DriverData> GraphDriver;
    std::optional<::CDY::container_api::types::podman::HostConfig> HostConfig;
    std::optional<std::string> HostnamePath;
    std::optional<std::string> HostsPath;
    std::optional<std::string> Id;
    std::optional<std::string> Image;
    std::optional<::CDY::container_api::types::podman::Descriptor> ImageManifestDescriptor;
    std::optional<std::string> LogPath;
    std::optional<std::string> MountLabel;
    std::optional<std::vector<::CDY::container_api::types::podman::MountPoint>> Mounts;
    std::optional<std::string> Name;
    std::optional<::CDY::container_api::types::podman::NetworkSettings> NetworkSettings;
    std::optional<std::string> Path;
    std::optional<std::string> Platform;
    std::optional<std::string> ProcessLabel;
    std::optional<std::string> ResolvConfPath;
    std::optional<std::int64_t> RestartCount;
    std::optional<std::int64_t> SizeRootFs;
    std::optional<std::int64_t> SizeRw;
    std::optional<::CDY::container_api::types::podman::State> State;
    std::optional<::CDY::container_api::types::podman::Storage> Storage;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<InspectResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AppArmorProfile", &InspectResponse::AppArmorProfile),
        ::CDY::utils::json_field("Args", &InspectResponse::Args),
        ::CDY::utils::json_field("Config", &InspectResponse::Config),
        ::CDY::utils::json_field("Created", &InspectResponse::Created),
        ::CDY::utils::json_field("Driver", &InspectResponse::Driver),
        ::CDY::utils::json_field("ExecIDs", &InspectResponse::ExecIDs),
        ::CDY::utils::json_field("GraphDriver", &InspectResponse::GraphDriver),
        ::CDY::utils::json_field("HostConfig", &InspectResponse::HostConfig),
        ::CDY::utils::json_field("HostnamePath", &InspectResponse::HostnamePath),
        ::CDY::utils::json_field("HostsPath", &InspectResponse::HostsPath),
        ::CDY::utils::json_field("Id", &InspectResponse::Id),
        ::CDY::utils::json_field("Image", &InspectResponse::Image),
        ::CDY::utils::json_field("ImageManifestDescriptor", &InspectResponse::ImageManifestDescriptor),
        ::CDY::utils::json_field("LogPath", &InspectResponse::LogPath),
        ::CDY::utils::json_field("MountLabel", &InspectResponse::MountLabel),
        ::CDY::utils::json_field("Mounts", &InspectResponse::Mounts),
        ::CDY::utils::json_field("Name", &InspectResponse::Name),
        ::CDY::utils::json_field("NetworkSettings", &InspectResponse::NetworkSettings),
        ::CDY::utils::json_field("Path", &InspectResponse::Path),
        ::CDY::utils::json_field("Platform", &InspectResponse::Platform),
        ::CDY::utils::json_field("ProcessLabel", &InspectResponse::ProcessLabel),
        ::CDY::utils::json_field("ResolvConfPath", &InspectResponse::ResolvConfPath),
        ::CDY::utils::json_field("RestartCount", &InspectResponse::RestartCount),
        ::CDY::utils::json_field("SizeRootFs", &InspectResponse::SizeRootFs),
        ::CDY::utils::json_field("SizeRw", &InspectResponse::SizeRw),
        ::CDY::utils::json_field("State", &InspectResponse::State),
        ::CDY::utils::json_field("Storage", &InspectResponse::Storage)
    };
}

struct LeaseRange {
    std::optional<std::string> end_ip;
    std::optional<std::string> start_ip;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LeaseRange>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("end_ip", &LeaseRange::end_ip),
        ::CDY::utils::json_field("start_ip", &LeaseRange::start_ip)
    };
}

struct LegacyImageSummary {
    std::optional<std::int64_t> Containers;
    std::optional<std::int64_t> Created;
    std::optional<::CDY::container_api::types::podman::Descriptor> Descriptor;
    std::optional<std::string> Id;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::vector<::CDY::container_api::types::podman::ManifestSummary>> Manifests;
    std::optional<std::string> ParentId;
    std::optional<std::vector<std::string>> RepoDigests;
    std::optional<std::vector<std::string>> RepoTags;
    std::optional<std::int64_t> SharedSize;
    std::optional<std::int64_t> Size;
    std::optional<std::int64_t> VirtualSize;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LegacyImageSummary>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Containers", &LegacyImageSummary::Containers),
        ::CDY::utils::json_field("Created", &LegacyImageSummary::Created),
        ::CDY::utils::json_field("Descriptor", &LegacyImageSummary::Descriptor),
        ::CDY::utils::json_field("Id", &LegacyImageSummary::Id),
        ::CDY::utils::json_field("Labels", &LegacyImageSummary::Labels),
        ::CDY::utils::json_field("Manifests", &LegacyImageSummary::Manifests),
        ::CDY::utils::json_field("ParentId", &LegacyImageSummary::ParentId),
        ::CDY::utils::json_field("RepoDigests", &LegacyImageSummary::RepoDigests),
        ::CDY::utils::json_field("RepoTags", &LegacyImageSummary::RepoTags),
        ::CDY::utils::json_field("SharedSize", &LegacyImageSummary::SharedSize),
        ::CDY::utils::json_field("Size", &LegacyImageSummary::Size),
        ::CDY::utils::json_field("VirtualSize", &LegacyImageSummary::VirtualSize)
    };
}

struct LibpodAutoUpdateReports {
    std::optional<std::vector<std::string>> Errors;
    std::optional<std::vector<::CDY::container_api::types::podman::AutoUpdateReport>> Reports;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LibpodAutoUpdateReports>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Errors", &LibpodAutoUpdateReports::Errors),
        ::CDY::utils::json_field("Reports", &LibpodAutoUpdateReports::Reports)
    };
}

struct LibpodContainersRmReport {
    std::optional<std::string> Err;
    std::optional<std::string> Id;
    std::optional<ErrorModel> error = std::nullopt;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LibpodContainersRmReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Err", &LibpodContainersRmReport::Err),
        ::CDY::utils::json_field("Id", &LibpodContainersRmReport::Id)
    };
}

struct LibpodImageSummary {
    std::optional<std::string> Arch;
    std::optional<std::int64_t> Containers;
    std::optional<std::int64_t> Created;
    std::optional<bool> Dangling;
    std::optional<std::string> Digest;
    std::optional<std::vector<std::string>> History;
    std::optional<std::string> Id;
    std::optional<bool> IsManifestList;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::vector<std::string>> Names;
    std::optional<std::string> Os;
    std::optional<std::string> ParentId;
    std::optional<bool> ReadOnly;
    std::optional<std::vector<std::string>> RepoDigests;
    std::optional<std::vector<std::string>> RepoTags;
    std::optional<std::int64_t> SharedSize;
    std::optional<std::int64_t> Size;
    std::optional<std::int64_t> VirtualSize;
    std::optional<ErrorModel> error = std::nullopt;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LibpodImageSummary>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Arch", &LibpodImageSummary::Arch),
        ::CDY::utils::json_field("Containers", &LibpodImageSummary::Containers),
        ::CDY::utils::json_field("Created", &LibpodImageSummary::Created),
        ::CDY::utils::json_field("Dangling", &LibpodImageSummary::Dangling),
        ::CDY::utils::json_field("Digest", &LibpodImageSummary::Digest),
        ::CDY::utils::json_field("History", &LibpodImageSummary::History),
        ::CDY::utils::json_field("Id", &LibpodImageSummary::Id),
        ::CDY::utils::json_field("IsManifestList", &LibpodImageSummary::IsManifestList),
        ::CDY::utils::json_field("Labels", &LibpodImageSummary::Labels),
        ::CDY::utils::json_field("Names", &LibpodImageSummary::Names),
        ::CDY::utils::json_field("Os", &LibpodImageSummary::Os),
        ::CDY::utils::json_field("ParentId", &LibpodImageSummary::ParentId),
        ::CDY::utils::json_field("ReadOnly", &LibpodImageSummary::ReadOnly),
        ::CDY::utils::json_field("RepoDigests", &LibpodImageSummary::RepoDigests),
        ::CDY::utils::json_field("RepoTags", &LibpodImageSummary::RepoTags),
        ::CDY::utils::json_field("SharedSize", &LibpodImageSummary::SharedSize),
        ::CDY::utils::json_field("Size", &LibpodImageSummary::Size),
        ::CDY::utils::json_field("VirtualSize", &LibpodImageSummary::VirtualSize)
    };
}

struct LibpodImagesPullReport {
    std::optional<std::string> error_rep;
    std::optional<std::string> id;
    std::optional<std::vector<std::string>> images;
    std::optional<::CDY::container_api::types::podman::ArtifactPullProgress> pullProgress;
    std::optional<std::string> status;
    std::optional<std::string> stream;
    std::optional<ErrorModel> error = std::nullopt;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LibpodImagesPullReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("error", &LibpodImagesPullReport::error_rep),
        ::CDY::utils::json_field("id", &LibpodImagesPullReport::id),
        ::CDY::utils::json_field("images", &LibpodImagesPullReport::images),
        ::CDY::utils::json_field("pullProgress", &LibpodImagesPullReport::pullProgress),
        ::CDY::utils::json_field("status", &LibpodImagesPullReport::status),
        ::CDY::utils::json_field("stream", &LibpodImagesPullReport::stream)
    };
}

struct LibpodImagesRemoveReport {
    std::optional<std::vector<std::string>> Deleted;
    std::optional<std::vector<std::string>> Errors;
    std::optional<std::int64_t> ExitCode;
    std::optional<std::vector<std::string>> Untagged;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LibpodImagesRemoveReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Deleted", &LibpodImagesRemoveReport::Deleted),
        ::CDY::utils::json_field("Errors", &LibpodImagesRemoveReport::Errors),
        ::CDY::utils::json_field("ExitCode", &LibpodImagesRemoveReport::ExitCode),
        ::CDY::utils::json_field("Untagged", &LibpodImagesRemoveReport::Untagged)
    };
}

struct Plugins {
    std::optional<std::vector<std::string>> authorization;
    std::optional<std::vector<std::string>> log;
    std::optional<std::vector<std::string>> network;
    std::optional<std::vector<std::string>> volume;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Plugins>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("authorization", &Plugins::authorization),
        ::CDY::utils::json_field("log", &Plugins::log),
        ::CDY::utils::json_field("network", &Plugins::network),
        ::CDY::utils::json_field("volume", &Plugins::volume)
    };
}

struct StoreInfo {
    std::optional<::CDY::container_api::types::podman::ContainerStore> containerStore;
    std::optional<std::string> graphDriverName;
    // omitted: graphOptions (free-form, error or recursive)
    std::optional<std::string> graphRoot;
    std::optional<std::uint64_t> graphRootAllocated;
    std::optional<std::uint64_t> graphRootUsed;
    std::optional<std::map<std::string, std::string>> graphStatus;
    std::optional<std::string> imageCopyTmpDir;
    std::optional<::CDY::container_api::types::podman::ImageStore> imageStore;
    std::optional<std::string> runRoot;
    std::optional<bool> transientStore;
    std::optional<std::string> volumePath;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<StoreInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("containerStore", &StoreInfo::containerStore),
        ::CDY::utils::json_field("graphDriverName", &StoreInfo::graphDriverName),
        ::CDY::utils::json_field("graphRoot", &StoreInfo::graphRoot),
        ::CDY::utils::json_field("graphRootAllocated", &StoreInfo::graphRootAllocated),
        ::CDY::utils::json_field("graphRootUsed", &StoreInfo::graphRootUsed),
        ::CDY::utils::json_field("graphStatus", &StoreInfo::graphStatus),
        ::CDY::utils::json_field("imageCopyTmpDir", &StoreInfo::imageCopyTmpDir),
        ::CDY::utils::json_field("imageStore", &StoreInfo::imageStore),
        ::CDY::utils::json_field("runRoot", &StoreInfo::runRoot),
        ::CDY::utils::json_field("transientStore", &StoreInfo::transientStore),
        ::CDY::utils::json_field("volumePath", &StoreInfo::volumePath)
    };
}

struct LibpodVersion {
    std::optional<std::string> APIVersion;
    std::optional<std::string> BuildOrigin;
    std::optional<std::int64_t> Built;
    std::optional<std::string> BuiltTime;
    std::optional<std::string> GitCommit;
    std::optional<std::string> GoVersion;
    std::optional<std::string> Os;
    std::optional<std::string> OsArch;
    std::optional<std::string> Version;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LibpodVersion>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("APIVersion", &LibpodVersion::APIVersion),
        ::CDY::utils::json_field("BuildOrigin", &LibpodVersion::BuildOrigin),
        ::CDY::utils::json_field("Built", &LibpodVersion::Built),
        ::CDY::utils::json_field("BuiltTime", &LibpodVersion::BuiltTime),
        ::CDY::utils::json_field("GitCommit", &LibpodVersion::GitCommit),
        ::CDY::utils::json_field("GoVersion", &LibpodVersion::GoVersion),
        ::CDY::utils::json_field("Os", &LibpodVersion::Os),
        ::CDY::utils::json_field("OsArch", &LibpodVersion::OsArch),
        ::CDY::utils::json_field("Version", &LibpodVersion::Version)
    };
}

struct LibpodInfo {
    std::optional<::CDY::container_api::types::podman::HostInfo> host;
    std::optional<::CDY::container_api::types::podman::Plugins> plugins;
    std::optional<::CDY::container_api::types::podman::StoreInfo> store;
    std::optional<::CDY::container_api::types::podman::LibpodVersion> version;
    std::optional<ErrorModel> error = std::nullopt;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LibpodInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("host", &LibpodInfo::host),
        ::CDY::utils::json_field("plugins", &LibpodInfo::plugins),
        ::CDY::utils::json_field("store", &LibpodInfo::store),
        ::CDY::utils::json_field("version", &LibpodInfo::version)
    };
}

struct LibpodThrottleDevice {
    std::optional<std::string> Path;
    std::optional<std::uint64_t> Rate;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LibpodThrottleDevice>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Path", &LibpodThrottleDevice::Path),
        ::CDY::utils::json_field("Rate", &LibpodThrottleDevice::Rate)
    };
}

struct LibpodWeightDevice {
    std::optional<std::string> Path;
    std::optional<std::uint16_t> Weight;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LibpodWeightDevice>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Path", &LibpodWeightDevice::Path),
        ::CDY::utils::json_field("Weight", &LibpodWeightDevice::Weight)
    };
}

struct ListContainerNamespaces {
    std::optional<std::string> Cgroup;
    std::optional<std::string> Ipc;
    std::optional<std::string> Mnt;
    std::optional<std::string> Net;
    std::optional<std::string> Pidns;
    std::optional<std::string> User;
    std::optional<std::string> Uts;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ListContainerNamespaces>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Cgroup", &ListContainerNamespaces::Cgroup),
        ::CDY::utils::json_field("Ipc", &ListContainerNamespaces::Ipc),
        ::CDY::utils::json_field("Mnt", &ListContainerNamespaces::Mnt),
        ::CDY::utils::json_field("Net", &ListContainerNamespaces::Net),
        ::CDY::utils::json_field("Pidns", &ListContainerNamespaces::Pidns),
        ::CDY::utils::json_field("User", &ListContainerNamespaces::User),
        ::CDY::utils::json_field("Uts", &ListContainerNamespaces::Uts)
    };
}

struct ListContainer {
    std::optional<bool> AutoRemove;
    std::optional<std::string> CIDFile;
    std::optional<std::vector<std::string>> Command;
    std::optional<std::string> Created;
    std::optional<std::string> CreatedAt;
    std::optional<std::int32_t> ExitCode;
    std::optional<bool> Exited;
    std::optional<std::int64_t> ExitedAt;
    std::optional<std::map<std::string, std::optional<std::vector<std::string>>>> ExposedPorts;
    std::optional<std::string> Id;
    std::optional<std::string> Image;
    std::optional<std::string> ImageID;
    std::optional<bool> IsInfra;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::vector<std::string>> Mounts;
    std::optional<std::vector<std::string>> Names;
    std::optional<::CDY::container_api::types::podman::ListContainerNamespaces> Namespaces;
    std::optional<std::vector<std::string>> Networks;
    std::optional<std::int64_t> Pid;
    std::optional<std::string> Pod;
    std::optional<std::string> PodName;
    std::optional<std::vector<::CDY::container_api::types::podman::PortMapping>> Ports;
    std::optional<std::uint64_t> Restarts;
    std::optional<::CDY::container_api::types::podman::ContainerSize> Size;
    std::optional<std::int64_t> StartedAt;
    std::optional<std::string> State;
    std::optional<std::string> Status;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ListContainer>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AutoRemove", &ListContainer::AutoRemove),
        ::CDY::utils::json_field("CIDFile", &ListContainer::CIDFile),
        ::CDY::utils::json_field("Command", &ListContainer::Command),
        ::CDY::utils::json_field("Created", &ListContainer::Created),
        ::CDY::utils::json_field("CreatedAt", &ListContainer::CreatedAt),
        ::CDY::utils::json_field("ExitCode", &ListContainer::ExitCode),
        ::CDY::utils::json_field("Exited", &ListContainer::Exited),
        ::CDY::utils::json_field("ExitedAt", &ListContainer::ExitedAt),
        ::CDY::utils::json_field("ExposedPorts", &ListContainer::ExposedPorts),
        ::CDY::utils::json_field("Id", &ListContainer::Id),
        ::CDY::utils::json_field("Image", &ListContainer::Image),
        ::CDY::utils::json_field("ImageID", &ListContainer::ImageID),
        ::CDY::utils::json_field("IsInfra", &ListContainer::IsInfra),
        ::CDY::utils::json_field("Labels", &ListContainer::Labels),
        ::CDY::utils::json_field("Mounts", &ListContainer::Mounts),
        ::CDY::utils::json_field("Names", &ListContainer::Names),
        ::CDY::utils::json_field("Namespaces", &ListContainer::Namespaces),
        ::CDY::utils::json_field("Networks", &ListContainer::Networks),
        ::CDY::utils::json_field("Pid", &ListContainer::Pid),
        ::CDY::utils::json_field("Pod", &ListContainer::Pod),
        ::CDY::utils::json_field("PodName", &ListContainer::PodName),
        ::CDY::utils::json_field("Ports", &ListContainer::Ports),
        ::CDY::utils::json_field("Restarts", &ListContainer::Restarts),
        ::CDY::utils::json_field("Size", &ListContainer::Size),
        ::CDY::utils::json_field("StartedAt", &ListContainer::StartedAt),
        ::CDY::utils::json_field("State", &ListContainer::State),
        ::CDY::utils::json_field("Status", &ListContainer::Status)
    };
}

struct ListPodContainer {
    std::optional<std::string> Id;
    std::optional<std::string> Names;
    std::optional<std::uint64_t> RestartCount;
    std::optional<std::string> Status;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ListPodContainer>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &ListPodContainer::Id),
        ::CDY::utils::json_field("Names", &ListPodContainer::Names),
        ::CDY::utils::json_field("RestartCount", &ListPodContainer::RestartCount),
        ::CDY::utils::json_field("Status", &ListPodContainer::Status)
    };
}

struct ListPodsReport {
    std::optional<std::string> Cgroup;
    std::optional<std::vector<::CDY::container_api::types::podman::ListPodContainer>> Containers;
    std::optional<std::string> Created;
    std::optional<std::string> Id;
    std::optional<std::string> InfraId;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> Name;
    std::optional<std::string> Namespace;
    std::optional<std::vector<std::string>> Networks;
    std::optional<std::string> Status;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ListPodsReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Cgroup", &ListPodsReport::Cgroup),
        ::CDY::utils::json_field("Containers", &ListPodsReport::Containers),
        ::CDY::utils::json_field("Created", &ListPodsReport::Created),
        ::CDY::utils::json_field("Id", &ListPodsReport::Id),
        ::CDY::utils::json_field("InfraId", &ListPodsReport::InfraId),
        ::CDY::utils::json_field("Labels", &ListPodsReport::Labels),
        ::CDY::utils::json_field("Name", &ListPodsReport::Name),
        ::CDY::utils::json_field("Namespace", &ListPodsReport::Namespace),
        ::CDY::utils::json_field("Networks", &ListPodsReport::Networks),
        ::CDY::utils::json_field("Status", &ListPodsReport::Status)
    };
}

struct ListQuadlet {
    std::optional<std::string> App;
    std::optional<std::string> Name;
    std::optional<std::string> Path;
    std::optional<std::string> Pod;
    std::optional<std::string> Status;
    std::optional<std::string> UnitName;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ListQuadlet>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("App", &ListQuadlet::App),
        ::CDY::utils::json_field("Name", &ListQuadlet::Name),
        ::CDY::utils::json_field("Path", &ListQuadlet::Path),
        ::CDY::utils::json_field("Pod", &ListQuadlet::Pod),
        ::CDY::utils::json_field("Status", &ListQuadlet::Status),
        ::CDY::utils::json_field("UnitName", &ListQuadlet::UnitName)
    };
}

struct UsageData {
    std::optional<std::int64_t> RefCount;
    std::optional<std::int64_t> Size;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<UsageData>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("RefCount", &UsageData::RefCount),
        ::CDY::utils::json_field("Size", &UsageData::Size)
    };
}

struct Volume {
    std::optional<::CDY::container_api::types::podman::ClusterVolume> ClusterVolume;
    std::optional<std::string> CreatedAt;
    std::optional<std::string> Driver;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> Mountpoint;
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Options;
    std::optional<std::string> Scope;
    // omitted: Status (free-form, error or recursive)
    std::optional<::CDY::container_api::types::podman::UsageData> UsageData;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Volume>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ClusterVolume", &Volume::ClusterVolume),
        ::CDY::utils::json_field("CreatedAt", &Volume::CreatedAt),
        ::CDY::utils::json_field("Driver", &Volume::Driver),
        ::CDY::utils::json_field("Labels", &Volume::Labels),
        ::CDY::utils::json_field("Mountpoint", &Volume::Mountpoint),
        ::CDY::utils::json_field("Name", &Volume::Name),
        ::CDY::utils::json_field("Options", &Volume::Options),
        ::CDY::utils::json_field("Scope", &Volume::Scope),
        ::CDY::utils::json_field("UsageData", &Volume::UsageData)
    };
}

struct ListResponse {
    std::optional<std::vector<::CDY::container_api::types::podman::Volume>> Volumes;
    std::optional<std::vector<std::string>> Warnings;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ListResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Volumes", &ListResponse::Volumes),
        ::CDY::utils::json_field("Warnings", &ListResponse::Warnings)
    };
}

struct ManifestAddArtifactOptions {
    std::optional<std::vector<std::string>> annotation;
    std::optional<std::map<std::string, std::string>> annotations;
    std::optional<std::string> arch;
    std::optional<std::map<std::string, std::string>> artifact_annotations;
    std::optional<std::string> artifact_config;
    std::optional<std::string> artifact_config_type;
    std::optional<bool> artifact_exclude_titles;
    std::optional<std::vector<std::string>> artifact_files;
    std::optional<std::string> artifact_layer_type;
    std::optional<std::string> artifact_subject;
    std::optional<std::string> artifact_type;
    std::optional<std::vector<std::string>> features;
    std::optional<std::vector<std::string>> index_annotation;
    std::optional<std::map<std::string, std::string>> index_annotations;
    std::optional<std::string> os;
    std::optional<std::vector<std::string>> os_features;
    std::optional<std::string> os_version;
    std::optional<std::string> subject;
    std::optional<std::string> variant;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ManifestAddArtifactOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("annotation", &ManifestAddArtifactOptions::annotation),
        ::CDY::utils::json_field("annotations", &ManifestAddArtifactOptions::annotations),
        ::CDY::utils::json_field("arch", &ManifestAddArtifactOptions::arch),
        ::CDY::utils::json_field("artifact_annotations", &ManifestAddArtifactOptions::artifact_annotations),
        ::CDY::utils::json_field("artifact_config", &ManifestAddArtifactOptions::artifact_config),
        ::CDY::utils::json_field("artifact_config_type", &ManifestAddArtifactOptions::artifact_config_type),
        ::CDY::utils::json_field("artifact_exclude_titles", &ManifestAddArtifactOptions::artifact_exclude_titles),
        ::CDY::utils::json_field("artifact_files", &ManifestAddArtifactOptions::artifact_files),
        ::CDY::utils::json_field("artifact_layer_type", &ManifestAddArtifactOptions::artifact_layer_type),
        ::CDY::utils::json_field("artifact_subject", &ManifestAddArtifactOptions::artifact_subject),
        ::CDY::utils::json_field("artifact_type", &ManifestAddArtifactOptions::artifact_type),
        ::CDY::utils::json_field("features", &ManifestAddArtifactOptions::features),
        ::CDY::utils::json_field("index_annotation", &ManifestAddArtifactOptions::index_annotation),
        ::CDY::utils::json_field("index_annotations", &ManifestAddArtifactOptions::index_annotations),
        ::CDY::utils::json_field("os", &ManifestAddArtifactOptions::os),
        ::CDY::utils::json_field("os_features", &ManifestAddArtifactOptions::os_features),
        ::CDY::utils::json_field("os_version", &ManifestAddArtifactOptions::os_version),
        ::CDY::utils::json_field("subject", &ManifestAddArtifactOptions::subject),
        ::CDY::utils::json_field("variant", &ManifestAddArtifactOptions::variant)
    };
}

struct ManifestAddOptions {
    std::optional<bool> all;
    std::optional<std::vector<std::string>> annotation;
    std::optional<std::map<std::string, std::string>> annotations;
    std::optional<std::string> arch;
    std::optional<std::vector<std::string>> features;
    std::optional<std::vector<std::string>> images;
    std::optional<std::vector<std::string>> index_annotation;
    std::optional<std::map<std::string, std::string>> index_annotations;
    std::optional<std::string> os;
    std::optional<std::vector<std::string>> os_features;
    std::optional<std::string> os_version;
    std::optional<std::string> subject;
    std::optional<std::string> variant;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ManifestAddOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("all", &ManifestAddOptions::all),
        ::CDY::utils::json_field("annotation", &ManifestAddOptions::annotation),
        ::CDY::utils::json_field("annotations", &ManifestAddOptions::annotations),
        ::CDY::utils::json_field("arch", &ManifestAddOptions::arch),
        ::CDY::utils::json_field("features", &ManifestAddOptions::features),
        ::CDY::utils::json_field("images", &ManifestAddOptions::images),
        ::CDY::utils::json_field("index_annotation", &ManifestAddOptions::index_annotation),
        ::CDY::utils::json_field("index_annotations", &ManifestAddOptions::index_annotations),
        ::CDY::utils::json_field("os", &ManifestAddOptions::os),
        ::CDY::utils::json_field("os_features", &ManifestAddOptions::os_features),
        ::CDY::utils::json_field("os_version", &ManifestAddOptions::os_version),
        ::CDY::utils::json_field("subject", &ManifestAddOptions::subject),
        ::CDY::utils::json_field("variant", &ManifestAddOptions::variant)
    };
}

struct ManifestAnnotateOptions {
    std::optional<std::vector<std::string>> annotation;
    std::optional<std::map<std::string, std::string>> annotations;
    std::optional<std::string> arch;
    std::optional<std::vector<std::string>> features;
    std::optional<std::vector<std::string>> index_annotation;
    std::optional<std::map<std::string, std::string>> index_annotations;
    std::optional<std::string> os;
    std::optional<std::vector<std::string>> os_features;
    std::optional<std::string> os_version;
    std::optional<std::string> subject;
    std::optional<std::string> variant;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ManifestAnnotateOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("annotation", &ManifestAnnotateOptions::annotation),
        ::CDY::utils::json_field("annotations", &ManifestAnnotateOptions::annotations),
        ::CDY::utils::json_field("arch", &ManifestAnnotateOptions::arch),
        ::CDY::utils::json_field("features", &ManifestAnnotateOptions::features),
        ::CDY::utils::json_field("index_annotation", &ManifestAnnotateOptions::index_annotation),
        ::CDY::utils::json_field("index_annotations", &ManifestAnnotateOptions::index_annotations),
        ::CDY::utils::json_field("os", &ManifestAnnotateOptions::os),
        ::CDY::utils::json_field("os_features", &ManifestAnnotateOptions::os_features),
        ::CDY::utils::json_field("os_version", &ManifestAnnotateOptions::os_version),
        ::CDY::utils::json_field("subject", &ManifestAnnotateOptions::subject),
        ::CDY::utils::json_field("variant", &ManifestAnnotateOptions::variant)
    };
}

struct ManifestModifyOptions {
    std::optional<bool> all;
    std::optional<std::vector<std::string>> annotation;
    std::optional<std::map<std::string, std::string>> annotations;
    std::optional<std::string> arch;
    std::optional<std::map<std::string, std::string>> artifact_annotations;
    std::optional<std::string> artifact_config;
    std::optional<std::string> artifact_config_type;
    std::optional<bool> artifact_exclude_titles;
    std::optional<std::vector<std::string>> artifact_files;
    std::optional<std::string> artifact_layer_type;
    std::optional<std::string> artifact_subject;
    std::optional<std::string> artifact_type;
    std::optional<std::vector<std::string>> features;
    std::optional<std::vector<std::string>> images;
    std::optional<std::vector<std::string>> index_annotation;
    std::optional<std::map<std::string, std::string>> index_annotations;
    std::optional<std::string> operation;
    std::optional<std::string> os;
    std::optional<std::vector<std::string>> os_features;
    std::optional<std::string> os_version;
    std::optional<std::string> subject;
    std::optional<std::string> variant;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ManifestModifyOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("all", &ManifestModifyOptions::all),
        ::CDY::utils::json_field("annotation", &ManifestModifyOptions::annotation),
        ::CDY::utils::json_field("annotations", &ManifestModifyOptions::annotations),
        ::CDY::utils::json_field("arch", &ManifestModifyOptions::arch),
        ::CDY::utils::json_field("artifact_annotations", &ManifestModifyOptions::artifact_annotations),
        ::CDY::utils::json_field("artifact_config", &ManifestModifyOptions::artifact_config),
        ::CDY::utils::json_field("artifact_config_type", &ManifestModifyOptions::artifact_config_type),
        ::CDY::utils::json_field("artifact_exclude_titles", &ManifestModifyOptions::artifact_exclude_titles),
        ::CDY::utils::json_field("artifact_files", &ManifestModifyOptions::artifact_files),
        ::CDY::utils::json_field("artifact_layer_type", &ManifestModifyOptions::artifact_layer_type),
        ::CDY::utils::json_field("artifact_subject", &ManifestModifyOptions::artifact_subject),
        ::CDY::utils::json_field("artifact_type", &ManifestModifyOptions::artifact_type),
        ::CDY::utils::json_field("features", &ManifestModifyOptions::features),
        ::CDY::utils::json_field("images", &ManifestModifyOptions::images),
        ::CDY::utils::json_field("index_annotation", &ManifestModifyOptions::index_annotation),
        ::CDY::utils::json_field("index_annotations", &ManifestModifyOptions::index_annotations),
        ::CDY::utils::json_field("operation", &ManifestModifyOptions::operation),
        ::CDY::utils::json_field("os", &ManifestModifyOptions::os),
        ::CDY::utils::json_field("os_features", &ManifestModifyOptions::os_features),
        ::CDY::utils::json_field("os_version", &ManifestModifyOptions::os_version),
        ::CDY::utils::json_field("subject", &ManifestModifyOptions::subject),
        ::CDY::utils::json_field("variant", &ManifestModifyOptions::variant)
    };
}

struct ManifestModifyReport {
    std::optional<std::string> Id;
    // omitted: errors (free-form, error or recursive)
    std::optional<std::vector<std::string>> files;
    std::optional<std::vector<std::string>> images;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ManifestModifyReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &ManifestModifyReport::Id),
        ::CDY::utils::json_field("files", &ManifestModifyReport::files),
        ::CDY::utils::json_field("images", &ManifestModifyReport::images)
    };
}

struct ManifestPushReport {
    std::optional<std::string> Id;
    std::optional<std::string> error;
    std::optional<std::string> stream;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ManifestPushReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &ManifestPushReport::Id),
        ::CDY::utils::json_field("error", &ManifestPushReport::error),
        ::CDY::utils::json_field("stream", &ManifestPushReport::stream)
    };
}

struct ManifestRemoveOptions {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ManifestRemoveOptions>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct ManifestRemoveReport {
    std::optional<std::vector<std::string>> Deleted;
    std::optional<std::vector<std::string>> Errors;
    std::optional<std::int64_t> ExitCode;
    std::optional<std::vector<std::string>> Untagged;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ManifestRemoveReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Deleted", &ManifestRemoveReport::Deleted),
        ::CDY::utils::json_field("Errors", &ManifestRemoveReport::Errors),
        ::CDY::utils::json_field("ExitCode", &ManifestRemoveReport::ExitCode),
        ::CDY::utils::json_field("Untagged", &ManifestRemoveReport::Untagged)
    };
}

struct NetAddress {
    std::optional<std::string> gateway;
    std::optional<std::string> ipnet;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetAddress>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("gateway", &NetAddress::gateway),
        ::CDY::utils::json_field("ipnet", &NetAddress::ipnet)
    };
}

struct NetInterface {
    std::optional<std::string> mac_address;
    std::optional<std::vector<::CDY::container_api::types::podman::NetAddress>> subnets;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetInterface>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("mac_address", &NetInterface::mac_address),
        ::CDY::utils::json_field("subnets", &NetInterface::subnets)
    };
}

struct NetOptions {
    std::optional<std::vector<std::string>> dns_option;
    std::optional<std::vector<std::string>> dns_search;
    std::optional<std::vector<std::string>> dns_server;
    std::optional<std::vector<std::string>> hostadd;
    std::optional<std::string> hosts_file;
    std::optional<::CDY::container_api::types::podman::Namespace> netns;
    std::optional<std::vector<std::string>> network_alias;
    std::optional<std::map<std::string, std::optional<std::vector<std::string>>>> network_options;
    std::optional<std::vector<std::string>> network_order;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::PerNetworkOptions>> networks;
    std::optional<bool> no_manage_hostname;
    std::optional<bool> no_manage_hosts;
    std::optional<bool> no_manage_resolv_conf;
    std::optional<std::vector<::CDY::container_api::types::podman::PortMapping>> portmappings;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("dns_option", &NetOptions::dns_option),
        ::CDY::utils::json_field("dns_search", &NetOptions::dns_search),
        ::CDY::utils::json_field("dns_server", &NetOptions::dns_server),
        ::CDY::utils::json_field("hostadd", &NetOptions::hostadd),
        ::CDY::utils::json_field("hosts_file", &NetOptions::hosts_file),
        ::CDY::utils::json_field("netns", &NetOptions::netns),
        ::CDY::utils::json_field("network_alias", &NetOptions::network_alias),
        ::CDY::utils::json_field("network_options", &NetOptions::network_options),
        ::CDY::utils::json_field("network_order", &NetOptions::network_order),
        ::CDY::utils::json_field("networks", &NetOptions::networks),
        ::CDY::utils::json_field("no_manage_hostname", &NetOptions::no_manage_hostname),
        ::CDY::utils::json_field("no_manage_hosts", &NetOptions::no_manage_hosts),
        ::CDY::utils::json_field("no_manage_resolv_conf", &NetOptions::no_manage_resolv_conf),
        ::CDY::utils::json_field("portmappings", &NetOptions::portmappings)
    };
}

struct Route {
    std::optional<std::string> destination;
    std::optional<std::string> gateway;
    std::optional<std::uint32_t> metric;
    std::optional<std::string> route_type;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Route>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("destination", &Route::destination),
        ::CDY::utils::json_field("gateway", &Route::gateway),
        ::CDY::utils::json_field("metric", &Route::metric),
        ::CDY::utils::json_field("route_type", &Route::route_type)
    };
}

struct Subnet {
    std::optional<std::string> gateway;
    std::optional<::CDY::container_api::types::podman::LeaseRange> lease_range;
    std::optional<std::string> subnet;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Subnet>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("gateway", &Subnet::gateway),
        ::CDY::utils::json_field("lease_range", &Subnet::lease_range),
        ::CDY::utils::json_field("subnet", &Subnet::subnet)
    };
}

struct Network {
    std::optional<std::string> created;
    std::optional<bool> dns_enabled;
    std::optional<std::string> driver;
    std::optional<std::string> id;
    std::optional<bool> internal;
    std::optional<std::map<std::string, std::string>> ipam_options;
    std::optional<bool> ipv6_enabled;
    std::optional<std::map<std::string, std::string>> labels;
    std::optional<std::string> name;
    std::optional<std::vector<std::string>> network_dns_servers;
    std::optional<std::string> network_interface;
    std::optional<std::map<std::string, std::string>> options;
    std::optional<std::vector<::CDY::container_api::types::podman::Route>> routes;
    std::optional<std::vector<::CDY::container_api::types::podman::Subnet>> subnets;
    std::optional<ErrorModel> error = std::nullopt;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Network>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("created", &Network::created),
        ::CDY::utils::json_field("dns_enabled", &Network::dns_enabled),
        ::CDY::utils::json_field("driver", &Network::driver),
        ::CDY::utils::json_field("id", &Network::id),
        ::CDY::utils::json_field("internal", &Network::internal),
        ::CDY::utils::json_field("ipam_options", &Network::ipam_options),
        ::CDY::utils::json_field("ipv6_enabled", &Network::ipv6_enabled),
        ::CDY::utils::json_field("labels", &Network::labels),
        ::CDY::utils::json_field("name", &Network::name),
        ::CDY::utils::json_field("network_dns_servers", &Network::network_dns_servers),
        ::CDY::utils::json_field("network_interface", &Network::network_interface),
        ::CDY::utils::json_field("options", &Network::options),
        ::CDY::utils::json_field("routes", &Network::routes),
        ::CDY::utils::json_field("subnets", &Network::subnets)
    };
}

struct NetworkConnectOptions {
    std::optional<std::vector<std::string>> aliases;
    std::optional<std::string> container;
    std::optional<std::string> interface_name;
    std::optional<std::map<std::string, std::string>> options;
    std::optional<std::vector<std::string>> static_ips;
    std::optional<std::string> static_mac;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkConnectOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("aliases", &NetworkConnectOptions::aliases),
        ::CDY::utils::json_field("container", &NetworkConnectOptions::container),
        ::CDY::utils::json_field("interface_name", &NetworkConnectOptions::interface_name),
        ::CDY::utils::json_field("options", &NetworkConnectOptions::options),
        ::CDY::utils::json_field("static_ips", &NetworkConnectOptions::static_ips),
        ::CDY::utils::json_field("static_mac", &NetworkConnectOptions::static_mac)
    };
}

struct NetworkContainerInfo {
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::NetInterface>> interfaces;
    std::optional<std::string> name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkContainerInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("interfaces", &NetworkContainerInfo::interfaces),
        ::CDY::utils::json_field("name", &NetworkContainerInfo::name)
    };
}

struct NetworkInspectReport {
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::NetworkContainerInfo>> containers;
    std::optional<std::string> created;
    std::optional<bool> dns_enabled;
    std::optional<std::string> driver;
    std::optional<std::string> id;
    std::optional<bool> internal;
    std::optional<std::map<std::string, std::string>> ipam_options;
    std::optional<bool> ipv6_enabled;
    std::optional<std::map<std::string, std::string>> labels;
    std::optional<std::string> name;
    std::optional<std::vector<std::string>> network_dns_servers;
    std::optional<std::string> network_interface;
    std::optional<std::map<std::string, std::string>> options;
    std::optional<std::vector<::CDY::container_api::types::podman::Route>> routes;
    std::optional<std::vector<::CDY::container_api::types::podman::Subnet>> subnets;
    std::optional<ErrorModel> error = std::nullopt;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkInspectReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("containers", &NetworkInspectReport::containers),
        ::CDY::utils::json_field("created", &NetworkInspectReport::created),
        ::CDY::utils::json_field("dns_enabled", &NetworkInspectReport::dns_enabled),
        ::CDY::utils::json_field("driver", &NetworkInspectReport::driver),
        ::CDY::utils::json_field("id", &NetworkInspectReport::id),
        ::CDY::utils::json_field("internal", &NetworkInspectReport::internal),
        ::CDY::utils::json_field("ipam_options", &NetworkInspectReport::ipam_options),
        ::CDY::utils::json_field("ipv6_enabled", &NetworkInspectReport::ipv6_enabled),
        ::CDY::utils::json_field("labels", &NetworkInspectReport::labels),
        ::CDY::utils::json_field("name", &NetworkInspectReport::name),
        ::CDY::utils::json_field("network_dns_servers", &NetworkInspectReport::network_dns_servers),
        ::CDY::utils::json_field("network_interface", &NetworkInspectReport::network_interface),
        ::CDY::utils::json_field("options", &NetworkInspectReport::options),
        ::CDY::utils::json_field("routes", &NetworkInspectReport::routes),
        ::CDY::utils::json_field("subnets", &NetworkInspectReport::subnets)
    };
}

struct NetworkPruneReport {
    // omitted: Error (free-form, error or recursive)
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkPruneReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &NetworkPruneReport::Name)
    };
}

struct NetworkRmReport {
    // omitted: Err (free-form, error or recursive)
    std::optional<std::string> Err;
    std::optional<std::string> Name;
    std::optional<ErrorModel> error = std::nullopt;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkRmReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Err", &NetworkRmReport::Err),
        ::CDY::utils::json_field("Name", &NetworkRmReport::Name)
    };
}

struct NetworkSummary {
    std::optional<bool> Attachable;
    std::optional<::CDY::container_api::types::podman::ConfigReference> ConfigFrom;
    std::optional<bool> ConfigOnly;
    std::optional<std::string> Created;
    std::optional<std::string> Driver;
    std::optional<bool> EnableIPv4;
    std::optional<bool> EnableIPv6;
    std::optional<::CDY::container_api::types::podman::IPAM> IPAM;
    std::optional<std::string> Id;
    std::optional<bool> Ingress;
    std::optional<bool> Internal;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Options;
    std::optional<std::vector<::CDY::container_api::types::podman::PeerInfo>> Peers;
    std::optional<std::string> Scope;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkSummary>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Attachable", &NetworkSummary::Attachable),
        ::CDY::utils::json_field("ConfigFrom", &NetworkSummary::ConfigFrom),
        ::CDY::utils::json_field("ConfigOnly", &NetworkSummary::ConfigOnly),
        ::CDY::utils::json_field("Created", &NetworkSummary::Created),
        ::CDY::utils::json_field("Driver", &NetworkSummary::Driver),
        ::CDY::utils::json_field("EnableIPv4", &NetworkSummary::EnableIPv4),
        ::CDY::utils::json_field("EnableIPv6", &NetworkSummary::EnableIPv6),
        ::CDY::utils::json_field("IPAM", &NetworkSummary::IPAM),
        ::CDY::utils::json_field("Id", &NetworkSummary::Id),
        ::CDY::utils::json_field("Ingress", &NetworkSummary::Ingress),
        ::CDY::utils::json_field("Internal", &NetworkSummary::Internal),
        ::CDY::utils::json_field("Labels", &NetworkSummary::Labels),
        ::CDY::utils::json_field("Name", &NetworkSummary::Name),
        ::CDY::utils::json_field("Options", &NetworkSummary::Options),
        ::CDY::utils::json_field("Peers", &NetworkSummary::Peers),
        ::CDY::utils::json_field("Scope", &NetworkSummary::Scope)
    };
}

struct NetworkUpdateOptions {
    std::optional<std::vector<std::string>> adddnsservers;
    std::optional<std::vector<std::string>> removednsservers;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkUpdateOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("adddnsservers", &NetworkUpdateOptions::adddnsservers),
        ::CDY::utils::json_field("removednsservers", &NetworkUpdateOptions::removednsservers)
    };
}

struct PlayKubePod {
    std::optional<std::vector<std::string>> ContainerErrors;
    std::optional<std::vector<std::string>> Containers;
    std::optional<std::string> ID;
    std::optional<std::vector<std::string>> InitContainers;
    std::optional<std::vector<std::string>> Logs;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PlayKubePod>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ContainerErrors", &PlayKubePod::ContainerErrors),
        ::CDY::utils::json_field("Containers", &PlayKubePod::Containers),
        ::CDY::utils::json_field("ID", &PlayKubePod::ID),
        ::CDY::utils::json_field("InitContainers", &PlayKubePod::InitContainers),
        ::CDY::utils::json_field("Logs", &PlayKubePod::Logs)
    };
}

struct PodRmReport {
    // omitted: Err (free-form, error or recursive)
    std::optional<std::string> Id;
    // omitted: RemovedCtrs (free-form, error or recursive)
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodRmReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &PodRmReport::Id)
    };
}

struct SecretRmReport {
    // omitted: Err (free-form, error or recursive)
    std::optional<std::string> ID;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SecretRmReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &SecretRmReport::ID)
    };
}

struct SecretCreateReport {
    std::optional<std::string> ID;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SecretCreateReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &SecretCreateReport::ID)
    };
}

struct PlaySecret {
    std::optional<::CDY::container_api::types::podman::SecretCreateReport> CreateReport;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PlaySecret>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CreateReport", &PlaySecret::CreateReport)
    };
}

struct PodStopReport {
    // omitted: Errs (free-form, error or recursive)
    std::optional<std::string> Id;
    std::optional<std::string> RawInput;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodStopReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &PodStopReport::Id),
        ::CDY::utils::json_field("RawInput", &PodStopReport::RawInput)
    };
}

struct VolumeRmReport {
    // omitted: Err (free-form, error or recursive)
    std::optional<std::string> Id;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<VolumeRmReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &VolumeRmReport::Id)
    };
}

struct PlayKubeVolume {
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PlayKubeVolume>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &PlayKubeVolume::Name)
    };
}

struct PlayKubeReport {
    std::optional<std::int32_t> ExitCode;
    std::optional<std::vector<::CDY::container_api::types::podman::PlayKubePod>> Pods;
    std::optional<std::vector<::CDY::container_api::types::podman::PodRmReport>> RmReport;
    std::optional<std::vector<::CDY::container_api::types::podman::SecretRmReport>> SecretRmReport;
    std::optional<std::vector<::CDY::container_api::types::podman::PlaySecret>> Secrets;
    std::optional<std::string> ServiceContainerID;
    std::optional<std::vector<::CDY::container_api::types::podman::PodStopReport>> StopReport;
    std::optional<std::vector<std::string>> ValidationWarnings;
    std::optional<std::vector<::CDY::container_api::types::podman::VolumeRmReport>> VolumeRmReport;
    std::optional<std::vector<::CDY::container_api::types::podman::PlayKubeVolume>> Volumes;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PlayKubeReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ExitCode", &PlayKubeReport::ExitCode),
        ::CDY::utils::json_field("Pods", &PlayKubeReport::Pods),
        ::CDY::utils::json_field("RmReport", &PlayKubeReport::RmReport),
        ::CDY::utils::json_field("SecretRmReport", &PlayKubeReport::SecretRmReport),
        ::CDY::utils::json_field("Secrets", &PlayKubeReport::Secrets),
        ::CDY::utils::json_field("ServiceContainerID", &PlayKubeReport::ServiceContainerID),
        ::CDY::utils::json_field("StopReport", &PlayKubeReport::StopReport),
        ::CDY::utils::json_field("ValidationWarnings", &PlayKubeReport::ValidationWarnings),
        ::CDY::utils::json_field("VolumeRmReport", &PlayKubeReport::VolumeRmReport),
        ::CDY::utils::json_field("Volumes", &PlayKubeReport::Volumes)
    };
}

struct PodBasicConfig {
    std::optional<std::string> exit_policy;
    std::optional<std::string> hostname;
    std::optional<std::vector<std::string>> infra_command;
    std::optional<std::string> infra_conmon_pid_file;
    std::optional<std::string> infra_image;
    std::optional<std::string> infra_name;
    std::optional<::CDY::container_api::types::podman::Namespace> ipcns;
    std::optional<std::map<std::string, std::string>> labels;
    std::optional<std::string> name;
    std::optional<bool> no_infra;
    std::optional<::CDY::container_api::types::podman::Namespace> pidns;
    std::optional<std::vector<std::string>> pod_create_command;
    std::optional<std::vector<std::string>> pod_devices;
    std::optional<std::string> restart_policy;
    std::optional<std::uint64_t> restart_tries;
    std::optional<bool> share_parent;
    std::optional<std::vector<std::string>> shared_namespaces;
    std::optional<std::map<std::string, std::string>> sysctl;
    std::optional<::CDY::container_api::types::podman::Namespace> userns;
    std::optional<::CDY::container_api::types::podman::Namespace> utsns;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodBasicConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("exit_policy", &PodBasicConfig::exit_policy),
        ::CDY::utils::json_field("hostname", &PodBasicConfig::hostname),
        ::CDY::utils::json_field("infra_command", &PodBasicConfig::infra_command),
        ::CDY::utils::json_field("infra_conmon_pid_file", &PodBasicConfig::infra_conmon_pid_file),
        ::CDY::utils::json_field("infra_image", &PodBasicConfig::infra_image),
        ::CDY::utils::json_field("infra_name", &PodBasicConfig::infra_name),
        ::CDY::utils::json_field("ipcns", &PodBasicConfig::ipcns),
        ::CDY::utils::json_field("labels", &PodBasicConfig::labels),
        ::CDY::utils::json_field("name", &PodBasicConfig::name),
        ::CDY::utils::json_field("no_infra", &PodBasicConfig::no_infra),
        ::CDY::utils::json_field("pidns", &PodBasicConfig::pidns),
        ::CDY::utils::json_field("pod_create_command", &PodBasicConfig::pod_create_command),
        ::CDY::utils::json_field("pod_devices", &PodBasicConfig::pod_devices),
        ::CDY::utils::json_field("restart_policy", &PodBasicConfig::restart_policy),
        ::CDY::utils::json_field("restart_tries", &PodBasicConfig::restart_tries),
        ::CDY::utils::json_field("share_parent", &PodBasicConfig::share_parent),
        ::CDY::utils::json_field("shared_namespaces", &PodBasicConfig::shared_namespaces),
        ::CDY::utils::json_field("sysctl", &PodBasicConfig::sysctl),
        ::CDY::utils::json_field("userns", &PodBasicConfig::userns),
        ::CDY::utils::json_field("utsns", &PodBasicConfig::utsns)
    };
}

struct PodCgroupConfig {
    std::optional<std::string> cgroup_parent;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodCgroupConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("cgroup_parent", &PodCgroupConfig::cgroup_parent)
    };
}

struct PodCreateOptions {
    std::optional<std::string> cgroup_parent;
    std::optional<std::string> container_command;
    std::optional<std::string> container_conmon_pidfile;
    std::optional<std::string> container_name;
    std::optional<double> cpus;
    std::optional<std::string> cpuset_cpus;
    std::optional<std::vector<std::string>> create_command;
    std::optional<std::vector<std::string>> device_read_bps;
    std::optional<std::vector<std::string>> devices;
    std::optional<std::string> exit_policy;
    std::optional<std::string> hostname;
    std::optional<bool> infra;
    std::optional<std::string> infra_image;
    std::optional<std::string> ipc;
    std::optional<std::map<std::string, std::string>> labels;
    std::optional<std::string> name;
    std::optional<::CDY::container_api::types::podman::NetOptions> net;
    std::optional<std::string> pid;
    std::optional<std::string> restart;
    std::optional<std::vector<std::string>> security_opt;
    std::optional<std::vector<std::string>> share;
    std::optional<bool> share_parent;
    std::optional<std::vector<std::string>> sysctl;
    std::optional<std::string> uts;
    std::optional<std::vector<std::string>> volume;
    std::optional<std::vector<std::string>> volumes_from;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodCreateOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("cgroup_parent", &PodCreateOptions::cgroup_parent),
        ::CDY::utils::json_field("container_command", &PodCreateOptions::container_command),
        ::CDY::utils::json_field("container_conmon_pidfile", &PodCreateOptions::container_conmon_pidfile),
        ::CDY::utils::json_field("container_name", &PodCreateOptions::container_name),
        ::CDY::utils::json_field("cpus", &PodCreateOptions::cpus),
        ::CDY::utils::json_field("cpuset_cpus", &PodCreateOptions::cpuset_cpus),
        ::CDY::utils::json_field("create_command", &PodCreateOptions::create_command),
        ::CDY::utils::json_field("device_read_bps", &PodCreateOptions::device_read_bps),
        ::CDY::utils::json_field("devices", &PodCreateOptions::devices),
        ::CDY::utils::json_field("exit_policy", &PodCreateOptions::exit_policy),
        ::CDY::utils::json_field("hostname", &PodCreateOptions::hostname),
        ::CDY::utils::json_field("infra", &PodCreateOptions::infra),
        ::CDY::utils::json_field("infra_image", &PodCreateOptions::infra_image),
        ::CDY::utils::json_field("ipc", &PodCreateOptions::ipc),
        ::CDY::utils::json_field("labels", &PodCreateOptions::labels),
        ::CDY::utils::json_field("name", &PodCreateOptions::name),
        ::CDY::utils::json_field("net", &PodCreateOptions::net),
        ::CDY::utils::json_field("pid", &PodCreateOptions::pid),
        ::CDY::utils::json_field("restart", &PodCreateOptions::restart),
        ::CDY::utils::json_field("security_opt", &PodCreateOptions::security_opt),
        ::CDY::utils::json_field("share", &PodCreateOptions::share),
        ::CDY::utils::json_field("share_parent", &PodCreateOptions::share_parent),
        ::CDY::utils::json_field("sysctl", &PodCreateOptions::sysctl),
        ::CDY::utils::json_field("uts", &PodCreateOptions::uts),
        ::CDY::utils::json_field("volume", &PodCreateOptions::volume),
        ::CDY::utils::json_field("volumes_from", &PodCreateOptions::volumes_from)
    };
}

struct PodKillReport {
    // omitted: Errs (free-form, error or recursive)
    std::optional<std::string> Id;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodKillReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &PodKillReport::Id)
    };
}

struct PodNetworkConfig {
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::PerNetworkOptions>> Networks;
    std::optional<std::vector<std::string>> dns_option;
    std::optional<std::vector<std::string>> dns_search;
    std::optional<std::vector<std::string>> dns_server;
    std::optional<std::vector<std::string>> hostadd;
    std::optional<std::string> hostsFile;
    std::optional<::CDY::container_api::types::podman::Namespace> netns;
    std::optional<std::map<std::string, std::optional<std::vector<std::string>>>> network_options;
    std::optional<bool> no_manage_hostname;
    std::optional<bool> no_manage_hosts;
    std::optional<bool> no_manage_resolv_conf;
    std::optional<std::vector<::CDY::container_api::types::podman::PortMapping>> portmappings;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodNetworkConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Networks", &PodNetworkConfig::Networks),
        ::CDY::utils::json_field("dns_option", &PodNetworkConfig::dns_option),
        ::CDY::utils::json_field("dns_search", &PodNetworkConfig::dns_search),
        ::CDY::utils::json_field("dns_server", &PodNetworkConfig::dns_server),
        ::CDY::utils::json_field("hostadd", &PodNetworkConfig::hostadd),
        ::CDY::utils::json_field("hostsFile", &PodNetworkConfig::hostsFile),
        ::CDY::utils::json_field("netns", &PodNetworkConfig::netns),
        ::CDY::utils::json_field("network_options", &PodNetworkConfig::network_options),
        ::CDY::utils::json_field("no_manage_hostname", &PodNetworkConfig::no_manage_hostname),
        ::CDY::utils::json_field("no_manage_hosts", &PodNetworkConfig::no_manage_hosts),
        ::CDY::utils::json_field("no_manage_resolv_conf", &PodNetworkConfig::no_manage_resolv_conf),
        ::CDY::utils::json_field("portmappings", &PodNetworkConfig::portmappings)
    };
}

struct PodPauseReport {
    // omitted: Errs (free-form, error or recursive)
    std::optional<std::string> Id;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodPauseReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &PodPauseReport::Id)
    };
}

struct PodPruneReport {
    // omitted: Err (free-form, error or recursive)
    std::optional<std::string> Id;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodPruneReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &PodPruneReport::Id)
    };
}

struct PodResourceConfig {
    std::optional<::CDY::container_api::types::podman::LinuxResources> resource_limits;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodResourceConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("resource_limits", &PodResourceConfig::resource_limits)
    };
}

struct PodRestartReport {
    // omitted: Errs (free-form, error or recursive)
    std::optional<std::string> Id;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodRestartReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &PodRestartReport::Id)
    };
}

struct PodSecurityConfig {
    std::optional<::CDY::container_api::types::podman::IDMappingOptions> idmappings;
    std::optional<std::vector<std::string>> security_opt;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodSecurityConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("idmappings", &PodSecurityConfig::idmappings),
        ::CDY::utils::json_field("security_opt", &PodSecurityConfig::security_opt)
    };
}

struct PodSpecGenerator {
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::PerNetworkOptions>> Networks;
    std::optional<std::string> cgroup_parent;
    std::optional<std::vector<std::string>> dns_option;
    std::optional<std::vector<std::string>> dns_search;
    std::optional<std::vector<std::string>> dns_server;
    std::optional<std::string> exit_policy;
    std::optional<std::vector<std::string>> hostadd;
    std::optional<std::string> hostname;
    std::optional<std::string> hostsFile;
    std::optional<::CDY::container_api::types::podman::IDMappingOptions> idmappings;
    std::optional<std::vector<::CDY::container_api::types::podman::ImageVolume>> image_volumes;
    std::optional<std::vector<std::string>> infra_command;
    std::optional<std::string> infra_conmon_pid_file;
    std::optional<std::string> infra_image;
    std::optional<std::string> infra_name;
    std::optional<::CDY::container_api::types::podman::Namespace> ipcns;
    std::optional<std::map<std::string, std::string>> labels;
    std::optional<std::vector<::CDY::container_api::types::podman::SpecsGoMount>> mounts;
    std::optional<std::string> name;
    std::optional<::CDY::container_api::types::podman::Namespace> netns;
    std::optional<std::map<std::string, std::optional<std::vector<std::string>>>> network_options;
    std::optional<bool> no_infra;
    std::optional<bool> no_manage_hostname;
    std::optional<bool> no_manage_hosts;
    std::optional<bool> no_manage_resolv_conf;
    std::optional<std::vector<::CDY::container_api::types::podman::OverlayVolume>> overlay_volumes;
    std::optional<::CDY::container_api::types::podman::Namespace> pidns;
    std::optional<std::vector<std::string>> pod_create_command;
    std::optional<std::vector<std::string>> pod_devices;
    std::optional<std::vector<::CDY::container_api::types::podman::PortMapping>> portmappings;
    std::optional<::CDY::container_api::types::podman::LinuxResources> resource_limits;
    std::optional<std::string> restart_policy;
    std::optional<std::uint64_t> restart_tries;
    std::optional<std::vector<std::string>> security_opt;
    std::optional<std::string> serviceContainerID;
    std::optional<bool> share_parent;
    std::optional<std::vector<std::string>> shared_namespaces;
    std::optional<std::int64_t> shm_size;
    std::optional<std::int64_t> shm_size_systemd;
    std::optional<std::map<std::string, std::string>> sysctl;
    std::optional<::CDY::container_api::types::podman::Namespace> userns;
    std::optional<::CDY::container_api::types::podman::Namespace> utsns;
    std::optional<std::vector<::CDY::container_api::types::podman::NamedVolume>> volumes;
    std::optional<std::vector<std::string>> volumes_from;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodSpecGenerator>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Networks", &PodSpecGenerator::Networks),
        ::CDY::utils::json_field("cgroup_parent", &PodSpecGenerator::cgroup_parent),
        ::CDY::utils::json_field("dns_option", &PodSpecGenerator::dns_option),
        ::CDY::utils::json_field("dns_search", &PodSpecGenerator::dns_search),
        ::CDY::utils::json_field("dns_server", &PodSpecGenerator::dns_server),
        ::CDY::utils::json_field("exit_policy", &PodSpecGenerator::exit_policy),
        ::CDY::utils::json_field("hostadd", &PodSpecGenerator::hostadd),
        ::CDY::utils::json_field("hostname", &PodSpecGenerator::hostname),
        ::CDY::utils::json_field("hostsFile", &PodSpecGenerator::hostsFile),
        ::CDY::utils::json_field("idmappings", &PodSpecGenerator::idmappings),
        ::CDY::utils::json_field("image_volumes", &PodSpecGenerator::image_volumes),
        ::CDY::utils::json_field("infra_command", &PodSpecGenerator::infra_command),
        ::CDY::utils::json_field("infra_conmon_pid_file", &PodSpecGenerator::infra_conmon_pid_file),
        ::CDY::utils::json_field("infra_image", &PodSpecGenerator::infra_image),
        ::CDY::utils::json_field("infra_name", &PodSpecGenerator::infra_name),
        ::CDY::utils::json_field("ipcns", &PodSpecGenerator::ipcns),
        ::CDY::utils::json_field("labels", &PodSpecGenerator::labels),
        ::CDY::utils::json_field("mounts", &PodSpecGenerator::mounts),
        ::CDY::utils::json_field("name", &PodSpecGenerator::name),
        ::CDY::utils::json_field("netns", &PodSpecGenerator::netns),
        ::CDY::utils::json_field("network_options", &PodSpecGenerator::network_options),
        ::CDY::utils::json_field("no_infra", &PodSpecGenerator::no_infra),
        ::CDY::utils::json_field("no_manage_hostname", &PodSpecGenerator::no_manage_hostname),
        ::CDY::utils::json_field("no_manage_hosts", &PodSpecGenerator::no_manage_hosts),
        ::CDY::utils::json_field("no_manage_resolv_conf", &PodSpecGenerator::no_manage_resolv_conf),
        ::CDY::utils::json_field("overlay_volumes", &PodSpecGenerator::overlay_volumes),
        ::CDY::utils::json_field("pidns", &PodSpecGenerator::pidns),
        ::CDY::utils::json_field("pod_create_command", &PodSpecGenerator::pod_create_command),
        ::CDY::utils::json_field("pod_devices", &PodSpecGenerator::pod_devices),
        ::CDY::utils::json_field("portmappings", &PodSpecGenerator::portmappings),
        ::CDY::utils::json_field("resource_limits", &PodSpecGenerator::resource_limits),
        ::CDY::utils::json_field("restart_policy", &PodSpecGenerator::restart_policy),
        ::CDY::utils::json_field("restart_tries", &PodSpecGenerator::restart_tries),
        ::CDY::utils::json_field("security_opt", &PodSpecGenerator::security_opt),
        ::CDY::utils::json_field("serviceContainerID", &PodSpecGenerator::serviceContainerID),
        ::CDY::utils::json_field("share_parent", &PodSpecGenerator::share_parent),
        ::CDY::utils::json_field("shared_namespaces", &PodSpecGenerator::shared_namespaces),
        ::CDY::utils::json_field("shm_size", &PodSpecGenerator::shm_size),
        ::CDY::utils::json_field("shm_size_systemd", &PodSpecGenerator::shm_size_systemd),
        ::CDY::utils::json_field("sysctl", &PodSpecGenerator::sysctl),
        ::CDY::utils::json_field("userns", &PodSpecGenerator::userns),
        ::CDY::utils::json_field("utsns", &PodSpecGenerator::utsns),
        ::CDY::utils::json_field("volumes", &PodSpecGenerator::volumes),
        ::CDY::utils::json_field("volumes_from", &PodSpecGenerator::volumes_from)
    };
}

struct PodStartReport {
    // omitted: Errs (free-form, error or recursive)
    std::optional<std::string> Id;
    std::optional<std::string> RawInput;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodStartReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &PodStartReport::Id),
        ::CDY::utils::json_field("RawInput", &PodStartReport::RawInput)
    };
}

struct PodStatsReport {
    std::optional<std::string> BlockIO;
    std::optional<std::string> CID;
    std::optional<std::string> CPU;
    std::optional<std::string> Mem;
    std::optional<std::string> MemUsage;
    std::optional<std::string> MemUsageBytes;
    std::optional<std::string> Name;
    std::optional<std::string> NetIO;
    std::optional<std::string> PIDS;
    std::optional<std::string> Pod;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodStatsReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("BlockIO", &PodStatsReport::BlockIO),
        ::CDY::utils::json_field("CID", &PodStatsReport::CID),
        ::CDY::utils::json_field("CPU", &PodStatsReport::CPU),
        ::CDY::utils::json_field("Mem", &PodStatsReport::Mem),
        ::CDY::utils::json_field("MemUsage", &PodStatsReport::MemUsage),
        ::CDY::utils::json_field("MemUsageBytes", &PodStatsReport::MemUsageBytes),
        ::CDY::utils::json_field("Name", &PodStatsReport::Name),
        ::CDY::utils::json_field("NetIO", &PodStatsReport::NetIO),
        ::CDY::utils::json_field("PIDS", &PodStatsReport::PIDS),
        ::CDY::utils::json_field("Pod", &PodStatsReport::Pod)
    };
}

struct PodStorageConfig {
    std::optional<std::vector<::CDY::container_api::types::podman::ImageVolume>> image_volumes;
    std::optional<std::vector<::CDY::container_api::types::podman::SpecsGoMount>> mounts;
    std::optional<std::vector<::CDY::container_api::types::podman::OverlayVolume>> overlay_volumes;
    std::optional<std::int64_t> shm_size;
    std::optional<std::int64_t> shm_size_systemd;
    std::optional<std::vector<::CDY::container_api::types::podman::NamedVolume>> volumes;
    std::optional<std::vector<std::string>> volumes_from;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodStorageConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("image_volumes", &PodStorageConfig::image_volumes),
        ::CDY::utils::json_field("mounts", &PodStorageConfig::mounts),
        ::CDY::utils::json_field("overlay_volumes", &PodStorageConfig::overlay_volumes),
        ::CDY::utils::json_field("shm_size", &PodStorageConfig::shm_size),
        ::CDY::utils::json_field("shm_size_systemd", &PodStorageConfig::shm_size_systemd),
        ::CDY::utils::json_field("volumes", &PodStorageConfig::volumes),
        ::CDY::utils::json_field("volumes_from", &PodStorageConfig::volumes_from)
    };
}

struct PodTopOKBody {
    std::optional<std::vector<std::vector<std::string>>> Processes;
    std::optional<std::vector<std::string>> Titles;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodTopOKBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Processes", &PodTopOKBody::Processes),
        ::CDY::utils::json_field("Titles", &PodTopOKBody::Titles)
    };
}

struct PodUnpauseReport {
    // omitted: Errs (free-form, error or recursive)
    std::optional<std::string> Id;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PodUnpauseReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &PodUnpauseReport::Id)
    };
}

struct PruneReport {
    std::optional<std::uint64_t> SpaceReclaimed;
    std::optional<std::vector<std::string>> VolumesDeleted;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PruneReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("SpaceReclaimed", &PruneReport::SpaceReclaimed),
        ::CDY::utils::json_field("VolumesDeleted", &PruneReport::VolumesDeleted)
    };
}

struct QuadletRemoveReport {
    // omitted: Errors (free-form, error or recursive)
    std::optional<std::vector<std::string>> Removed;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<QuadletRemoveReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Removed", &QuadletRemoveReport::Removed)
    };
}

struct ReportsPruneReport {
    // omitted: Err (free-form, error or recursive)
    std::optional<std::string> Id;
    std::optional<std::uint64_t> Size;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ReportsPruneReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &ReportsPruneReport::Id),
        ::CDY::utils::json_field("Size", &ReportsPruneReport::Size)
    };
}

struct Resources {
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceReadBps;
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceReadIOps;
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceWriteBps;
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceWriteIOps;
    std::optional<std::uint16_t> BlkioWeight;
    std::optional<std::vector<::CDY::container_api::types::podman::WeightDevice>> BlkioWeightDevice;
    std::optional<std::string> CgroupParent;
    std::optional<std::int64_t> CpuCount;
    std::optional<std::int64_t> CpuPercent;
    std::optional<std::int64_t> CpuPeriod;
    std::optional<std::int64_t> CpuQuota;
    std::optional<std::int64_t> CpuRealtimePeriod;
    std::optional<std::int64_t> CpuRealtimeRuntime;
    std::optional<std::int64_t> CpuShares;
    std::optional<std::string> CpusetCpus;
    std::optional<std::string> CpusetMems;
    std::optional<std::vector<std::string>> DeviceCgroupRules;
    std::optional<std::vector<::CDY::container_api::types::podman::DeviceRequest>> DeviceRequests;
    std::optional<std::vector<::CDY::container_api::types::podman::DeviceMapping>> Devices;
    std::optional<std::uint64_t> IOMaximumBandwidth;
    std::optional<std::uint64_t> IOMaximumIOps;
    std::optional<std::int64_t> Memory;
    std::optional<std::int64_t> MemoryReservation;
    std::optional<std::int64_t> MemorySwap;
    std::optional<std::int64_t> MemorySwappiness;
    std::optional<std::int64_t> NanoCpus;
    std::optional<bool> OomKillDisable;
    std::optional<std::int64_t> PidsLimit;
    std::optional<std::vector<::CDY::container_api::types::podman::Ulimit>> Ulimits;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Resources>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("BlkioDeviceReadBps", &Resources::BlkioDeviceReadBps),
        ::CDY::utils::json_field("BlkioDeviceReadIOps", &Resources::BlkioDeviceReadIOps),
        ::CDY::utils::json_field("BlkioDeviceWriteBps", &Resources::BlkioDeviceWriteBps),
        ::CDY::utils::json_field("BlkioDeviceWriteIOps", &Resources::BlkioDeviceWriteIOps),
        ::CDY::utils::json_field("BlkioWeight", &Resources::BlkioWeight),
        ::CDY::utils::json_field("BlkioWeightDevice", &Resources::BlkioWeightDevice),
        ::CDY::utils::json_field("CgroupParent", &Resources::CgroupParent),
        ::CDY::utils::json_field("CpuCount", &Resources::CpuCount),
        ::CDY::utils::json_field("CpuPercent", &Resources::CpuPercent),
        ::CDY::utils::json_field("CpuPeriod", &Resources::CpuPeriod),
        ::CDY::utils::json_field("CpuQuota", &Resources::CpuQuota),
        ::CDY::utils::json_field("CpuRealtimePeriod", &Resources::CpuRealtimePeriod),
        ::CDY::utils::json_field("CpuRealtimeRuntime", &Resources::CpuRealtimeRuntime),
        ::CDY::utils::json_field("CpuShares", &Resources::CpuShares),
        ::CDY::utils::json_field("CpusetCpus", &Resources::CpusetCpus),
        ::CDY::utils::json_field("CpusetMems", &Resources::CpusetMems),
        ::CDY::utils::json_field("DeviceCgroupRules", &Resources::DeviceCgroupRules),
        ::CDY::utils::json_field("DeviceRequests", &Resources::DeviceRequests),
        ::CDY::utils::json_field("Devices", &Resources::Devices),
        ::CDY::utils::json_field("IOMaximumBandwidth", &Resources::IOMaximumBandwidth),
        ::CDY::utils::json_field("IOMaximumIOps", &Resources::IOMaximumIOps),
        ::CDY::utils::json_field("Memory", &Resources::Memory),
        ::CDY::utils::json_field("MemoryReservation", &Resources::MemoryReservation),
        ::CDY::utils::json_field("MemorySwap", &Resources::MemorySwap),
        ::CDY::utils::json_field("MemorySwappiness", &Resources::MemorySwappiness),
        ::CDY::utils::json_field("NanoCpus", &Resources::NanoCpus),
        ::CDY::utils::json_field("OomKillDisable", &Resources::OomKillDisable),
        ::CDY::utils::json_field("PidsLimit", &Resources::PidsLimit),
        ::CDY::utils::json_field("Ulimits", &Resources::Ulimits)
    };
}

struct Schema2PlatformSpec {
    std::optional<std::string> architecture;
    std::optional<std::vector<std::string>> features;
    std::optional<std::string> os;
    std::optional<std::vector<std::string>> os_features;
    std::optional<std::string> os_version;
    std::optional<std::string> variant;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Schema2PlatformSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("architecture", &Schema2PlatformSpec::architecture),
        ::CDY::utils::json_field("features", &Schema2PlatformSpec::features),
        ::CDY::utils::json_field("os", &Schema2PlatformSpec::os),
        ::CDY::utils::json_field("os.features", &Schema2PlatformSpec::os_features),
        ::CDY::utils::json_field("os.version", &Schema2PlatformSpec::os_version),
        ::CDY::utils::json_field("variant", &Schema2PlatformSpec::variant)
    };
}

struct Schema2ManifestDescriptor {
    std::optional<std::string> digest;
    std::optional<std::string> mediaType;
    std::optional<::CDY::container_api::types::podman::Schema2PlatformSpec> platform;
    std::optional<std::int64_t> size;
    std::optional<std::vector<std::string>> urls;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Schema2ManifestDescriptor>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("digest", &Schema2ManifestDescriptor::digest),
        ::CDY::utils::json_field("mediaType", &Schema2ManifestDescriptor::mediaType),
        ::CDY::utils::json_field("platform", &Schema2ManifestDescriptor::platform),
        ::CDY::utils::json_field("size", &Schema2ManifestDescriptor::size),
        ::CDY::utils::json_field("urls", &Schema2ManifestDescriptor::urls)
    };
}

struct Schema2ListPublic {
    std::optional<std::vector<::CDY::container_api::types::podman::Schema2ManifestDescriptor>> manifests;
    std::optional<std::string> mediaType;
    std::optional<std::int64_t> schemaVersion;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Schema2ListPublic>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("manifests", &Schema2ListPublic::manifests),
        ::CDY::utils::json_field("mediaType", &Schema2ListPublic::mediaType),
        ::CDY::utils::json_field("schemaVersion", &Schema2ListPublic::schemaVersion)
    };
}

struct ScpReport {
    std::optional<std::string> Id;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ScpReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &ScpReport::Id)
    };
}

struct SearchResult {
    std::optional<std::string> description;
    std::optional<bool> is_automated;
    std::optional<bool> is_official;
    std::optional<std::string> name;
    std::optional<std::int64_t> star_count;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SearchResult>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("description", &SearchResult::description),
        ::CDY::utils::json_field("is_automated", &SearchResult::is_automated),
        ::CDY::utils::json_field("is_official", &SearchResult::is_official),
        ::CDY::utils::json_field("name", &SearchResult::name),
        ::CDY::utils::json_field("star_count", &SearchResult::star_count)
    };
}

struct SecretDriverSpec {
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Options;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SecretDriverSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &SecretDriverSpec::Name),
        ::CDY::utils::json_field("Options", &SecretDriverSpec::Options)
    };
}

struct SecretCreate {
    std::optional<std::string> Data;
    std::optional<::CDY::container_api::types::podman::SecretDriverSpec> Driver;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SecretCreate>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Data", &SecretCreate::Data),
        ::CDY::utils::json_field("Driver", &SecretCreate::Driver),
        ::CDY::utils::json_field("Labels", &SecretCreate::Labels),
        ::CDY::utils::json_field("Name", &SecretCreate::Name)
    };
}

struct SecretSpec {
    std::optional<::CDY::container_api::types::podman::SecretDriverSpec> Driver;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SecretSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Driver", &SecretSpec::Driver),
        ::CDY::utils::json_field("Labels", &SecretSpec::Labels),
        ::CDY::utils::json_field("Name", &SecretSpec::Name)
    };
}

struct SecretInfoReport {
    std::optional<std::string> CreatedAt;
    std::optional<std::string> ID;
    std::optional<std::string> SecretData;
    std::optional<::CDY::container_api::types::podman::SecretSpec> Spec;
    std::optional<std::string> UpdatedAt;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SecretInfoReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CreatedAt", &SecretInfoReport::CreatedAt),
        ::CDY::utils::json_field("ID", &SecretInfoReport::ID),
        ::CDY::utils::json_field("SecretData", &SecretInfoReport::SecretData),
        ::CDY::utils::json_field("Spec", &SecretInfoReport::Spec),
        ::CDY::utils::json_field("UpdatedAt", &SecretInfoReport::UpdatedAt)
    };
}

struct SecretVersion {
    std::optional<std::int64_t> Index;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SecretVersion>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Index", &SecretVersion::Index)
    };
}

struct SecretInfoReportCompat {
    std::optional<std::string> CreatedAt;
    std::optional<std::string> ID;
    std::optional<std::string> SecretData;
    std::optional<::CDY::container_api::types::podman::SecretSpec> Spec;
    std::optional<std::string> UpdatedAt;
    std::optional<::CDY::container_api::types::podman::SecretVersion> Version;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SecretInfoReportCompat>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CreatedAt", &SecretInfoReportCompat::CreatedAt),
        ::CDY::utils::json_field("ID", &SecretInfoReportCompat::ID),
        ::CDY::utils::json_field("SecretData", &SecretInfoReportCompat::SecretData),
        ::CDY::utils::json_field("Spec", &SecretInfoReportCompat::Spec),
        ::CDY::utils::json_field("UpdatedAt", &SecretInfoReportCompat::UpdatedAt),
        ::CDY::utils::json_field("Version", &SecretInfoReportCompat::Version)
    };
}

struct SpecGenerator {
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::PerNetworkOptions>> Networks;
    std::optional<std::map<std::string, std::string>> annotations;
    std::optional<std::string> apparmor_profile;
    std::optional<std::vector<::CDY::container_api::types::podman::ArtifactVolume>> artifact_volumes;
    std::optional<std::string> base_hosts_file;
    std::optional<std::vector<std::string>> cap_add;
    std::optional<std::vector<std::string>> cap_drop;
    std::optional<std::string> cgroup_parent;
    std::optional<::CDY::container_api::types::podman::Namespace> cgroupns;
    std::optional<std::string> cgroups_mode;
    std::optional<std::vector<std::string>> chroot_directories;
    std::optional<std::vector<std::string>> command;
    std::optional<std::string> conmon_pid_file;
    std::optional<std::vector<std::string>> containerCreateCommand;
    std::optional<bool> create_working_dir;
    std::optional<std::vector<std::string>> dependencyContainers;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxDeviceCgroup>> device_cgroup_rule;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxDevice>> devices;
    std::optional<std::vector<std::string>> devices_from;
    std::optional<std::vector<std::string>> dns_option;
    std::optional<std::vector<std::string>> dns_search;
    std::optional<std::vector<std::string>> dns_server;
    std::optional<std::vector<std::string>> entrypoint;
    std::optional<std::map<std::string, std::string>> env;
    std::optional<bool> env_host;
    std::optional<std::vector<std::string>> envmerge;
    std::optional<std::map<std::string, std::string>> expose;
    std::optional<std::vector<std::string>> gpus;
    std::optional<std::string> group_entry;
    std::optional<std::vector<std::string>> groups;
    std::optional<std::int64_t> health_check_on_failure_action;
    std::optional<std::string> healthLogDestination;
    std::optional<std::uint64_t> healthMaxLogCount;
    std::optional<std::uint64_t> healthMaxLogSize;
    std::optional<::CDY::container_api::types::podman::Schema2HealthConfig> healthconfig;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxDevice>> host_device_list;
    std::optional<std::vector<std::string>> hostadd;
    std::optional<std::string> hostname;
    std::optional<std::vector<std::string>> hostusers;
    std::optional<bool> httpproxy;
    std::optional<::CDY::container_api::types::podman::IDMappingOptions> idmappings;
    std::optional<std::string> image;
    std::optional<std::string> image_arch;
    std::optional<std::string> image_os;
    std::optional<std::string> image_variant;
    std::optional<std::string> image_volume_mode;
    std::optional<std::vector<::CDY::container_api::types::podman::ImageVolume>> image_volumes;
    std::optional<bool> init;
    std::optional<std::string> init_container_type;
    std::optional<std::string> init_path;
    std::optional<::CDY::container_api::types::podman::LinuxIntelRdt> intelRdt;
    std::optional<::CDY::container_api::types::podman::Namespace> ipcns;
    std::optional<bool> label_nested;
    std::optional<std::map<std::string, std::string>> labels;
    std::optional<::CDY::container_api::types::podman::LogConfigLibpod> log_configuration;
    std::optional<bool> manage_password;
    std::optional<std::vector<std::string>> mask;
    std::optional<std::vector<::CDY::container_api::types::podman::SpecsGoMount>> mounts;
    std::optional<std::string> name;
    std::optional<::CDY::container_api::types::podman::Namespace> netns;
    std::optional<std::map<std::string, std::optional<std::vector<std::string>>>> network_options;
    std::optional<std::vector<std::string>> networkOrder;
    std::optional<bool> no_new_privileges;
    std::optional<std::string> oci_runtime;
    std::optional<std::int64_t> oom_score_adj;
    std::optional<std::vector<::CDY::container_api::types::podman::OverlayVolume>> overlay_volumes;
    std::optional<std::string> passwd_entry;
    std::optional<::CDY::container_api::types::podman::LinuxPersonality> personality;
    std::optional<::CDY::container_api::types::podman::Namespace> pidns;
    std::optional<std::string> pod;
    std::optional<std::vector<::CDY::container_api::types::podman::PortMapping>> portmappings;
    std::optional<bool> privileged;
    std::optional<std::vector<std::string>> procfs_opts;
    std::optional<bool> publish_image_ports;
    std::optional<std::vector<::CDY::container_api::types::podman::POSIXRlimit>> r_limits;
    std::optional<std::string> raw_image_name;
    std::optional<bool> read_only_filesystem;
    std::optional<bool> read_write_tmpfs;
    std::optional<bool> remove;
    std::optional<bool> removeImage;
    std::optional<::CDY::container_api::types::podman::LinuxResources> resource_limits;
    std::optional<std::string> restart_policy;
    std::optional<std::uint64_t> restart_tries;
    std::optional<std::string> rootfs;
    std::optional<std::string> rootfs_mapping;
    std::optional<bool> rootfs_overlay;
    std::optional<std::string> rootfs_propagation;
    std::optional<std::string> sdnotifyMode;
    std::optional<std::string> seccomp_policy;
    std::optional<std::string> seccomp_profile;
    std::optional<std::string> seccomp_profile_path;
    std::optional<std::map<std::string, std::string>> secret_env;
    std::optional<std::vector<::CDY::container_api::types::podman::SpecgenSecret>> secrets;
    std::optional<std::vector<std::string>> selinux_opts;
    std::optional<std::int64_t> shm_size;
    std::optional<std::int64_t> shm_size_systemd;
    std::optional<::CDY::container_api::types::podman::StartupHealthCheck> startupHealthConfig;
    std::optional<bool> stdin_;
    std::optional<std::int64_t> stop_signal;
    std::optional<std::uint64_t> stop_timeout;
    std::optional<std::map<std::string, std::string>> storage_opts;
    std::optional<std::map<std::string, std::string>> sysctl;
    std::optional<std::string> systemd;
    std::optional<bool> terminal;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::LinuxThrottleDevice>> throttleReadBpsDevice;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::LinuxThrottleDevice>> throttleReadIOPSDevice;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::LinuxThrottleDevice>> throttleWriteBpsDevice;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::LinuxThrottleDevice>> throttleWriteIOPSDevice;
    std::optional<std::uint64_t> timeout;
    std::optional<std::string> timezone;
    std::optional<std::string> umask;
    std::optional<std::map<std::string, std::string>> unified;
    std::optional<std::vector<std::string>> unmask;
    std::optional<std::vector<std::string>> unsetenv;
    std::optional<bool> unsetenvall;
    std::optional<bool> use_image_hostname;
    std::optional<bool> use_image_hosts;
    std::optional<bool> use_image_resolve_conf;
    std::optional<std::string> user;
    std::optional<::CDY::container_api::types::podman::Namespace> userns;
    std::optional<::CDY::container_api::types::podman::Namespace> utsns;
    std::optional<bool> volatile_;
    std::optional<std::vector<::CDY::container_api::types::podman::NamedVolume>> volumes;
    std::optional<std::vector<std::string>> volumes_from;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::LinuxWeightDevice>> weightDevice;
    std::optional<std::string> work_dir;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SpecGenerator>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Networks", &SpecGenerator::Networks),
        ::CDY::utils::json_field("annotations", &SpecGenerator::annotations),
        ::CDY::utils::json_field("apparmor_profile", &SpecGenerator::apparmor_profile),
        ::CDY::utils::json_field("artifact_volumes", &SpecGenerator::artifact_volumes),
        ::CDY::utils::json_field("base_hosts_file", &SpecGenerator::base_hosts_file),
        ::CDY::utils::json_field("cap_add", &SpecGenerator::cap_add),
        ::CDY::utils::json_field("cap_drop", &SpecGenerator::cap_drop),
        ::CDY::utils::json_field("cgroup_parent", &SpecGenerator::cgroup_parent),
        ::CDY::utils::json_field("cgroupns", &SpecGenerator::cgroupns),
        ::CDY::utils::json_field("cgroups_mode", &SpecGenerator::cgroups_mode),
        ::CDY::utils::json_field("chroot_directories", &SpecGenerator::chroot_directories),
        ::CDY::utils::json_field("command", &SpecGenerator::command),
        ::CDY::utils::json_field("conmon_pid_file", &SpecGenerator::conmon_pid_file),
        ::CDY::utils::json_field("containerCreateCommand", &SpecGenerator::containerCreateCommand),
        ::CDY::utils::json_field("create_working_dir", &SpecGenerator::create_working_dir),
        ::CDY::utils::json_field("dependencyContainers", &SpecGenerator::dependencyContainers),
        ::CDY::utils::json_field("device_cgroup_rule", &SpecGenerator::device_cgroup_rule),
        ::CDY::utils::json_field("devices", &SpecGenerator::devices),
        ::CDY::utils::json_field("devices_from", &SpecGenerator::devices_from),
        ::CDY::utils::json_field("dns_option", &SpecGenerator::dns_option),
        ::CDY::utils::json_field("dns_search", &SpecGenerator::dns_search),
        ::CDY::utils::json_field("dns_server", &SpecGenerator::dns_server),
        ::CDY::utils::json_field("entrypoint", &SpecGenerator::entrypoint),
        ::CDY::utils::json_field("env", &SpecGenerator::env),
        ::CDY::utils::json_field("env_host", &SpecGenerator::env_host),
        ::CDY::utils::json_field("envmerge", &SpecGenerator::envmerge),
        ::CDY::utils::json_field("expose", &SpecGenerator::expose),
        ::CDY::utils::json_field("gpus", &SpecGenerator::gpus),
        ::CDY::utils::json_field("group_entry", &SpecGenerator::group_entry),
        ::CDY::utils::json_field("groups", &SpecGenerator::groups),
        ::CDY::utils::json_field("health_check_on_failure_action", &SpecGenerator::health_check_on_failure_action),
        ::CDY::utils::json_field("healthLogDestination", &SpecGenerator::healthLogDestination),
        ::CDY::utils::json_field("healthMaxLogCount", &SpecGenerator::healthMaxLogCount),
        ::CDY::utils::json_field("healthMaxLogSize", &SpecGenerator::healthMaxLogSize),
        ::CDY::utils::json_field("healthconfig", &SpecGenerator::healthconfig),
        ::CDY::utils::json_field("host_device_list", &SpecGenerator::host_device_list),
        ::CDY::utils::json_field("hostadd", &SpecGenerator::hostadd),
        ::CDY::utils::json_field("hostname", &SpecGenerator::hostname),
        ::CDY::utils::json_field("hostusers", &SpecGenerator::hostusers),
        ::CDY::utils::json_field("httpproxy", &SpecGenerator::httpproxy),
        ::CDY::utils::json_field("idmappings", &SpecGenerator::idmappings),
        ::CDY::utils::json_field("image", &SpecGenerator::image),
        ::CDY::utils::json_field("image_arch", &SpecGenerator::image_arch),
        ::CDY::utils::json_field("image_os", &SpecGenerator::image_os),
        ::CDY::utils::json_field("image_variant", &SpecGenerator::image_variant),
        ::CDY::utils::json_field("image_volume_mode", &SpecGenerator::image_volume_mode),
        ::CDY::utils::json_field("image_volumes", &SpecGenerator::image_volumes),
        ::CDY::utils::json_field("init", &SpecGenerator::init),
        ::CDY::utils::json_field("init_container_type", &SpecGenerator::init_container_type),
        ::CDY::utils::json_field("init_path", &SpecGenerator::init_path),
        ::CDY::utils::json_field("intelRdt", &SpecGenerator::intelRdt),
        ::CDY::utils::json_field("ipcns", &SpecGenerator::ipcns),
        ::CDY::utils::json_field("label_nested", &SpecGenerator::label_nested),
        ::CDY::utils::json_field("labels", &SpecGenerator::labels),
        ::CDY::utils::json_field("log_configuration", &SpecGenerator::log_configuration),
        ::CDY::utils::json_field("manage_password", &SpecGenerator::manage_password),
        ::CDY::utils::json_field("mask", &SpecGenerator::mask),
        ::CDY::utils::json_field("mounts", &SpecGenerator::mounts),
        ::CDY::utils::json_field("name", &SpecGenerator::name),
        ::CDY::utils::json_field("netns", &SpecGenerator::netns),
        ::CDY::utils::json_field("network_options", &SpecGenerator::network_options),
        ::CDY::utils::json_field("networkOrder", &SpecGenerator::networkOrder),
        ::CDY::utils::json_field("no_new_privileges", &SpecGenerator::no_new_privileges),
        ::CDY::utils::json_field("oci_runtime", &SpecGenerator::oci_runtime),
        ::CDY::utils::json_field("oom_score_adj", &SpecGenerator::oom_score_adj),
        ::CDY::utils::json_field("overlay_volumes", &SpecGenerator::overlay_volumes),
        ::CDY::utils::json_field("passwd_entry", &SpecGenerator::passwd_entry),
        ::CDY::utils::json_field("personality", &SpecGenerator::personality),
        ::CDY::utils::json_field("pidns", &SpecGenerator::pidns),
        ::CDY::utils::json_field("pod", &SpecGenerator::pod),
        ::CDY::utils::json_field("portmappings", &SpecGenerator::portmappings),
        ::CDY::utils::json_field("privileged", &SpecGenerator::privileged),
        ::CDY::utils::json_field("procfs_opts", &SpecGenerator::procfs_opts),
        ::CDY::utils::json_field("publish_image_ports", &SpecGenerator::publish_image_ports),
        ::CDY::utils::json_field("r_limits", &SpecGenerator::r_limits),
        ::CDY::utils::json_field("raw_image_name", &SpecGenerator::raw_image_name),
        ::CDY::utils::json_field("read_only_filesystem", &SpecGenerator::read_only_filesystem),
        ::CDY::utils::json_field("read_write_tmpfs", &SpecGenerator::read_write_tmpfs),
        ::CDY::utils::json_field("remove", &SpecGenerator::remove),
        ::CDY::utils::json_field("removeImage", &SpecGenerator::removeImage),
        ::CDY::utils::json_field("resource_limits", &SpecGenerator::resource_limits),
        ::CDY::utils::json_field("restart_policy", &SpecGenerator::restart_policy),
        ::CDY::utils::json_field("restart_tries", &SpecGenerator::restart_tries),
        ::CDY::utils::json_field("rootfs", &SpecGenerator::rootfs),
        ::CDY::utils::json_field("rootfs_mapping", &SpecGenerator::rootfs_mapping),
        ::CDY::utils::json_field("rootfs_overlay", &SpecGenerator::rootfs_overlay),
        ::CDY::utils::json_field("rootfs_propagation", &SpecGenerator::rootfs_propagation),
        ::CDY::utils::json_field("sdnotifyMode", &SpecGenerator::sdnotifyMode),
        ::CDY::utils::json_field("seccomp_policy", &SpecGenerator::seccomp_policy),
        ::CDY::utils::json_field("seccomp_profile", &SpecGenerator::seccomp_profile),
        ::CDY::utils::json_field("seccomp_profile_path", &SpecGenerator::seccomp_profile_path),
        ::CDY::utils::json_field("secret_env", &SpecGenerator::secret_env),
        ::CDY::utils::json_field("secrets", &SpecGenerator::secrets),
        ::CDY::utils::json_field("selinux_opts", &SpecGenerator::selinux_opts),
        ::CDY::utils::json_field("shm_size", &SpecGenerator::shm_size),
        ::CDY::utils::json_field("shm_size_systemd", &SpecGenerator::shm_size_systemd),
        ::CDY::utils::json_field("startupHealthConfig", &SpecGenerator::startupHealthConfig),
        ::CDY::utils::json_field("stdin", &SpecGenerator::stdin_),
        ::CDY::utils::json_field("stop_signal", &SpecGenerator::stop_signal),
        ::CDY::utils::json_field("stop_timeout", &SpecGenerator::stop_timeout),
        ::CDY::utils::json_field("storage_opts", &SpecGenerator::storage_opts),
        ::CDY::utils::json_field("sysctl", &SpecGenerator::sysctl),
        ::CDY::utils::json_field("systemd", &SpecGenerator::systemd),
        ::CDY::utils::json_field("terminal", &SpecGenerator::terminal),
        ::CDY::utils::json_field("throttleReadBpsDevice", &SpecGenerator::throttleReadBpsDevice),
        ::CDY::utils::json_field("throttleReadIOPSDevice", &SpecGenerator::throttleReadIOPSDevice),
        ::CDY::utils::json_field("throttleWriteBpsDevice", &SpecGenerator::throttleWriteBpsDevice),
        ::CDY::utils::json_field("throttleWriteIOPSDevice", &SpecGenerator::throttleWriteIOPSDevice),
        ::CDY::utils::json_field("timeout", &SpecGenerator::timeout),
        ::CDY::utils::json_field("timezone", &SpecGenerator::timezone),
        ::CDY::utils::json_field("umask", &SpecGenerator::umask),
        ::CDY::utils::json_field("unified", &SpecGenerator::unified),
        ::CDY::utils::json_field("unmask", &SpecGenerator::unmask),
        ::CDY::utils::json_field("unsetenv", &SpecGenerator::unsetenv),
        ::CDY::utils::json_field("unsetenvall", &SpecGenerator::unsetenvall),
        ::CDY::utils::json_field("use_image_hostname", &SpecGenerator::use_image_hostname),
        ::CDY::utils::json_field("use_image_hosts", &SpecGenerator::use_image_hosts),
        ::CDY::utils::json_field("use_image_resolve_conf", &SpecGenerator::use_image_resolve_conf),
        ::CDY::utils::json_field("user", &SpecGenerator::user),
        ::CDY::utils::json_field("userns", &SpecGenerator::userns),
        ::CDY::utils::json_field("utsns", &SpecGenerator::utsns),
        ::CDY::utils::json_field("volatile", &SpecGenerator::volatile_),
        ::CDY::utils::json_field("volumes", &SpecGenerator::volumes),
        ::CDY::utils::json_field("volumes_from", &SpecGenerator::volumes_from),
        ::CDY::utils::json_field("weightDevice", &SpecGenerator::weightDevice),
        ::CDY::utils::json_field("work_dir", &SpecGenerator::work_dir)
    };
}

struct SystemCheckReport {
    std::optional<std::map<std::string, std::optional<std::vector<std::string>>>> Containers;
    std::optional<bool> Errors;
    std::optional<std::map<std::string, std::optional<std::vector<std::string>>>> Images;
    std::optional<std::map<std::string, std::optional<std::vector<std::string>>>> Layers;
    std::optional<std::map<std::string, std::optional<std::vector<std::string>>>> ROImages;
    std::optional<std::map<std::string, std::optional<std::vector<std::string>>>> ROLayers;
    std::optional<std::map<std::string, std::string>> RemovedContainers;
    std::optional<std::map<std::string, std::optional<std::vector<std::string>>>> RemovedImages;
    std::optional<std::vector<std::string>> RemovedLayers;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SystemCheckReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Containers", &SystemCheckReport::Containers),
        ::CDY::utils::json_field("Errors", &SystemCheckReport::Errors),
        ::CDY::utils::json_field("Images", &SystemCheckReport::Images),
        ::CDY::utils::json_field("Layers", &SystemCheckReport::Layers),
        ::CDY::utils::json_field("ROImages", &SystemCheckReport::ROImages),
        ::CDY::utils::json_field("ROLayers", &SystemCheckReport::ROLayers),
        ::CDY::utils::json_field("RemovedContainers", &SystemCheckReport::RemovedContainers),
        ::CDY::utils::json_field("RemovedImages", &SystemCheckReport::RemovedImages),
        ::CDY::utils::json_field("RemovedLayers", &SystemCheckReport::RemovedLayers)
    };
}

struct SystemComponentVersion_Platform {
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SystemComponentVersion_Platform>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &SystemComponentVersion_Platform::Name)
    };
}

struct SystemComponentVersion {
    std::optional<std::string> ApiVersion;
    std::optional<std::string> Arch;
    std::optional<std::string> BuildTime;
    std::optional<std::vector<::CDY::container_api::types::podman::ComponentVersion>> Components;
    std::optional<bool> Experimental;
    std::optional<std::string> GitCommit;
    std::optional<std::string> GoVersion;
    std::optional<std::string> KernelVersion;
    std::optional<std::string> MinAPIVersion;
    std::optional<std::string> Os;
    std::optional<::CDY::container_api::types::podman::SystemComponentVersion_Platform> Platform;
    std::optional<std::string> Version;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SystemComponentVersion>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ApiVersion", &SystemComponentVersion::ApiVersion),
        ::CDY::utils::json_field("Arch", &SystemComponentVersion::Arch),
        ::CDY::utils::json_field("BuildTime", &SystemComponentVersion::BuildTime),
        ::CDY::utils::json_field("Components", &SystemComponentVersion::Components),
        ::CDY::utils::json_field("Experimental", &SystemComponentVersion::Experimental),
        ::CDY::utils::json_field("GitCommit", &SystemComponentVersion::GitCommit),
        ::CDY::utils::json_field("GoVersion", &SystemComponentVersion::GoVersion),
        ::CDY::utils::json_field("KernelVersion", &SystemComponentVersion::KernelVersion),
        ::CDY::utils::json_field("MinAPIVersion", &SystemComponentVersion::MinAPIVersion),
        ::CDY::utils::json_field("Os", &SystemComponentVersion::Os),
        ::CDY::utils::json_field("Platform", &SystemComponentVersion::Platform),
        ::CDY::utils::json_field("Version", &SystemComponentVersion::Version)
    };
}

struct SystemDfContainerReport {
    std::optional<std::vector<std::string>> Command;
    std::optional<std::string> ContainerID;
    std::optional<std::string> Created;
    std::optional<std::string> Image;
    std::optional<std::int64_t> LocalVolumes;
    std::optional<std::string> Names;
    std::optional<std::int64_t> RWSize;
    std::optional<std::int64_t> Size;
    std::optional<std::string> Status;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SystemDfContainerReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Command", &SystemDfContainerReport::Command),
        ::CDY::utils::json_field("ContainerID", &SystemDfContainerReport::ContainerID),
        ::CDY::utils::json_field("Created", &SystemDfContainerReport::Created),
        ::CDY::utils::json_field("Image", &SystemDfContainerReport::Image),
        ::CDY::utils::json_field("LocalVolumes", &SystemDfContainerReport::LocalVolumes),
        ::CDY::utils::json_field("Names", &SystemDfContainerReport::Names),
        ::CDY::utils::json_field("RWSize", &SystemDfContainerReport::RWSize),
        ::CDY::utils::json_field("Size", &SystemDfContainerReport::Size),
        ::CDY::utils::json_field("Status", &SystemDfContainerReport::Status)
    };
}

struct SystemDfImageReport {
    std::optional<std::int64_t> Containers;
    std::optional<std::string> Created;
    std::optional<std::string> ImageID;
    std::optional<std::string> Repository;
    std::optional<std::int64_t> SharedSize;
    std::optional<std::int64_t> Size;
    std::optional<std::string> Tag;
    std::optional<std::int64_t> UniqueSize;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SystemDfImageReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Containers", &SystemDfImageReport::Containers),
        ::CDY::utils::json_field("Created", &SystemDfImageReport::Created),
        ::CDY::utils::json_field("ImageID", &SystemDfImageReport::ImageID),
        ::CDY::utils::json_field("Repository", &SystemDfImageReport::Repository),
        ::CDY::utils::json_field("SharedSize", &SystemDfImageReport::SharedSize),
        ::CDY::utils::json_field("Size", &SystemDfImageReport::Size),
        ::CDY::utils::json_field("Tag", &SystemDfImageReport::Tag),
        ::CDY::utils::json_field("UniqueSize", &SystemDfImageReport::UniqueSize)
    };
}

struct SystemDfVolumeReport {
    std::optional<std::int64_t> Links;
    std::optional<std::int64_t> ReclaimableSize;
    std::optional<std::int64_t> Size;
    std::optional<std::string> VolumeName;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SystemDfVolumeReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Links", &SystemDfVolumeReport::Links),
        ::CDY::utils::json_field("ReclaimableSize", &SystemDfVolumeReport::ReclaimableSize),
        ::CDY::utils::json_field("Size", &SystemDfVolumeReport::Size),
        ::CDY::utils::json_field("VolumeName", &SystemDfVolumeReport::VolumeName)
    };
}

struct SystemDfReport {
    std::optional<std::vector<::CDY::container_api::types::podman::SystemDfContainerReport>> Containers;
    std::optional<std::vector<::CDY::container_api::types::podman::SystemDfImageReport>> Images;
    std::optional<std::int64_t> ImagesSize;
    std::optional<std::vector<::CDY::container_api::types::podman::SystemDfVolumeReport>> Volumes;
    std::optional<ErrorModel> error = std::nullopt;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SystemDfReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Containers", &SystemDfReport::Containers),
        ::CDY::utils::json_field("Images", &SystemDfReport::Images),
        ::CDY::utils::json_field("ImagesSize", &SystemDfReport::ImagesSize),
        ::CDY::utils::json_field("Volumes", &SystemDfReport::Volumes)
    };
}

struct SystemPruneReport {
    std::optional<std::vector<::CDY::container_api::types::podman::ReportsPruneReport>> ContainerPruneReports;
    std::optional<std::vector<::CDY::container_api::types::podman::ReportsPruneReport>> ImagePruneReports;
    std::optional<std::vector<::CDY::container_api::types::podman::NetworkPruneReport>> NetworkPruneReports;
    std::optional<std::vector<::CDY::container_api::types::podman::PodPruneReport>> PodPruneReport;
    std::optional<std::uint64_t> ReclaimedSpace;
    std::optional<std::vector<::CDY::container_api::types::podman::ReportsPruneReport>> VolumePruneReports;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SystemPruneReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ContainerPruneReports", &SystemPruneReport::ContainerPruneReports),
        ::CDY::utils::json_field("ImagePruneReports", &SystemPruneReport::ImagePruneReports),
        ::CDY::utils::json_field("NetworkPruneReports", &SystemPruneReport::NetworkPruneReports),
        ::CDY::utils::json_field("PodPruneReport", &SystemPruneReport::PodPruneReport),
        ::CDY::utils::json_field("ReclaimedSpace", &SystemPruneReport::ReclaimedSpace),
        ::CDY::utils::json_field("VolumePruneReports", &SystemPruneReport::VolumePruneReports)
    };
}

struct UpdateConfig {
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceReadBps;
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceReadIOps;
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceWriteBps;
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceWriteIOps;
    std::optional<std::uint16_t> BlkioWeight;
    std::optional<std::vector<::CDY::container_api::types::podman::WeightDevice>> BlkioWeightDevice;
    std::optional<std::string> CgroupParent;
    std::optional<std::int64_t> CpuCount;
    std::optional<std::int64_t> CpuPercent;
    std::optional<std::int64_t> CpuPeriod;
    std::optional<std::int64_t> CpuQuota;
    std::optional<std::int64_t> CpuRealtimePeriod;
    std::optional<std::int64_t> CpuRealtimeRuntime;
    std::optional<std::int64_t> CpuShares;
    std::optional<std::string> CpusetCpus;
    std::optional<std::string> CpusetMems;
    std::optional<std::vector<std::string>> DeviceCgroupRules;
    std::optional<std::vector<::CDY::container_api::types::podman::DeviceRequest>> DeviceRequests;
    std::optional<std::vector<::CDY::container_api::types::podman::DeviceMapping>> Devices;
    std::optional<std::uint64_t> IOMaximumBandwidth;
    std::optional<std::uint64_t> IOMaximumIOps;
    std::optional<std::int64_t> Memory;
    std::optional<std::int64_t> MemoryReservation;
    std::optional<std::int64_t> MemorySwap;
    std::optional<std::int64_t> MemorySwappiness;
    std::optional<std::int64_t> NanoCpus;
    std::optional<bool> OomKillDisable;
    std::optional<std::int64_t> PidsLimit;
    std::optional<::CDY::container_api::types::podman::RestartPolicy> RestartPolicy;
    std::optional<std::vector<::CDY::container_api::types::podman::Ulimit>> Ulimits;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<UpdateConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("BlkioDeviceReadBps", &UpdateConfig::BlkioDeviceReadBps),
        ::CDY::utils::json_field("BlkioDeviceReadIOps", &UpdateConfig::BlkioDeviceReadIOps),
        ::CDY::utils::json_field("BlkioDeviceWriteBps", &UpdateConfig::BlkioDeviceWriteBps),
        ::CDY::utils::json_field("BlkioDeviceWriteIOps", &UpdateConfig::BlkioDeviceWriteIOps),
        ::CDY::utils::json_field("BlkioWeight", &UpdateConfig::BlkioWeight),
        ::CDY::utils::json_field("BlkioWeightDevice", &UpdateConfig::BlkioWeightDevice),
        ::CDY::utils::json_field("CgroupParent", &UpdateConfig::CgroupParent),
        ::CDY::utils::json_field("CpuCount", &UpdateConfig::CpuCount),
        ::CDY::utils::json_field("CpuPercent", &UpdateConfig::CpuPercent),
        ::CDY::utils::json_field("CpuPeriod", &UpdateConfig::CpuPeriod),
        ::CDY::utils::json_field("CpuQuota", &UpdateConfig::CpuQuota),
        ::CDY::utils::json_field("CpuRealtimePeriod", &UpdateConfig::CpuRealtimePeriod),
        ::CDY::utils::json_field("CpuRealtimeRuntime", &UpdateConfig::CpuRealtimeRuntime),
        ::CDY::utils::json_field("CpuShares", &UpdateConfig::CpuShares),
        ::CDY::utils::json_field("CpusetCpus", &UpdateConfig::CpusetCpus),
        ::CDY::utils::json_field("CpusetMems", &UpdateConfig::CpusetMems),
        ::CDY::utils::json_field("DeviceCgroupRules", &UpdateConfig::DeviceCgroupRules),
        ::CDY::utils::json_field("DeviceRequests", &UpdateConfig::DeviceRequests),
        ::CDY::utils::json_field("Devices", &UpdateConfig::Devices),
        ::CDY::utils::json_field("IOMaximumBandwidth", &UpdateConfig::IOMaximumBandwidth),
        ::CDY::utils::json_field("IOMaximumIOps", &UpdateConfig::IOMaximumIOps),
        ::CDY::utils::json_field("Memory", &UpdateConfig::Memory),
        ::CDY::utils::json_field("MemoryReservation", &UpdateConfig::MemoryReservation),
        ::CDY::utils::json_field("MemorySwap", &UpdateConfig::MemorySwap),
        ::CDY::utils::json_field("MemorySwappiness", &UpdateConfig::MemorySwappiness),
        ::CDY::utils::json_field("NanoCpus", &UpdateConfig::NanoCpus),
        ::CDY::utils::json_field("OomKillDisable", &UpdateConfig::OomKillDisable),
        ::CDY::utils::json_field("PidsLimit", &UpdateConfig::PidsLimit),
        ::CDY::utils::json_field("RestartPolicy", &UpdateConfig::RestartPolicy),
        ::CDY::utils::json_field("Ulimits", &UpdateConfig::Ulimits)
    };
}

struct UpdateContainerDevicesLimits {
    std::optional<std::vector<::CDY::container_api::types::podman::LibpodWeightDevice>> BlkIOWeightDevice;
    std::optional<std::vector<::CDY::container_api::types::podman::LibpodThrottleDevice>> DeviceReadBPs;
    std::optional<std::vector<::CDY::container_api::types::podman::LibpodThrottleDevice>> DeviceReadIOPs;
    std::optional<std::vector<::CDY::container_api::types::podman::LibpodThrottleDevice>> DeviceWriteBPs;
    std::optional<std::vector<::CDY::container_api::types::podman::LibpodThrottleDevice>> DeviceWriteIOPs;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<UpdateContainerDevicesLimits>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("BlkIOWeightDevice", &UpdateContainerDevicesLimits::BlkIOWeightDevice),
        ::CDY::utils::json_field("DeviceReadBPs", &UpdateContainerDevicesLimits::DeviceReadBPs),
        ::CDY::utils::json_field("DeviceReadIOPs", &UpdateContainerDevicesLimits::DeviceReadIOPs),
        ::CDY::utils::json_field("DeviceWriteBPs", &UpdateContainerDevicesLimits::DeviceWriteBPs),
        ::CDY::utils::json_field("DeviceWriteIOPs", &UpdateContainerDevicesLimits::DeviceWriteIOPs)
    };
}

struct UpdateEntities {
    std::optional<std::vector<::CDY::container_api::types::podman::LibpodWeightDevice>> BlkIOWeightDevice;
    std::optional<std::vector<::CDY::container_api::types::podman::LibpodThrottleDevice>> DeviceReadBPs;
    std::optional<std::vector<::CDY::container_api::types::podman::LibpodThrottleDevice>> DeviceReadIOPs;
    std::optional<std::vector<::CDY::container_api::types::podman::LibpodThrottleDevice>> DeviceWriteBPs;
    std::optional<std::vector<::CDY::container_api::types::podman::LibpodThrottleDevice>> DeviceWriteIOPs;
    std::optional<std::vector<std::string>> Env;
    std::optional<std::vector<std::string>> UnsetEnv;
    std::optional<::CDY::container_api::types::podman::LinuxBlockIO> blockIO;
    std::optional<::CDY::container_api::types::podman::LinuxCPU> cpu;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxDeviceCgroup>> devices;
    std::optional<std::string> health_cmd;
    std::optional<std::string> health_interval;
    std::optional<std::string> health_log_destination;
    std::optional<std::uint64_t> health_max_log_count;
    std::optional<std::uint64_t> health_max_log_size;
    std::optional<std::string> health_on_failure;
    std::optional<std::uint64_t> health_retries;
    std::optional<std::string> health_start_period;
    std::optional<std::string> health_startup_cmd;
    std::optional<std::string> health_startup_interval;
    std::optional<std::uint64_t> health_startup_retries;
    std::optional<std::uint64_t> health_startup_success;
    std::optional<std::string> health_startup_timeout;
    std::optional<std::string> health_timeout;
    std::optional<std::vector<::CDY::container_api::types::podman::LinuxHugepageLimit>> hugepageLimits;
    std::optional<::CDY::container_api::types::podman::LinuxMemory> memory;
    std::optional<::CDY::container_api::types::podman::LinuxNetwork> network;
    std::optional<bool> no_healthcheck;
    std::optional<::CDY::container_api::types::podman::LinuxPids> pids;
    std::optional<std::vector<::CDY::container_api::types::podman::POSIXRlimit>> r_limits;
    std::optional<std::map<std::string, ::CDY::container_api::types::podman::LinuxRdma>> rdma;
    std::optional<std::map<std::string, std::string>> unified;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<UpdateEntities>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("BlkIOWeightDevice", &UpdateEntities::BlkIOWeightDevice),
        ::CDY::utils::json_field("DeviceReadBPs", &UpdateEntities::DeviceReadBPs),
        ::CDY::utils::json_field("DeviceReadIOPs", &UpdateEntities::DeviceReadIOPs),
        ::CDY::utils::json_field("DeviceWriteBPs", &UpdateEntities::DeviceWriteBPs),
        ::CDY::utils::json_field("DeviceWriteIOPs", &UpdateEntities::DeviceWriteIOPs),
        ::CDY::utils::json_field("Env", &UpdateEntities::Env),
        ::CDY::utils::json_field("UnsetEnv", &UpdateEntities::UnsetEnv),
        ::CDY::utils::json_field("blockIO", &UpdateEntities::blockIO),
        ::CDY::utils::json_field("cpu", &UpdateEntities::cpu),
        ::CDY::utils::json_field("devices", &UpdateEntities::devices),
        ::CDY::utils::json_field("health_cmd", &UpdateEntities::health_cmd),
        ::CDY::utils::json_field("health_interval", &UpdateEntities::health_interval),
        ::CDY::utils::json_field("health_log_destination", &UpdateEntities::health_log_destination),
        ::CDY::utils::json_field("health_max_log_count", &UpdateEntities::health_max_log_count),
        ::CDY::utils::json_field("health_max_log_size", &UpdateEntities::health_max_log_size),
        ::CDY::utils::json_field("health_on_failure", &UpdateEntities::health_on_failure),
        ::CDY::utils::json_field("health_retries", &UpdateEntities::health_retries),
        ::CDY::utils::json_field("health_start_period", &UpdateEntities::health_start_period),
        ::CDY::utils::json_field("health_startup_cmd", &UpdateEntities::health_startup_cmd),
        ::CDY::utils::json_field("health_startup_interval", &UpdateEntities::health_startup_interval),
        ::CDY::utils::json_field("health_startup_retries", &UpdateEntities::health_startup_retries),
        ::CDY::utils::json_field("health_startup_success", &UpdateEntities::health_startup_success),
        ::CDY::utils::json_field("health_startup_timeout", &UpdateEntities::health_startup_timeout),
        ::CDY::utils::json_field("health_timeout", &UpdateEntities::health_timeout),
        ::CDY::utils::json_field("hugepageLimits", &UpdateEntities::hugepageLimits),
        ::CDY::utils::json_field("memory", &UpdateEntities::memory),
        ::CDY::utils::json_field("network", &UpdateEntities::network),
        ::CDY::utils::json_field("no_healthcheck", &UpdateEntities::no_healthcheck),
        ::CDY::utils::json_field("pids", &UpdateEntities::pids),
        ::CDY::utils::json_field("r_limits", &UpdateEntities::r_limits),
        ::CDY::utils::json_field("rdma", &UpdateEntities::rdma),
        ::CDY::utils::json_field("unified", &UpdateEntities::unified)
    };
}

struct UpdateHealthCheckConfig {
    std::optional<std::string> health_cmd;
    std::optional<std::string> health_interval;
    std::optional<std::string> health_log_destination;
    std::optional<std::uint64_t> health_max_log_count;
    std::optional<std::uint64_t> health_max_log_size;
    std::optional<std::string> health_on_failure;
    std::optional<std::uint64_t> health_retries;
    std::optional<std::string> health_start_period;
    std::optional<std::string> health_startup_cmd;
    std::optional<std::string> health_startup_interval;
    std::optional<std::uint64_t> health_startup_retries;
    std::optional<std::uint64_t> health_startup_success;
    std::optional<std::string> health_startup_timeout;
    std::optional<std::string> health_timeout;
    std::optional<bool> no_healthcheck;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<UpdateHealthCheckConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("health_cmd", &UpdateHealthCheckConfig::health_cmd),
        ::CDY::utils::json_field("health_interval", &UpdateHealthCheckConfig::health_interval),
        ::CDY::utils::json_field("health_log_destination", &UpdateHealthCheckConfig::health_log_destination),
        ::CDY::utils::json_field("health_max_log_count", &UpdateHealthCheckConfig::health_max_log_count),
        ::CDY::utils::json_field("health_max_log_size", &UpdateHealthCheckConfig::health_max_log_size),
        ::CDY::utils::json_field("health_on_failure", &UpdateHealthCheckConfig::health_on_failure),
        ::CDY::utils::json_field("health_retries", &UpdateHealthCheckConfig::health_retries),
        ::CDY::utils::json_field("health_start_period", &UpdateHealthCheckConfig::health_start_period),
        ::CDY::utils::json_field("health_startup_cmd", &UpdateHealthCheckConfig::health_startup_cmd),
        ::CDY::utils::json_field("health_startup_interval", &UpdateHealthCheckConfig::health_startup_interval),
        ::CDY::utils::json_field("health_startup_retries", &UpdateHealthCheckConfig::health_startup_retries),
        ::CDY::utils::json_field("health_startup_success", &UpdateHealthCheckConfig::health_startup_success),
        ::CDY::utils::json_field("health_startup_timeout", &UpdateHealthCheckConfig::health_startup_timeout),
        ::CDY::utils::json_field("health_timeout", &UpdateHealthCheckConfig::health_timeout),
        ::CDY::utils::json_field("no_healthcheck", &UpdateHealthCheckConfig::no_healthcheck)
    };
}

struct VolumeConfigResponse {
    std::optional<bool> Anonymous;
    std::optional<std::string> CreatedAt;
    std::optional<std::string> Driver;
    std::optional<std::int64_t> GID;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::uint32_t> LockNumber;
    std::optional<std::uint64_t> MountCount;
    std::optional<std::string> Mountpoint;
    std::optional<std::string> Name;
    std::optional<bool> NeedsChown;
    std::optional<bool> NeedsCopyUp;
    std::optional<std::map<std::string, std::string>> Options;
    std::optional<std::string> Scope;
    // omitted: Status (free-form, error or recursive)
    std::optional<std::string> StorageID;
    std::optional<std::uint64_t> Timeout;
    std::optional<std::int64_t> UID;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<VolumeConfigResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Anonymous", &VolumeConfigResponse::Anonymous),
        ::CDY::utils::json_field("CreatedAt", &VolumeConfigResponse::CreatedAt),
        ::CDY::utils::json_field("Driver", &VolumeConfigResponse::Driver),
        ::CDY::utils::json_field("GID", &VolumeConfigResponse::GID),
        ::CDY::utils::json_field("Labels", &VolumeConfigResponse::Labels),
        ::CDY::utils::json_field("LockNumber", &VolumeConfigResponse::LockNumber),
        ::CDY::utils::json_field("MountCount", &VolumeConfigResponse::MountCount),
        ::CDY::utils::json_field("Mountpoint", &VolumeConfigResponse::Mountpoint),
        ::CDY::utils::json_field("Name", &VolumeConfigResponse::Name),
        ::CDY::utils::json_field("NeedsChown", &VolumeConfigResponse::NeedsChown),
        ::CDY::utils::json_field("NeedsCopyUp", &VolumeConfigResponse::NeedsCopyUp),
        ::CDY::utils::json_field("Options", &VolumeConfigResponse::Options),
        ::CDY::utils::json_field("Scope", &VolumeConfigResponse::Scope),
        ::CDY::utils::json_field("StorageID", &VolumeConfigResponse::StorageID),
        ::CDY::utils::json_field("Timeout", &VolumeConfigResponse::Timeout),
        ::CDY::utils::json_field("UID", &VolumeConfigResponse::UID)
    };
}

struct VolumeCreateOptions {
    std::optional<std::string> Driver;
    std::optional<std::int64_t> GID;
    std::optional<bool> IgnoreIfExists;
    std::optional<std::map<std::string, std::string>> Label;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Options;
    std::optional<std::int64_t> UID;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<VolumeCreateOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Driver", &VolumeCreateOptions::Driver),
        ::CDY::utils::json_field("GID", &VolumeCreateOptions::GID),
        ::CDY::utils::json_field("IgnoreIfExists", &VolumeCreateOptions::IgnoreIfExists),
        ::CDY::utils::json_field("Label", &VolumeCreateOptions::Label),
        ::CDY::utils::json_field("Labels", &VolumeCreateOptions::Labels),
        ::CDY::utils::json_field("Name", &VolumeCreateOptions::Name),
        ::CDY::utils::json_field("Options", &VolumeCreateOptions::Options),
        ::CDY::utils::json_field("UID", &VolumeCreateOptions::UID)
    };
}

struct cacheLibImage {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<cacheLibImage>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct containerUpdateRequest {
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceReadBps;
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceReadIOps;
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceWriteBps;
    std::optional<std::vector<::CDY::container_api::types::podman::ThrottleDevice>> BlkioDeviceWriteIOps;
    std::optional<std::uint16_t> BlkioWeight;
    std::optional<std::vector<::CDY::container_api::types::podman::WeightDevice>> BlkioWeightDevice;
    std::optional<std::string> CgroupParent;
    std::optional<std::int64_t> CpuCount;
    std::optional<std::int64_t> CpuPercent;
    std::optional<std::int64_t> CpuPeriod;
    std::optional<std::int64_t> CpuQuota;
    std::optional<std::int64_t> CpuRealtimePeriod;
    std::optional<std::int64_t> CpuRealtimeRuntime;
    std::optional<std::int64_t> CpuShares;
    std::optional<std::string> CpusetCpus;
    std::optional<std::string> CpusetMems;
    std::optional<std::vector<std::string>> DeviceCgroupRules;
    std::optional<std::vector<::CDY::container_api::types::podman::DeviceRequest>> DeviceRequests;
    std::optional<std::vector<::CDY::container_api::types::podman::DeviceMapping>> Devices;
    std::optional<std::uint64_t> IOMaximumBandwidth;
    std::optional<std::uint64_t> IOMaximumIOps;
    std::optional<std::int64_t> Memory;
    std::optional<std::int64_t> MemoryReservation;
    std::optional<std::int64_t> MemorySwap;
    std::optional<std::int64_t> MemorySwappiness;
    std::optional<std::int64_t> NanoCpus;
    std::optional<bool> OomKillDisable;
    std::optional<std::int64_t> PidsLimit;
    std::optional<::CDY::container_api::types::podman::RestartPolicy> RestartPolicy;
    std::optional<std::vector<::CDY::container_api::types::podman::Ulimit>> Ulimits;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<containerUpdateRequest>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("BlkioDeviceReadBps", &containerUpdateRequest::BlkioDeviceReadBps),
        ::CDY::utils::json_field("BlkioDeviceReadIOps", &containerUpdateRequest::BlkioDeviceReadIOps),
        ::CDY::utils::json_field("BlkioDeviceWriteBps", &containerUpdateRequest::BlkioDeviceWriteBps),
        ::CDY::utils::json_field("BlkioDeviceWriteIOps", &containerUpdateRequest::BlkioDeviceWriteIOps),
        ::CDY::utils::json_field("BlkioWeight", &containerUpdateRequest::BlkioWeight),
        ::CDY::utils::json_field("BlkioWeightDevice", &containerUpdateRequest::BlkioWeightDevice),
        ::CDY::utils::json_field("CgroupParent", &containerUpdateRequest::CgroupParent),
        ::CDY::utils::json_field("CpuCount", &containerUpdateRequest::CpuCount),
        ::CDY::utils::json_field("CpuPercent", &containerUpdateRequest::CpuPercent),
        ::CDY::utils::json_field("CpuPeriod", &containerUpdateRequest::CpuPeriod),
        ::CDY::utils::json_field("CpuQuota", &containerUpdateRequest::CpuQuota),
        ::CDY::utils::json_field("CpuRealtimePeriod", &containerUpdateRequest::CpuRealtimePeriod),
        ::CDY::utils::json_field("CpuRealtimeRuntime", &containerUpdateRequest::CpuRealtimeRuntime),
        ::CDY::utils::json_field("CpuShares", &containerUpdateRequest::CpuShares),
        ::CDY::utils::json_field("CpusetCpus", &containerUpdateRequest::CpusetCpus),
        ::CDY::utils::json_field("CpusetMems", &containerUpdateRequest::CpusetMems),
        ::CDY::utils::json_field("DeviceCgroupRules", &containerUpdateRequest::DeviceCgroupRules),
        ::CDY::utils::json_field("DeviceRequests", &containerUpdateRequest::DeviceRequests),
        ::CDY::utils::json_field("Devices", &containerUpdateRequest::Devices),
        ::CDY::utils::json_field("IOMaximumBandwidth", &containerUpdateRequest::IOMaximumBandwidth),
        ::CDY::utils::json_field("IOMaximumIOps", &containerUpdateRequest::IOMaximumIOps),
        ::CDY::utils::json_field("Memory", &containerUpdateRequest::Memory),
        ::CDY::utils::json_field("MemoryReservation", &containerUpdateRequest::MemoryReservation),
        ::CDY::utils::json_field("MemorySwap", &containerUpdateRequest::MemorySwap),
        ::CDY::utils::json_field("MemorySwappiness", &containerUpdateRequest::MemorySwappiness),
        ::CDY::utils::json_field("NanoCpus", &containerUpdateRequest::NanoCpus),
        ::CDY::utils::json_field("OomKillDisable", &containerUpdateRequest::OomKillDisable),
        ::CDY::utils::json_field("PidsLimit", &containerUpdateRequest::PidsLimit),
        ::CDY::utils::json_field("RestartPolicy", &containerUpdateRequest::RestartPolicy),
        ::CDY::utils::json_field("Ulimits", &containerUpdateRequest::Ulimits)
    };
}

struct networkCreateLibpod {
    std::optional<std::string> created;
    std::optional<bool> dns_enabled;
    std::optional<std::string> driver;
    std::optional<std::string> id;
    std::optional<bool> internal;
    std::optional<std::map<std::string, std::string>> ipam_options;
    std::optional<bool> ipv6_enabled;
    std::optional<std::map<std::string, std::string>> labels;
    std::optional<std::string> name;
    std::optional<std::vector<std::string>> network_dns_servers;
    std::optional<std::string> network_interface;
    std::optional<std::map<std::string, std::string>> options;
    std::optional<std::vector<::CDY::container_api::types::podman::Route>> routes;
    std::optional<std::vector<::CDY::container_api::types::podman::Subnet>> subnets;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<networkCreateLibpod>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("created", &networkCreateLibpod::created),
        ::CDY::utils::json_field("dns_enabled", &networkCreateLibpod::dns_enabled),
        ::CDY::utils::json_field("driver", &networkCreateLibpod::driver),
        ::CDY::utils::json_field("id", &networkCreateLibpod::id),
        ::CDY::utils::json_field("internal", &networkCreateLibpod::internal),
        ::CDY::utils::json_field("ipam_options", &networkCreateLibpod::ipam_options),
        ::CDY::utils::json_field("ipv6_enabled", &networkCreateLibpod::ipv6_enabled),
        ::CDY::utils::json_field("labels", &networkCreateLibpod::labels),
        ::CDY::utils::json_field("name", &networkCreateLibpod::name),
        ::CDY::utils::json_field("network_dns_servers", &networkCreateLibpod::network_dns_servers),
        ::CDY::utils::json_field("network_interface", &networkCreateLibpod::network_interface),
        ::CDY::utils::json_field("options", &networkCreateLibpod::options),
        ::CDY::utils::json_field("routes", &networkCreateLibpod::routes),
        ::CDY::utils::json_field("subnets", &networkCreateLibpod::subnets)
    };
}

struct volumeCreate {
    std::optional<std::string> Driver;
    std::optional<std::map<std::string, std::string>> DriverOpts;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<volumeCreate>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Driver", &volumeCreate::Driver),
        ::CDY::utils::json_field("DriverOpts", &volumeCreate::DriverOpts),
        ::CDY::utils::json_field("Labels", &volumeCreate::Labels),
        ::CDY::utils::json_field("Name", &volumeCreate::Name)
    };
}

struct ContainersStatsReport {
    // omitted: Error (free-form, error or recursive)
    std::optional<std::vector<::CDY::container_api::types::podman::ContainerStats>> Stats;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainersStatsReport>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Stats", &ContainersStatsReport::Stats)
    };
}

using SystemAuth_Request = ::CDY::container_api::types::podman::AuthConfig;

using SystemAuth_Response = ::CDY::container_api::types::podman::AuthReport;

struct ImageBuild_ResponseBody {
    std::optional<std::string> stream;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageBuild_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("stream", &ImageBuild_ResponseBody::stream)
    };
}

using ImageBuild_Response = ::CDY::container_api::types::podman::ImageBuild_ResponseBody;

using PutContainerArchive_Request = std::string;

struct ContainerExec_RequestBody {
    std::optional<bool> AttachStderr;
    std::optional<bool> AttachStdin;
    std::optional<bool> AttachStdout;
    std::optional<std::vector<std::string>> Cmd;
    std::optional<std::string> DetachKeys;
    std::optional<std::vector<std::string>> Env;
    std::optional<bool> Privileged;
    std::optional<bool> Tty;
    std::optional<std::string> User;
    std::optional<std::string> WorkingDir;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerExec_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AttachStderr", &ContainerExec_RequestBody::AttachStderr),
        ::CDY::utils::json_field("AttachStdin", &ContainerExec_RequestBody::AttachStdin),
        ::CDY::utils::json_field("AttachStdout", &ContainerExec_RequestBody::AttachStdout),
        ::CDY::utils::json_field("Cmd", &ContainerExec_RequestBody::Cmd),
        ::CDY::utils::json_field("DetachKeys", &ContainerExec_RequestBody::DetachKeys),
        ::CDY::utils::json_field("Env", &ContainerExec_RequestBody::Env),
        ::CDY::utils::json_field("Privileged", &ContainerExec_RequestBody::Privileged),
        ::CDY::utils::json_field("Tty", &ContainerExec_RequestBody::Tty),
        ::CDY::utils::json_field("User", &ContainerExec_RequestBody::User),
        ::CDY::utils::json_field("WorkingDir", &ContainerExec_RequestBody::WorkingDir)
    };
}

using ContainerExec_Request = ::CDY::container_api::types::podman::ContainerExec_RequestBody;

using ContainerInspect_Response = ::CDY::container_api::types::podman::InspectResponse;

struct ContainerResize_ResponseBody {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerResize_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

using ContainerResize_Response = ::CDY::container_api::types::podman::ContainerResize_ResponseBody;

struct ContainerStats_ResponseBody {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerStats_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

using ContainerStats_Response = ::CDY::container_api::types::podman::ContainerStats_ResponseBody;

using ContainerTop_Response = ::CDY::container_api::types::podman::ContainerTopOKBody;

using ContainerUpdate_Request = ::CDY::container_api::types::podman::containerUpdateRequest;

struct ContainerWait_ResponseBody_Error {
    std::optional<std::string> Message;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerWait_ResponseBody_Error>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Message", &ContainerWait_ResponseBody_Error::Message)
    };
}

struct ContainerWait_ResponseBody {
    std::optional<::CDY::container_api::types::podman::ContainerWait_ResponseBody_Error> Error;
    std::optional<std::int64_t> StatusCode;
    std::optional<ErrorModel> error = std::nullopt;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerWait_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Error", &ContainerWait_ResponseBody::Error),
        ::CDY::utils::json_field("StatusCode", &ContainerWait_ResponseBody::StatusCode)
    };
}

using ContainerWait_Response = ::CDY::container_api::types::podman::ContainerWait_ResponseBody;

using ContainerCreate_Request = ::CDY::container_api::types::podman::CreateContainerConfig;

using ContainerCreate_Response = ::CDY::container_api::types::podman::ContainerCreateResponse;

using ContainerList_Response = std::vector<::CDY::container_api::types::podman::Container>;

using ContainerPrune_Response = ::CDY::container_api::types::podman::ContainersPruneReport;

using DistributionInspect_Response = ::CDY::container_api::types::podman::DistributionInspect;

using ExecInspect_Response = ::CDY::container_api::types::podman::InspectExecSession;

struct ExecStart_RequestBody {
    std::optional<bool> Detach;
    std::optional<bool> Tty;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ExecStart_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Detach", &ExecStart_RequestBody::Detach),
        ::CDY::utils::json_field("Tty", &ExecStart_RequestBody::Tty)
    };
}

using ExecStart_Request = ::CDY::container_api::types::podman::ExecStart_RequestBody;

struct ImageDelete_ResponseBody_Item {
    std::optional<std::string> deleted;
    std::optional<std::vector<std::string>> untagged;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageDelete_ResponseBody_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("deleted", &ImageDelete_ResponseBody_Item::deleted),
        ::CDY::utils::json_field("untagged", &ImageDelete_ResponseBody_Item::untagged)
    };
}

using ImageDelete_Response = std::vector<::CDY::container_api::types::podman::ImageDelete_ResponseBody_Item>;

using ImageHistory_Response = std::vector<::CDY::container_api::types::podman::HistoryResponse>;

using ImageInspect_Response = ::CDY::container_api::types::podman::ImageInspect;

using ImageList_Response = std::vector<::CDY::container_api::types::podman::ImageSummary>;

using ImageLoad_Request = std::string;

struct ImagePrune_ResponseBody_Item {
    std::optional<std::string> deleted;
    std::optional<std::vector<std::string>> untagged;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImagePrune_ResponseBody_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("deleted", &ImagePrune_ResponseBody_Item::deleted),
        ::CDY::utils::json_field("untagged", &ImagePrune_ResponseBody_Item::untagged)
    };
}

using ImagePrune_Response = std::vector<::CDY::container_api::types::podman::ImagePrune_ResponseBody_Item>;

using ImageSearch_Response = std::vector<::CDY::container_api::types::podman::SearchResult>;

struct SystemPing_Headers {
    std::optional<ErrorModel> error = std::nullopt;
    std::string APIVersion;
    std::string BuildKit_Version;
    std::string CacheControl;
    std::string Libpod_API_Version;
    std::string Libpod_Buildah_Version;
    bool Docker_Experimental;
};

using SystemPing_Response = std::string;

using NetworkList_Response = std::vector<::CDY::container_api::types::podman::NetworkSummary>;

using NetworkInspect_Response = ::CDY::container_api::types::podman::Inspect;

using NetworkConnect_Request = ::CDY::container_api::types::podman::ConnectRequest;

using NetworkDisconnect_Request = ::CDY::container_api::types::podman::DisconnectRequest;

using NetworkCreate_Request = ::CDY::container_api::types::podman::CreateRequest;

struct NetworkCreate_ResponseBody {
    std::optional<std::string> Id;
    std::optional<std::string> Warning;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkCreate_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &NetworkCreate_ResponseBody::Id),
        ::CDY::utils::json_field("Warning", &NetworkCreate_ResponseBody::Warning)
    };
}

using NetworkCreate_Response = ::CDY::container_api::types::podman::NetworkCreate_ResponseBody;

struct NetworkPrune_ResponseBody {
    std::optional<std::vector<std::string>> NetworksDeleted;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkPrune_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("NetworksDeleted", &NetworkPrune_ResponseBody::NetworksDeleted)
    };
}

using NetworkPrune_Response = ::CDY::container_api::types::podman::NetworkPrune_ResponseBody;

using SecretList_Response = std::vector<::CDY::container_api::types::podman::SecretInfoReportCompat>;

using SecretInspect_Response = ::CDY::container_api::types::podman::SecretInfoReportCompat;

using SecretCreate_Request = ::CDY::container_api::types::podman::SecretCreate;

struct SecretCreate_ResponseBody {
    std::optional<std::string> ID;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SecretCreate_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &SecretCreate_ResponseBody::ID)
    };
}

using SecretCreate_Response = ::CDY::container_api::types::podman::SecretCreate_ResponseBody;

using SystemDataUsage_Response = ::CDY::container_api::types::podman::SystemDfReport;

using ArtifactDeleteLibpod_Response = ::CDY::container_api::types::podman::ArtifactRemoveReport;

using ArtifactInspectLibpod_Response = ::CDY::container_api::types::podman::ArtifactInspectReport;

using ArtifactPushLibpod_Response = ::CDY::container_api::types::podman::ArtifactPushReport;

using ArtifactAddLibpod_Response = ::CDY::container_api::types::podman::ArtifactAddReport;

using ArtifactListLibpod_Response = std::vector<::CDY::container_api::types::podman::ArtifactListReport>;

using ArtifactLocalLibpod_Response = ::CDY::container_api::types::podman::ArtifactAddReport;

using ArtifactPullLibpod_Response = ::CDY::container_api::types::podman::ArtifactPullReport;

using ArtifactDeleteAllLibpod_Response = ::CDY::container_api::types::podman::ArtifactRemoveReport;

using AutoupdateLibpod_Response = ::CDY::container_api::types::podman::LibpodAutoUpdateReports;

struct ImageBuildLibpod_ResponseBody {
    std::optional<std::string> stream;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageBuildLibpod_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("stream", &ImageBuildLibpod_ResponseBody::stream)
    };
}

using ImageBuildLibpod_Response = ::CDY::container_api::types::podman::ImageBuildLibpod_ResponseBody;

using ContainerDeleteLibpod_Response = std::vector<::CDY::container_api::types::podman::LibpodContainersRmReport>;

using PutContainerArchiveLibpod_Request = std::string;

struct ContainerExecLibpod_RequestBody {
    std::optional<bool> AttachStderr;
    std::optional<bool> AttachStdin;
    std::optional<bool> AttachStdout;
    std::optional<std::vector<std::string>> Cmd;
    std::optional<std::string> DetachKeys;
    std::optional<std::vector<std::string>> Env;
    std::optional<bool> Privileged;
    std::optional<bool> Tty;
    std::optional<std::string> User;
    std::optional<std::string> WorkingDir;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerExecLibpod_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AttachStderr", &ContainerExecLibpod_RequestBody::AttachStderr),
        ::CDY::utils::json_field("AttachStdin", &ContainerExecLibpod_RequestBody::AttachStdin),
        ::CDY::utils::json_field("AttachStdout", &ContainerExecLibpod_RequestBody::AttachStdout),
        ::CDY::utils::json_field("Cmd", &ContainerExecLibpod_RequestBody::Cmd),
        ::CDY::utils::json_field("DetachKeys", &ContainerExecLibpod_RequestBody::DetachKeys),
        ::CDY::utils::json_field("Env", &ContainerExecLibpod_RequestBody::Env),
        ::CDY::utils::json_field("Privileged", &ContainerExecLibpod_RequestBody::Privileged),
        ::CDY::utils::json_field("Tty", &ContainerExecLibpod_RequestBody::Tty),
        ::CDY::utils::json_field("User", &ContainerExecLibpod_RequestBody::User),
        ::CDY::utils::json_field("WorkingDir", &ContainerExecLibpod_RequestBody::WorkingDir)
    };
}

struct StartContainerResponse {
    static constexpr uint8_t container_started_mask = static_cast<uint8_t>(1u << 0);
    static constexpr uint8_t container_running_mask = static_cast<uint8_t>(1u << 1);

    std::optional<ErrorModel> error = std::nullopt;
    std::string container_name;
    uint8_t flags_bitmask = 0;

    [[nodiscard]] constexpr bool started() const noexcept {
        return (flags_bitmask & (container_started_mask | container_running_mask)) != 0;
    }
    [[nodiscard]] constexpr bool running() const noexcept {
        return (flags_bitmask & container_running_mask) != 0;
    }
};

using ContainerStart_Response = StartContainerResponse;

struct StopContainerResponse {
    static constexpr uint8_t container_stopped_mask = static_cast<uint8_t>(1u << 0);
    static constexpr uint8_t container_already_stopped_mask = static_cast<uint8_t>(1u << 1);

    std::optional<ErrorModel> error = std::nullopt;
    std::string container_name;
    uint8_t flags_bitmask = 0;

    [[nodiscard]] constexpr bool stopped() const noexcept {
        return (flags_bitmask & (container_stopped_mask | container_already_stopped_mask)) != 0;
    }
    [[nodiscard]] constexpr bool already_stopped() const noexcept {
        return (flags_bitmask & container_already_stopped_mask) != 0;
    }
};

using ContainerStop_Response = StopContainerResponse;

using ContainerExecLibpod_Request = ::CDY::container_api::types::podman::ContainerExecLibpod_RequestBody;

using ContainerHealthcheckLibpod_Response = ::CDY::container_api::types::podman::HealthCheckResults;

using ContainerInspectLibpod_Response = ::CDY::container_api::types::podman::InspectContainerData;

using ContainerMountLibpod_Response = std::string;

struct ContainerResizeLibpod_ResponseBody {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerResizeLibpod_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

using ContainerResizeLibpod_Response = ::CDY::container_api::types::podman::ContainerResizeLibpod_ResponseBody;

using ContainerTopLibpod_Response = ::CDY::container_api::types::podman::ContainerTopOKBody;

struct ContainerUpdateLibpod_Config {
    std::string restartPolicy = "";
    std::optional<int32_t> restartRetries = std::nullopt;
};

using ContainerUpdateLibpod_Request = ::CDY::container_api::types::podman::UpdateEntities;

struct ContainerUpdateLibpod_ResponseBody {
    std::optional<std::string> ID;
    std::optional<ErrorModel> error = std::nullopt;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerUpdateLibpod_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &ContainerUpdateLibpod_ResponseBody::ID)
    };
}

using ContainerUpdateLibpod_Response = ::CDY::container_api::types::podman::ContainerUpdateLibpod_ResponseBody;

struct ContainerWaitResponse {
    std::optional<ErrorModel> error = std::nullopt;
    std::optional<std::errc> error_parse = std::nullopt;
    int32_t StatusCode;
};

using ContainerWaitLibpod_Response = ContainerWaitResponse;

using ContainerCreateLibpod_Request = ::CDY::container_api::types::podman::SpecGenerator;

using ContainerCreateLibpod_Response = ::CDY::container_api::types::podman::ContainerCreateResponse;

using ContainerListLibpod_Response = std::vector<::CDY::container_api::types::podman::ListContainer>;

using ContainerPruneLibpod_Response = std::vector<::CDY::container_api::types::podman::ContainersPruneReportLibpod>;

using ContainerShowMountedLibpod_Response = std::map<std::string, std::string>;

using ContainersStatsAllLibpod_Response = ::CDY::container_api::types::podman::ContainersStatsReport;

struct ExecStartLibpod_RequestBody {
    std::optional<bool> Detach;
    std::optional<bool> Tty;
    std::optional<std::int64_t> h;
    std::optional<std::int64_t> w;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ExecStartLibpod_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Detach", &ExecStartLibpod_RequestBody::Detach),
        ::CDY::utils::json_field("Tty", &ExecStartLibpod_RequestBody::Tty),
        ::CDY::utils::json_field("h", &ExecStartLibpod_RequestBody::h),
        ::CDY::utils::json_field("w", &ExecStartLibpod_RequestBody::w)
    };
}

using ExecStartLibpod_Request = ::CDY::container_api::types::podman::ExecStartLibpod_RequestBody;

using GenerateSystemdLibpod_Response = std::map<std::string, std::string>;

using ImageDeleteLibpod_Response = ::CDY::container_api::types::podman::LibpodImagesRemoveReport;

using ImageHistoryLibpod_Response = std::vector<::CDY::container_api::types::podman::HistoryResponse>;

using ImageInspectLibpod_Response = ::CDY::container_api::types::podman::ImageData;

using ImageTreeLibpod_Response = ::CDY::container_api::types::podman::ImageTreeReport;

using ImageImportLibpod_Response = ::CDY::container_api::types::podman::ImageImportReport;

using ImageListLibpod_Response = std::vector<::CDY::container_api::types::podman::LibpodImageSummary>;

using ImageLoadLibpod_Request = std::string;

using ImageLoadLibpod_Response = ::CDY::container_api::types::podman::ImageLoadReport;

using ImagePruneLibpod_Response = std::vector<::CDY::container_api::types::podman::ReportsPruneReport>;

using ImagePullLibpod_Response = ::CDY::container_api::types::podman::LibpodImagesPullReport;

using ImageDeleteAllLibpod_Response = ::CDY::container_api::types::podman::LibpodImagesRemoveReport;

using ImageScpLibpod_Response = ::CDY::container_api::types::podman::ScpReport;

using ImageSearchLibpod_Response = std::vector<::CDY::container_api::types::podman::ImageSearchReport>;

using SystemInfoLibpod_Response = ::CDY::container_api::types::podman::LibpodInfo;

using KubeApplyLibpod_Request = std::string;

struct LocalBuildLibpod_ResponseBody {
    std::optional<std::string> stream;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<LocalBuildLibpod_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("stream", &LocalBuildLibpod_ResponseBody::stream)
    };
}

using LocalBuildLibpod_Response = ::CDY::container_api::types::podman::LocalBuildLibpod_ResponseBody;

using LocalImagesLibpod_Response = ::CDY::container_api::types::podman::ImageLoadReport;

using ManifestCreateLibpod_Request = ::CDY::container_api::types::podman::ManifestModifyOptions;

using ManifestCreateLibpod_Response = ::CDY::container_api::types::podman::IDResponse;

using ManifestModifyLibpod_Request = ::CDY::container_api::types::podman::ManifestModifyOptions;

using ManifestModifyLibpod_Response = ::CDY::container_api::types::podman::ManifestModifyReport;

using ManifestDeleteLibpod_Response = ::CDY::container_api::types::podman::LibpodImagesRemoveReport;

using ManifestAddLibpod_Request = ::CDY::container_api::types::podman::ManifestAddOptions;

using ManifestAddLibpod_Response = ::CDY::container_api::types::podman::IDResponse;

using ManifestInspectLibpod_Response = ::CDY::container_api::types::podman::Schema2ListPublic;

using ManifestPushV3Libpod_Response = ::CDY::container_api::types::podman::IDResponse;

using ManifestPushLibpod_Response = ::CDY::container_api::types::podman::IDResponse;

using NetworkDeleteLibpod_Response = std::vector<::CDY::container_api::types::podman::NetworkRmReport>;

using NetworkConnectLibpod_Request = ::CDY::container_api::types::podman::NetworkConnectOptions;

using NetworkDisconnectLibpod_Request = ::CDY::container_api::types::podman::DisconnectRequest;

using NetworkInspectLibpod_Response = ::CDY::container_api::types::podman::NetworkInspectReport;

using NetworkUpdateLibpod_Request = ::CDY::container_api::types::podman::NetworkUpdateOptions;

using NetworkCreateLibpod_Request = ::CDY::container_api::types::podman::networkCreateLibpod;

using NetworkCreateLibpod_Response = ::CDY::container_api::types::podman::Network;

using NetworkListLibpod_Response = std::vector<::CDY::container_api::types::podman::Network>;

using NetworkPruneLibpod_Response = std::vector<::CDY::container_api::types::podman::NetworkPruneReport>;

using PlayKubeLibpod_Request = std::string;

using PlayKubeLibpod_Response = ::CDY::container_api::types::podman::PlayKubeReport;

using PlayKubeDownLibpod_Response = ::CDY::container_api::types::podman::PlayKubeReport;

using PodDeleteLibpod_Response = ::CDY::container_api::types::podman::PodRmReport;

using PodInspectLibpod_Response = ::CDY::container_api::types::podman::InspectPodData;

using PodKillLibpod_Response = ::CDY::container_api::types::podman::PodKillReport;

using PodPauseLibpod_Response = ::CDY::container_api::types::podman::PodPauseReport;

using PodRestartLibpod_Response = ::CDY::container_api::types::podman::PodRestartReport;

using PodStartLibpod_Response = ::CDY::container_api::types::podman::PodStartReport;

using PodStopLibpod_Response = ::CDY::container_api::types::podman::PodStopReport;

using PodTopLibpod_Response = ::CDY::container_api::types::podman::PodTopOKBody;

using PodUnpauseLibpod_Response = ::CDY::container_api::types::podman::PodUnpauseReport;

using PodCreateLibpod_Request = ::CDY::container_api::types::podman::PodSpecGenerator;

using PodCreateLibpod_Response = ::CDY::container_api::types::podman::IDResponse;

using PodListLibpod_Response = std::vector<::CDY::container_api::types::podman::ListPodsReport>;

using PodPruneLibpod_Response = ::CDY::container_api::types::podman::PodPruneReport;

using PodStatsAllLibpod_Response = std::vector<::CDY::container_api::types::podman::PodStatsReport>;

struct QuadletInstallLibpod_ResponseBody {
    std::optional<std::map<std::string, std::string>> InstalledQuadlets;
    std::optional<std::map<std::string, std::string>> QuadletErrors;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<QuadletInstallLibpod_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("InstalledQuadlets", &QuadletInstallLibpod_ResponseBody::InstalledQuadlets),
        ::CDY::utils::json_field("QuadletErrors", &QuadletInstallLibpod_ResponseBody::QuadletErrors)
    };
}

using QuadletInstallLibpod_Response = ::CDY::container_api::types::podman::QuadletInstallLibpod_ResponseBody;

using QuadletDeleteAllLibpod_Response = ::CDY::container_api::types::podman::QuadletRemoveReport;

using QuadletDeleteLibpod_Response = ::CDY::container_api::types::podman::QuadletRemoveReport;

using QuadletFileLibpod_Response = std::string;

using QuadletListLibpod_Response = std::vector<::CDY::container_api::types::podman::ListQuadlet>;

using SecretInspectLibpod_Response = ::CDY::container_api::types::podman::SecretInfoReport;

using SecretCreateLibpod_Request = std::string;

struct SecretCreateLibpod_ResponseBody {
    std::optional<std::string> ID;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SecretCreateLibpod_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &SecretCreateLibpod_ResponseBody::ID)
    };
}

using SecretCreateLibpod_Response = ::CDY::container_api::types::podman::SecretCreateLibpod_ResponseBody;

using SecretListLibpod_Response = std::vector<::CDY::container_api::types::podman::SecretInfoReport>;

using SystemCheckLibpod_Response = ::CDY::container_api::types::podman::SystemCheckReport;

using SystemDataUsageLibpod_Response = ::CDY::container_api::types::podman::SystemDfReport;

using SystemPruneLibpod_Response = ::CDY::container_api::types::podman::SystemPruneReport;

using SystemVersionLibpod_Response = ::CDY::container_api::types::podman::SystemComponentVersion;

using VolumeInspectLibpod_Response = ::CDY::container_api::types::podman::VolumeConfigResponse;

using VolumeCreateLibpod_Request = ::CDY::container_api::types::podman::VolumeCreateOptions;

using VolumeCreateLibpod_Response = ::CDY::container_api::types::podman::VolumeConfigResponse;

using VolumeListLibpod_Response = std::vector<::CDY::container_api::types::podman::VolumeConfigResponse>;

using VolumePruneLibpod_Response = std::vector<::CDY::container_api::types::podman::ReportsPruneReport>;

using SystemVersion_Response = ::CDY::container_api::types::podman::SystemComponentVersion;

using VolumeList_Response = ::CDY::container_api::types::podman::ListResponse;

using VolumeInspect_Response = ::CDY::container_api::types::podman::Volume;

using VolumeCreate_Request = ::CDY::container_api::types::podman::volumeCreate;

using VolumeCreate_Response = ::CDY::container_api::types::podman::Volume;

using VolumePrune_Response = ::CDY::container_api::types::podman::PruneReport;

struct ImageExistsLibpod {
    std::string image_name;
    std::optional<ErrorModel> error = std::nullopt;
    bool exists{false};
};

using ImageExistLibpod_Response = ImageExistsLibpod;

struct ContainerExistsLibpod {
    std::string container_name;
    std::optional<ErrorModel> error = std::nullopt;
    bool exists{false};
};

using ContainerExistsLibpod_Response = ContainerExistsLibpod;

struct StopContainerConfig {
    int timeout{10};
    bool ignore{false};
};

struct RemoveContainerConfig {
    static constexpr uint8_t config_depend_mask = static_cast<uint8_t>(1 << 0);
    static constexpr uint8_t config_force_mask = static_cast<uint8_t>(1 << 1);
    static constexpr uint8_t config_ignore_mask = static_cast<uint8_t>(1 << 2);
    static constexpr uint8_t config_delete_volumes_mask = static_cast<uint8_t>(1 << 3);
    int timeout{10};
    uint8_t flags_bitmask = 0;

    inline void reset() noexcept {
        flags_bitmask = static_cast<uint8_t>(0);
    }
    inline RemoveContainerConfig& set_depend(bool enabled = true) noexcept {
        enabled ? flags_bitmask |= config_depend_mask
                : flags_bitmask &= static_cast<uint8_t>(~config_depend_mask);
        return *this;
    }

    inline RemoveContainerConfig& set_force(bool enabled = true) noexcept {
        enabled ? flags_bitmask |= config_force_mask
                : flags_bitmask &= static_cast<uint8_t>(~config_force_mask);
        return *this;
    }

    inline RemoveContainerConfig& set_ignore(bool enabled = true) noexcept {
        enabled ? flags_bitmask |= config_ignore_mask
                : flags_bitmask &= static_cast<uint8_t>(~config_ignore_mask);
        return *this;
    }

    inline RemoveContainerConfig& set_delete_volumes(bool enabled = true) noexcept {
        enabled ? flags_bitmask |= config_delete_volumes_mask
                : flags_bitmask &= static_cast<uint8_t>(~config_delete_volumes_mask);
        return *this;
    }
    inline RemoveContainerConfig& set_timeout(int timeout_spec = 10) noexcept {
        timeout = timeout_spec;
        return *this;
    }

    [[nodiscard]] inline bool has_depend() const noexcept {
        return (flags_bitmask & config_depend_mask) != 0;
    }

    [[nodiscard]] inline bool has_force() const noexcept {
        return (flags_bitmask & config_force_mask) != 0;
    }

    [[nodiscard]] inline bool has_ignore() const noexcept {
        return (flags_bitmask & config_ignore_mask) != 0;
    }

    [[nodiscard]] inline bool has_delete_volumes() const noexcept {
        return (flags_bitmask & config_delete_volumes_mask) != 0;
    }
    
};

struct ContainersKillReponse {
    std::optional<ErrorModel> error = std::nullopt;
    bool success{false};
};
using ContainerKillLibpod_Response = ContainersKillReponse;

struct WaitContainerConfig {
    static constexpr uint16_t condition_configured  = 1 << 0;
    static constexpr uint16_t condition_created     = 1 << 1;
    static constexpr uint16_t condition_exited      = 1 << 2;
    static constexpr uint16_t condition_healthy     = 1 << 3;
    static constexpr uint16_t condition_initialized = 1 << 4;
    static constexpr uint16_t condition_paused      = 1 << 5;
    static constexpr uint16_t condition_removing    = 1 << 6;
    static constexpr uint16_t condition_running     = 1 << 7;
    static constexpr uint16_t condition_stopped     = 1 << 8;
    static constexpr uint16_t condition_stopping    = 1 << 9;
    static constexpr uint16_t condition_unhealthy   = 1 << 10;

    zstring_view interval = "250ms";
    uint16_t flags_bitmask = 0;

private:
    inline WaitContainerConfig& set_flag(uint16_t flag, bool enabled) noexcept {
        if (enabled)
            flags_bitmask |= flag;
        else
            flags_bitmask &= static_cast<uint16_t>(~flag);

        return *this;
    }
    [[nodiscard]] inline bool has_flag(uint16_t flag) const noexcept {
        return (flags_bitmask & flag) != 0;
    }
public:
    inline WaitContainerConfig& set_configured(bool enabled = true) noexcept {
        return set_flag(condition_configured, enabled);
    }

    inline WaitContainerConfig& set_created(bool enabled = true) noexcept {
        return set_flag(condition_created, enabled);
    }

    inline WaitContainerConfig& set_exited(bool enabled = true) noexcept {
        return set_flag(condition_exited, enabled);
    }

    inline WaitContainerConfig& set_healthy(bool enabled = true) noexcept {
        return set_flag(condition_healthy, enabled);
    }

    inline WaitContainerConfig& set_initialized(bool enabled = true) noexcept {
        return set_flag(condition_initialized, enabled);
    }

    inline WaitContainerConfig& set_paused(bool enabled = true) noexcept {
        return set_flag(condition_paused, enabled);
    }

    inline WaitContainerConfig& set_removing(bool enabled = true) noexcept {
        return set_flag(condition_removing, enabled);
    }

    inline WaitContainerConfig& set_running(bool enabled = true) noexcept {
        return set_flag(condition_running, enabled);
    }

    inline WaitContainerConfig& set_stopped(bool enabled = true) noexcept {
        return set_flag(condition_stopped, enabled);
    }

    inline WaitContainerConfig& set_stopping(bool enabled = true) noexcept {
        return set_flag(condition_stopping, enabled);
    }

    inline WaitContainerConfig& set_unhealthy(bool enabled = true) noexcept {
        return set_flag(condition_unhealthy, enabled);
    }
    [[nodiscard]] inline bool configured() const noexcept {
        return has_flag(condition_configured);
    }

    [[nodiscard]] inline bool created() const noexcept {
        return has_flag(condition_created);
    }

    [[nodiscard]] inline bool exited() const noexcept {
        return has_flag(condition_exited);
    }

    [[nodiscard]] inline bool healthy() const noexcept {
        return has_flag(condition_healthy);
    }

    [[nodiscard]] inline bool initialized() const noexcept {
        return has_flag(condition_initialized);
    }

    [[nodiscard]] inline bool paused() const noexcept {
        return has_flag(condition_paused);
    }

    [[nodiscard]] inline bool removing() const noexcept {
        return has_flag(condition_removing);
    }

    [[nodiscard]] inline bool running() const noexcept {
        return has_flag(condition_running);
    }

    [[nodiscard]] inline bool stopped() const noexcept {
        return has_flag(condition_stopped);
    }

    [[nodiscard]] inline bool stopping() const noexcept {
        return has_flag(condition_stopping);
    }

    [[nodiscard]] inline bool unhealthy() const noexcept {
        return has_flag(condition_unhealthy);
    }
};

struct ImagesListConfig {
    zstring_view filters;
    bool all = false;
};

struct ImagesPullConfig {
    static constexpr uint8_t pull_config_quiet = static_cast<uint8_t>(1 << 0);
    static constexpr uint8_t pull_config_compatMode = static_cast<uint8_t>(1 << 1);
    static constexpr uint8_t pull_config_pullProgress = static_cast<uint8_t>(1 << 2);
    static constexpr uint8_t pull_config_tlsVerify = static_cast<uint8_t>(1 << 3);
    static constexpr uint8_t pull_config_allTags = static_cast<uint8_t>(1 << 4);
    zstring_view reference;
    zstring_view X_Registry_Auth;
    zstring_view Variant, Os, Arch;
    zstring_view policy;
    uint8_t flags_bitmask = 0;
    // Setters
    ImagesPullConfig& set_quiet(bool value = true) noexcept {
        flags_bitmask = (flags_bitmask & ~pull_config_quiet) | (value ? pull_config_quiet : 0);
        return *this;
    }

    ImagesPullConfig& set_compatMode(bool value = true) noexcept {
        flags_bitmask = (flags_bitmask & ~pull_config_compatMode) | (value ? pull_config_compatMode : 0);
        return *this;
    }

    ImagesPullConfig& set_pullProgress(bool value = true) noexcept {
        flags_bitmask = (flags_bitmask & ~pull_config_pullProgress) | (value ? pull_config_pullProgress : 0);
        return *this;
    }

    ImagesPullConfig& set_tlsVerify(bool value = true) noexcept {
        flags_bitmask = (flags_bitmask & ~pull_config_tlsVerify) | (value ? pull_config_tlsVerify : 0);
        return *this;
    }

    ImagesPullConfig& set_allTags(bool value = true) {
        flags_bitmask = (flags_bitmask & ~pull_config_allTags) | (value ? pull_config_allTags : 0);
        return *this;
    }

    // Getters
    bool quiet() const {
        return flags_bitmask & pull_config_quiet;
    }

    bool compatMode() const {
        return flags_bitmask & pull_config_compatMode;
    }

    bool pullProgress() const {
        return flags_bitmask & pull_config_pullProgress;
    }

    bool tlsVerify() const {
        return flags_bitmask & pull_config_tlsVerify;
    }

    bool allTags() const {
        return flags_bitmask & pull_config_allTags;
    }
};

struct ContainersAttachConfig {
    constexpr static uint8_t config_attach_stream = 1 << 0;
    constexpr static uint8_t config_attach_logs   = 1 << 1;
    constexpr static uint8_t config_attach_stdout = 1 << 2;
    constexpr static uint8_t config_attach_stderr = 1 << 3;
    constexpr static uint8_t config_attach_stdin  = 1 << 4;

    zstring_view detachKeys;
    uint8_t flags_bitmask = config_attach_stream;

    // Setters
    ContainersAttachConfig& set_stream(bool value = true) noexcept {
        flags_bitmask = (flags_bitmask & ~config_attach_stream) | (value ? config_attach_stream : 0);
        return *this;
    }

    ContainersAttachConfig& set_logs(bool value = true) noexcept {
        flags_bitmask = (flags_bitmask & ~config_attach_logs) | (value ? config_attach_logs : 0);
        return *this;
    }

    ContainersAttachConfig& set_stdout(bool value = true) noexcept {
        flags_bitmask = (flags_bitmask & ~config_attach_stdout) | (value ? config_attach_stdout : 0);
        return *this;
    }

    ContainersAttachConfig& set_stderr(bool value = true) noexcept {
        flags_bitmask = (flags_bitmask & ~config_attach_stderr) | (value ? config_attach_stderr : 0);
        return *this;
    }

    ContainersAttachConfig& set_stdin(bool value = true) noexcept {
        flags_bitmask = (flags_bitmask & ~config_attach_stdin) | (value ? config_attach_stdin : 0);
        return *this;
    }

    // Getters
    bool stream() const noexcept { return flags_bitmask & config_attach_stream; }
    bool logs() const noexcept { return flags_bitmask & config_attach_logs; }
    bool stdout() const noexcept { return flags_bitmask & config_attach_stdout; }
    bool stderr() const noexcept { return flags_bitmask & config_attach_stderr; }
    bool stdin() const noexcept { return flags_bitmask & config_attach_stdin; }
};

struct NetworksRemoveConfig {
    static constexpr uint8_t network_rm_config_force = static_cast<uint8_t>(1 << 0);
    static constexpr uint8_t network_rm_config_ignore = static_cast<uint8_t>(1 << 1);
    uint8_t flags_bitmask = 0;
    NetworksRemoveConfig& set_force(bool value = true) noexcept {
        flags_bitmask = (flags_bitmask & ~network_rm_config_force) | (value ? network_rm_config_force : 0);
        return *this;
    }
    NetworksRemoveConfig& set_ignore(bool value = true) noexcept {
        flags_bitmask = (flags_bitmask & ~network_rm_config_ignore) | (value ? network_rm_config_ignore : 0);
        return *this;
    }
    bool force() const noexcept { return flags_bitmask & network_rm_config_force; }
    bool ignore() const noexcept { return flags_bitmask & network_rm_config_ignore; }
};

} /* namespace CDY::container_api::types::podman */
