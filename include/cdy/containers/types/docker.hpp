#pragma once
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>
#include <cdy/wrappers/json/json.hpp>

namespace CDY::container_api::types::docker {

struct ImageHistoryResponseItem {
    std::optional<std::string> Id;
    std::optional<std::int64_t> Created;
    std::optional<std::string> CreatedBy;
    std::optional<std::vector<std::string>> Tags;
    std::optional<std::int64_t> Size;
    std::optional<std::string> Comment;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageHistoryResponseItem>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &ImageHistoryResponseItem::Id),
        ::CDY::utils::json_field("Created", &ImageHistoryResponseItem::Created),
        ::CDY::utils::json_field("CreatedBy", &ImageHistoryResponseItem::CreatedBy),
        ::CDY::utils::json_field("Tags", &ImageHistoryResponseItem::Tags),
        ::CDY::utils::json_field("Size", &ImageHistoryResponseItem::Size),
        ::CDY::utils::json_field("Comment", &ImageHistoryResponseItem::Comment)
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

struct MountPoint {
    std::optional<std::string> Type;
    std::optional<std::string> Name;
    std::optional<std::string> Source;
    std::optional<std::string> Destination;
    std::optional<std::string> Driver;
    std::optional<std::string> Mode;
    std::optional<bool> RW;
    std::optional<std::string> Propagation;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<MountPoint>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Type", &MountPoint::Type),
        ::CDY::utils::json_field("Name", &MountPoint::Name),
        ::CDY::utils::json_field("Source", &MountPoint::Source),
        ::CDY::utils::json_field("Destination", &MountPoint::Destination),
        ::CDY::utils::json_field("Driver", &MountPoint::Driver),
        ::CDY::utils::json_field("Mode", &MountPoint::Mode),
        ::CDY::utils::json_field("RW", &MountPoint::RW),
        ::CDY::utils::json_field("Propagation", &MountPoint::Propagation)
    };
}

struct DeviceMapping {
    std::optional<std::string> PathOnHost;
    std::optional<std::string> PathInContainer;
    std::optional<std::string> CgroupPermissions;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DeviceMapping>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("PathOnHost", &DeviceMapping::PathOnHost),
        ::CDY::utils::json_field("PathInContainer", &DeviceMapping::PathInContainer),
        ::CDY::utils::json_field("CgroupPermissions", &DeviceMapping::CgroupPermissions)
    };
}

struct DeviceRequest {
    std::optional<std::string> Driver;
    std::optional<std::int64_t> Count;
    std::optional<std::vector<std::string>> DeviceIDs;
    std::optional<std::vector<std::vector<std::string>>> Capabilities;
    std::optional<std::map<std::string, std::string>> Options;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DeviceRequest>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Driver", &DeviceRequest::Driver),
        ::CDY::utils::json_field("Count", &DeviceRequest::Count),
        ::CDY::utils::json_field("DeviceIDs", &DeviceRequest::DeviceIDs),
        ::CDY::utils::json_field("Capabilities", &DeviceRequest::Capabilities),
        ::CDY::utils::json_field("Options", &DeviceRequest::Options)
    };
}

struct ThrottleDevice {
    std::optional<std::string> Path;
    std::optional<std::int64_t> Rate;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ThrottleDevice>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Path", &ThrottleDevice::Path),
        ::CDY::utils::json_field("Rate", &ThrottleDevice::Rate)
    };
}

struct Mount_BindOptions {
    std::optional<std::string> Propagation;
    std::optional<bool> NonRecursive;
    std::optional<bool> CreateMountpoint;
    std::optional<bool> ReadOnlyNonRecursive;
    std::optional<bool> ReadOnlyForceRecursive;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Mount_BindOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Propagation", &Mount_BindOptions::Propagation),
        ::CDY::utils::json_field("NonRecursive", &Mount_BindOptions::NonRecursive),
        ::CDY::utils::json_field("CreateMountpoint", &Mount_BindOptions::CreateMountpoint),
        ::CDY::utils::json_field("ReadOnlyNonRecursive", &Mount_BindOptions::ReadOnlyNonRecursive),
        ::CDY::utils::json_field("ReadOnlyForceRecursive", &Mount_BindOptions::ReadOnlyForceRecursive)
    };
}

struct Mount_VolumeOptions_DriverConfig {
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Options;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Mount_VolumeOptions_DriverConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &Mount_VolumeOptions_DriverConfig::Name),
        ::CDY::utils::json_field("Options", &Mount_VolumeOptions_DriverConfig::Options)
    };
}

struct Mount_VolumeOptions {
    std::optional<bool> NoCopy;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<::CDY::container_api::types::docker::Mount_VolumeOptions_DriverConfig> DriverConfig;
    std::optional<std::string> Subpath;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Mount_VolumeOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("NoCopy", &Mount_VolumeOptions::NoCopy),
        ::CDY::utils::json_field("Labels", &Mount_VolumeOptions::Labels),
        ::CDY::utils::json_field("DriverConfig", &Mount_VolumeOptions::DriverConfig),
        ::CDY::utils::json_field("Subpath", &Mount_VolumeOptions::Subpath)
    };
}

struct Mount_ImageOptions {
    std::optional<std::string> Subpath;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Mount_ImageOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Subpath", &Mount_ImageOptions::Subpath)
    };
}

struct Mount_TmpfsOptions {
    std::optional<std::int64_t> SizeBytes;
    std::optional<std::int64_t> Mode;
    std::optional<std::vector<std::vector<std::string>>> Options;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Mount_TmpfsOptions>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("SizeBytes", &Mount_TmpfsOptions::SizeBytes),
        ::CDY::utils::json_field("Mode", &Mount_TmpfsOptions::Mode),
        ::CDY::utils::json_field("Options", &Mount_TmpfsOptions::Options)
    };
}

struct Mount {
    std::optional<std::string> Target;
    std::optional<std::string> Source;
    std::optional<std::string> Type;
    std::optional<bool> ReadOnly;
    std::optional<std::string> Consistency;
    std::optional<::CDY::container_api::types::docker::Mount_BindOptions> BindOptions;
    std::optional<::CDY::container_api::types::docker::Mount_VolumeOptions> VolumeOptions;
    std::optional<::CDY::container_api::types::docker::Mount_ImageOptions> ImageOptions;
    std::optional<::CDY::container_api::types::docker::Mount_TmpfsOptions> TmpfsOptions;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Mount>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Target", &Mount::Target),
        ::CDY::utils::json_field("Source", &Mount::Source),
        ::CDY::utils::json_field("Type", &Mount::Type),
        ::CDY::utils::json_field("ReadOnly", &Mount::ReadOnly),
        ::CDY::utils::json_field("Consistency", &Mount::Consistency),
        ::CDY::utils::json_field("BindOptions", &Mount::BindOptions),
        ::CDY::utils::json_field("VolumeOptions", &Mount::VolumeOptions),
        ::CDY::utils::json_field("ImageOptions", &Mount::ImageOptions),
        ::CDY::utils::json_field("TmpfsOptions", &Mount::TmpfsOptions)
    };
}

struct RestartPolicy {
    std::optional<std::string> Name;
    std::optional<std::int64_t> MaximumRetryCount;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<RestartPolicy>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &RestartPolicy::Name),
        ::CDY::utils::json_field("MaximumRetryCount", &RestartPolicy::MaximumRetryCount)
    };
}

struct Resources_BlkioWeightDevice_Item {
    std::optional<std::string> Path;
    std::optional<std::int64_t> Weight;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Resources_BlkioWeightDevice_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Path", &Resources_BlkioWeightDevice_Item::Path),
        ::CDY::utils::json_field("Weight", &Resources_BlkioWeightDevice_Item::Weight)
    };
}

struct Resources_Ulimits_Item {
    std::optional<std::string> Name;
    std::optional<std::int64_t> Soft;
    std::optional<std::int64_t> Hard;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Resources_Ulimits_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &Resources_Ulimits_Item::Name),
        ::CDY::utils::json_field("Soft", &Resources_Ulimits_Item::Soft),
        ::CDY::utils::json_field("Hard", &Resources_Ulimits_Item::Hard)
    };
}

struct Resources {
    std::optional<std::int64_t> CpuShares;
    std::optional<std::int64_t> Memory;
    std::optional<std::string> CgroupParent;
    std::optional<std::int64_t> BlkioWeight;
    std::optional<std::vector<::CDY::container_api::types::docker::Resources_BlkioWeightDevice_Item>> BlkioWeightDevice;
    std::optional<std::vector<::CDY::container_api::types::docker::ThrottleDevice>> BlkioDeviceReadBps;
    std::optional<std::vector<::CDY::container_api::types::docker::ThrottleDevice>> BlkioDeviceWriteBps;
    std::optional<std::vector<::CDY::container_api::types::docker::ThrottleDevice>> BlkioDeviceReadIOps;
    std::optional<std::vector<::CDY::container_api::types::docker::ThrottleDevice>> BlkioDeviceWriteIOps;
    std::optional<std::int64_t> CpuPeriod;
    std::optional<std::int64_t> CpuQuota;
    std::optional<std::int64_t> CpuRealtimePeriod;
    std::optional<std::int64_t> CpuRealtimeRuntime;
    std::optional<std::string> CpusetCpus;
    std::optional<std::string> CpusetMems;
    std::optional<std::vector<::CDY::container_api::types::docker::DeviceMapping>> Devices;
    std::optional<std::vector<std::string>> DeviceCgroupRules;
    std::optional<std::vector<::CDY::container_api::types::docker::DeviceRequest>> DeviceRequests;
    std::optional<std::int64_t> MemoryReservation;
    std::optional<std::int64_t> MemorySwap;
    std::optional<std::int64_t> MemorySwappiness;
    std::optional<std::int64_t> NanoCpus;
    std::optional<bool> OomKillDisable;
    std::optional<bool> Init;
    std::optional<std::int64_t> PidsLimit;
    std::optional<std::vector<::CDY::container_api::types::docker::Resources_Ulimits_Item>> Ulimits;
    std::optional<std::int64_t> CpuCount;
    std::optional<std::int64_t> CpuPercent;
    std::optional<std::int64_t> IOMaximumIOps;
    std::optional<std::int64_t> IOMaximumBandwidth;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Resources>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CpuShares", &Resources::CpuShares),
        ::CDY::utils::json_field("Memory", &Resources::Memory),
        ::CDY::utils::json_field("CgroupParent", &Resources::CgroupParent),
        ::CDY::utils::json_field("BlkioWeight", &Resources::BlkioWeight),
        ::CDY::utils::json_field("BlkioWeightDevice", &Resources::BlkioWeightDevice),
        ::CDY::utils::json_field("BlkioDeviceReadBps", &Resources::BlkioDeviceReadBps),
        ::CDY::utils::json_field("BlkioDeviceWriteBps", &Resources::BlkioDeviceWriteBps),
        ::CDY::utils::json_field("BlkioDeviceReadIOps", &Resources::BlkioDeviceReadIOps),
        ::CDY::utils::json_field("BlkioDeviceWriteIOps", &Resources::BlkioDeviceWriteIOps),
        ::CDY::utils::json_field("CpuPeriod", &Resources::CpuPeriod),
        ::CDY::utils::json_field("CpuQuota", &Resources::CpuQuota),
        ::CDY::utils::json_field("CpuRealtimePeriod", &Resources::CpuRealtimePeriod),
        ::CDY::utils::json_field("CpuRealtimeRuntime", &Resources::CpuRealtimeRuntime),
        ::CDY::utils::json_field("CpusetCpus", &Resources::CpusetCpus),
        ::CDY::utils::json_field("CpusetMems", &Resources::CpusetMems),
        ::CDY::utils::json_field("Devices", &Resources::Devices),
        ::CDY::utils::json_field("DeviceCgroupRules", &Resources::DeviceCgroupRules),
        ::CDY::utils::json_field("DeviceRequests", &Resources::DeviceRequests),
        ::CDY::utils::json_field("MemoryReservation", &Resources::MemoryReservation),
        ::CDY::utils::json_field("MemorySwap", &Resources::MemorySwap),
        ::CDY::utils::json_field("MemorySwappiness", &Resources::MemorySwappiness),
        ::CDY::utils::json_field("NanoCpus", &Resources::NanoCpus),
        ::CDY::utils::json_field("OomKillDisable", &Resources::OomKillDisable),
        ::CDY::utils::json_field("Init", &Resources::Init),
        ::CDY::utils::json_field("PidsLimit", &Resources::PidsLimit),
        ::CDY::utils::json_field("Ulimits", &Resources::Ulimits),
        ::CDY::utils::json_field("CpuCount", &Resources::CpuCount),
        ::CDY::utils::json_field("CpuPercent", &Resources::CpuPercent),
        ::CDY::utils::json_field("IOMaximumIOps", &Resources::IOMaximumIOps),
        ::CDY::utils::json_field("IOMaximumBandwidth", &Resources::IOMaximumBandwidth)
    };
}

struct Limit {
    std::optional<std::int64_t> NanoCPUs;
    std::optional<std::int64_t> MemoryBytes;
    std::optional<std::int64_t> Pids;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Limit>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("NanoCPUs", &Limit::NanoCPUs),
        ::CDY::utils::json_field("MemoryBytes", &Limit::MemoryBytes),
        ::CDY::utils::json_field("Pids", &Limit::Pids)
    };
}

struct GenericResources_Item_NamedResourceSpec {
    std::optional<std::string> Kind;
    std::optional<std::string> Value;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<GenericResources_Item_NamedResourceSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Kind", &GenericResources_Item_NamedResourceSpec::Kind),
        ::CDY::utils::json_field("Value", &GenericResources_Item_NamedResourceSpec::Value)
    };
}

struct GenericResources_Item_DiscreteResourceSpec {
    std::optional<std::string> Kind;
    std::optional<std::int64_t> Value;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<GenericResources_Item_DiscreteResourceSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Kind", &GenericResources_Item_DiscreteResourceSpec::Kind),
        ::CDY::utils::json_field("Value", &GenericResources_Item_DiscreteResourceSpec::Value)
    };
}

struct GenericResources_Item {
    std::optional<::CDY::container_api::types::docker::GenericResources_Item_NamedResourceSpec> NamedResourceSpec;
    std::optional<::CDY::container_api::types::docker::GenericResources_Item_DiscreteResourceSpec> DiscreteResourceSpec;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<GenericResources_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("NamedResourceSpec", &GenericResources_Item::NamedResourceSpec),
        ::CDY::utils::json_field("DiscreteResourceSpec", &GenericResources_Item::DiscreteResourceSpec)
    };
}

struct ResourceObject {
    std::optional<std::int64_t> NanoCPUs;
    std::optional<std::int64_t> MemoryBytes;
    std::optional<std::vector<::CDY::container_api::types::docker::GenericResources_Item>> GenericResources;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ResourceObject>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("NanoCPUs", &ResourceObject::NanoCPUs),
        ::CDY::utils::json_field("MemoryBytes", &ResourceObject::MemoryBytes),
        ::CDY::utils::json_field("GenericResources", &ResourceObject::GenericResources)
    };
}

struct HealthConfig {
    std::optional<std::vector<std::string>> Test;
    std::optional<std::int64_t> Interval;
    std::optional<std::int64_t> Timeout;
    std::optional<std::int64_t> Retries;
    std::optional<std::int64_t> StartPeriod;
    std::optional<std::int64_t> StartInterval;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<HealthConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Test", &HealthConfig::Test),
        ::CDY::utils::json_field("Interval", &HealthConfig::Interval),
        ::CDY::utils::json_field("Timeout", &HealthConfig::Timeout),
        ::CDY::utils::json_field("Retries", &HealthConfig::Retries),
        ::CDY::utils::json_field("StartPeriod", &HealthConfig::StartPeriod),
        ::CDY::utils::json_field("StartInterval", &HealthConfig::StartInterval)
    };
}

struct HealthcheckResult {
    std::optional<std::string> Start;
    std::optional<std::string> End;
    std::optional<std::int64_t> ExitCode;
    std::optional<std::string> Output;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<HealthcheckResult>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Start", &HealthcheckResult::Start),
        ::CDY::utils::json_field("End", &HealthcheckResult::End),
        ::CDY::utils::json_field("ExitCode", &HealthcheckResult::ExitCode),
        ::CDY::utils::json_field("Output", &HealthcheckResult::Output)
    };
}

struct Health {
    std::optional<std::string> Status;
    std::optional<std::int64_t> FailingStreak;
    std::optional<std::vector<::CDY::container_api::types::docker::HealthcheckResult>> Log;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Health>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Status", &Health::Status),
        ::CDY::utils::json_field("FailingStreak", &Health::FailingStreak),
        ::CDY::utils::json_field("Log", &Health::Log)
    };
}

struct HostConfig_BlkioWeightDevice_Item {
    std::optional<std::string> Path;
    std::optional<std::int64_t> Weight;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<HostConfig_BlkioWeightDevice_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Path", &HostConfig_BlkioWeightDevice_Item::Path),
        ::CDY::utils::json_field("Weight", &HostConfig_BlkioWeightDevice_Item::Weight)
    };
}

struct HostConfig_Ulimits_Item {
    std::optional<std::string> Name;
    std::optional<std::int64_t> Soft;
    std::optional<std::int64_t> Hard;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<HostConfig_Ulimits_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &HostConfig_Ulimits_Item::Name),
        ::CDY::utils::json_field("Soft", &HostConfig_Ulimits_Item::Soft),
        ::CDY::utils::json_field("Hard", &HostConfig_Ulimits_Item::Hard)
    };
}

struct HostConfig_LogConfig {
    std::optional<std::string> Type;
    std::optional<std::map<std::string, std::string>> Config;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<HostConfig_LogConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Type", &HostConfig_LogConfig::Type),
        ::CDY::utils::json_field("Config", &HostConfig_LogConfig::Config)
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

struct HostConfig {
    std::optional<std::int64_t> CpuShares;
    std::optional<std::int64_t> Memory;
    std::optional<std::string> CgroupParent;
    std::optional<std::int64_t> BlkioWeight;
    std::optional<std::vector<::CDY::container_api::types::docker::HostConfig_BlkioWeightDevice_Item>> BlkioWeightDevice;
    std::optional<std::vector<::CDY::container_api::types::docker::ThrottleDevice>> BlkioDeviceReadBps;
    std::optional<std::vector<::CDY::container_api::types::docker::ThrottleDevice>> BlkioDeviceWriteBps;
    std::optional<std::vector<::CDY::container_api::types::docker::ThrottleDevice>> BlkioDeviceReadIOps;
    std::optional<std::vector<::CDY::container_api::types::docker::ThrottleDevice>> BlkioDeviceWriteIOps;
    std::optional<std::int64_t> CpuPeriod;
    std::optional<std::int64_t> CpuQuota;
    std::optional<std::int64_t> CpuRealtimePeriod;
    std::optional<std::int64_t> CpuRealtimeRuntime;
    std::optional<std::string> CpusetCpus;
    std::optional<std::string> CpusetMems;
    std::optional<std::vector<::CDY::container_api::types::docker::DeviceMapping>> Devices;
    std::optional<std::vector<std::string>> DeviceCgroupRules;
    std::optional<std::vector<::CDY::container_api::types::docker::DeviceRequest>> DeviceRequests;
    std::optional<std::int64_t> MemoryReservation;
    std::optional<std::int64_t> MemorySwap;
    std::optional<std::int64_t> MemorySwappiness;
    std::optional<std::int64_t> NanoCpus;
    std::optional<bool> OomKillDisable;
    std::optional<bool> Init;
    std::optional<std::int64_t> PidsLimit;
    std::optional<std::vector<::CDY::container_api::types::docker::HostConfig_Ulimits_Item>> Ulimits;
    std::optional<std::int64_t> CpuCount;
    std::optional<std::int64_t> CpuPercent;
    std::optional<std::int64_t> IOMaximumIOps;
    std::optional<std::int64_t> IOMaximumBandwidth;
    std::optional<std::vector<std::string>> Binds;
    std::optional<std::string> ContainerIDFile;
    std::optional<::CDY::container_api::types::docker::HostConfig_LogConfig> LogConfig;
    std::optional<std::string> NetworkMode;
    std::optional<std::map<std::string, std::optional<std::vector<::CDY::container_api::types::docker::PortBinding>>>> PortBindings;
    std::optional<::CDY::container_api::types::docker::RestartPolicy> RestartPolicy;
    std::optional<bool> AutoRemove;
    std::optional<std::string> VolumeDriver;
    std::optional<std::vector<std::string>> VolumesFrom;
    std::optional<std::vector<::CDY::container_api::types::docker::Mount>> Mounts;
    std::optional<std::vector<std::int64_t>> ConsoleSize;
    std::optional<std::map<std::string, std::string>> Annotations;
    std::optional<std::vector<std::string>> CapAdd;
    std::optional<std::vector<std::string>> CapDrop;
    std::optional<std::string> CgroupnsMode;
    std::optional<std::vector<std::string>> Dns;
    std::optional<std::vector<std::string>> DnsOptions;
    std::optional<std::vector<std::string>> DnsSearch;
    std::optional<std::vector<std::string>> ExtraHosts;
    std::optional<std::vector<std::string>> GroupAdd;
    std::optional<std::string> IpcMode;
    std::optional<std::string> Cgroup;
    std::optional<std::vector<std::string>> Links;
    std::optional<std::int64_t> OomScoreAdj;
    std::optional<std::string> PidMode;
    std::optional<bool> Privileged;
    std::optional<bool> PublishAllPorts;
    std::optional<bool> ReadonlyRootfs;
    std::optional<std::vector<std::string>> SecurityOpt;
    std::optional<std::map<std::string, std::string>> StorageOpt;
    std::optional<std::map<std::string, std::string>> Tmpfs;
    std::optional<std::string> UTSMode;
    std::optional<std::string> UsernsMode;
    std::optional<std::int64_t> ShmSize;
    std::optional<std::map<std::string, std::string>> Sysctls;
    std::optional<std::string> Runtime;
    std::optional<std::uint32_t> Umask;
    std::optional<std::string> Isolation;
    std::optional<std::vector<std::string>> MaskedPaths;
    std::optional<std::vector<std::string>> ReadonlyPaths;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<HostConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CpuShares", &HostConfig::CpuShares),
        ::CDY::utils::json_field("Memory", &HostConfig::Memory),
        ::CDY::utils::json_field("CgroupParent", &HostConfig::CgroupParent),
        ::CDY::utils::json_field("BlkioWeight", &HostConfig::BlkioWeight),
        ::CDY::utils::json_field("BlkioWeightDevice", &HostConfig::BlkioWeightDevice),
        ::CDY::utils::json_field("BlkioDeviceReadBps", &HostConfig::BlkioDeviceReadBps),
        ::CDY::utils::json_field("BlkioDeviceWriteBps", &HostConfig::BlkioDeviceWriteBps),
        ::CDY::utils::json_field("BlkioDeviceReadIOps", &HostConfig::BlkioDeviceReadIOps),
        ::CDY::utils::json_field("BlkioDeviceWriteIOps", &HostConfig::BlkioDeviceWriteIOps),
        ::CDY::utils::json_field("CpuPeriod", &HostConfig::CpuPeriod),
        ::CDY::utils::json_field("CpuQuota", &HostConfig::CpuQuota),
        ::CDY::utils::json_field("CpuRealtimePeriod", &HostConfig::CpuRealtimePeriod),
        ::CDY::utils::json_field("CpuRealtimeRuntime", &HostConfig::CpuRealtimeRuntime),
        ::CDY::utils::json_field("CpusetCpus", &HostConfig::CpusetCpus),
        ::CDY::utils::json_field("CpusetMems", &HostConfig::CpusetMems),
        ::CDY::utils::json_field("Devices", &HostConfig::Devices),
        ::CDY::utils::json_field("DeviceCgroupRules", &HostConfig::DeviceCgroupRules),
        ::CDY::utils::json_field("DeviceRequests", &HostConfig::DeviceRequests),
        ::CDY::utils::json_field("MemoryReservation", &HostConfig::MemoryReservation),
        ::CDY::utils::json_field("MemorySwap", &HostConfig::MemorySwap),
        ::CDY::utils::json_field("MemorySwappiness", &HostConfig::MemorySwappiness),
        ::CDY::utils::json_field("NanoCpus", &HostConfig::NanoCpus),
        ::CDY::utils::json_field("OomKillDisable", &HostConfig::OomKillDisable),
        ::CDY::utils::json_field("Init", &HostConfig::Init),
        ::CDY::utils::json_field("PidsLimit", &HostConfig::PidsLimit),
        ::CDY::utils::json_field("Ulimits", &HostConfig::Ulimits),
        ::CDY::utils::json_field("CpuCount", &HostConfig::CpuCount),
        ::CDY::utils::json_field("CpuPercent", &HostConfig::CpuPercent),
        ::CDY::utils::json_field("IOMaximumIOps", &HostConfig::IOMaximumIOps),
        ::CDY::utils::json_field("IOMaximumBandwidth", &HostConfig::IOMaximumBandwidth),
        ::CDY::utils::json_field("Binds", &HostConfig::Binds),
        ::CDY::utils::json_field("ContainerIDFile", &HostConfig::ContainerIDFile),
        ::CDY::utils::json_field("LogConfig", &HostConfig::LogConfig),
        ::CDY::utils::json_field("NetworkMode", &HostConfig::NetworkMode),
        ::CDY::utils::json_field("PortBindings", &HostConfig::PortBindings),
        ::CDY::utils::json_field("RestartPolicy", &HostConfig::RestartPolicy),
        ::CDY::utils::json_field("AutoRemove", &HostConfig::AutoRemove),
        ::CDY::utils::json_field("VolumeDriver", &HostConfig::VolumeDriver),
        ::CDY::utils::json_field("VolumesFrom", &HostConfig::VolumesFrom),
        ::CDY::utils::json_field("Mounts", &HostConfig::Mounts),
        ::CDY::utils::json_field("ConsoleSize", &HostConfig::ConsoleSize),
        ::CDY::utils::json_field("Annotations", &HostConfig::Annotations),
        ::CDY::utils::json_field("CapAdd", &HostConfig::CapAdd),
        ::CDY::utils::json_field("CapDrop", &HostConfig::CapDrop),
        ::CDY::utils::json_field("CgroupnsMode", &HostConfig::CgroupnsMode),
        ::CDY::utils::json_field("Dns", &HostConfig::Dns),
        ::CDY::utils::json_field("DnsOptions", &HostConfig::DnsOptions),
        ::CDY::utils::json_field("DnsSearch", &HostConfig::DnsSearch),
        ::CDY::utils::json_field("ExtraHosts", &HostConfig::ExtraHosts),
        ::CDY::utils::json_field("GroupAdd", &HostConfig::GroupAdd),
        ::CDY::utils::json_field("IpcMode", &HostConfig::IpcMode),
        ::CDY::utils::json_field("Cgroup", &HostConfig::Cgroup),
        ::CDY::utils::json_field("Links", &HostConfig::Links),
        ::CDY::utils::json_field("OomScoreAdj", &HostConfig::OomScoreAdj),
        ::CDY::utils::json_field("PidMode", &HostConfig::PidMode),
        ::CDY::utils::json_field("Privileged", &HostConfig::Privileged),
        ::CDY::utils::json_field("PublishAllPorts", &HostConfig::PublishAllPorts),
        ::CDY::utils::json_field("ReadonlyRootfs", &HostConfig::ReadonlyRootfs),
        ::CDY::utils::json_field("SecurityOpt", &HostConfig::SecurityOpt),
        ::CDY::utils::json_field("StorageOpt", &HostConfig::StorageOpt),
        ::CDY::utils::json_field("Tmpfs", &HostConfig::Tmpfs),
        ::CDY::utils::json_field("UTSMode", &HostConfig::UTSMode),
        ::CDY::utils::json_field("UsernsMode", &HostConfig::UsernsMode),
        ::CDY::utils::json_field("ShmSize", &HostConfig::ShmSize),
        ::CDY::utils::json_field("Sysctls", &HostConfig::Sysctls),
        ::CDY::utils::json_field("Runtime", &HostConfig::Runtime),
        ::CDY::utils::json_field("Umask", &HostConfig::Umask),
        ::CDY::utils::json_field("Isolation", &HostConfig::Isolation),
        ::CDY::utils::json_field("MaskedPaths", &HostConfig::MaskedPaths),
        ::CDY::utils::json_field("ReadonlyPaths", &HostConfig::ReadonlyPaths)
    };
}

struct ContainerConfig_ExposedPorts_Value {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerConfig_ExposedPorts_Value>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct ContainerConfig_Volumes_Value {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerConfig_Volumes_Value>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct ContainerConfig {
    std::optional<std::string> Hostname;
    std::optional<std::string> Domainname;
    std::optional<std::string> User;
    std::optional<bool> AttachStdin;
    std::optional<bool> AttachStdout;
    std::optional<bool> AttachStderr;
    std::optional<std::map<std::string, ::CDY::container_api::types::docker::ContainerConfig_ExposedPorts_Value>> ExposedPorts;
    std::optional<bool> Tty;
    std::optional<bool> OpenStdin;
    std::optional<bool> StdinOnce;
    std::optional<std::vector<std::string>> Env;
    std::optional<std::vector<std::string>> Cmd;
    std::optional<::CDY::container_api::types::docker::HealthConfig> Healthcheck;
    std::optional<bool> ArgsEscaped;
    std::optional<std::string> Image;
    std::optional<std::map<std::string, ::CDY::container_api::types::docker::ContainerConfig_Volumes_Value>> Volumes;
    std::optional<std::string> WorkingDir;
    std::optional<std::vector<std::string>> Entrypoint;
    std::optional<bool> NetworkDisabled;
    std::optional<std::vector<std::string>> OnBuild;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> StopSignal;
    std::optional<std::int64_t> StopTimeout;
    std::optional<std::vector<std::string>> Shell;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Hostname", &ContainerConfig::Hostname),
        ::CDY::utils::json_field("Domainname", &ContainerConfig::Domainname),
        ::CDY::utils::json_field("User", &ContainerConfig::User),
        ::CDY::utils::json_field("AttachStdin", &ContainerConfig::AttachStdin),
        ::CDY::utils::json_field("AttachStdout", &ContainerConfig::AttachStdout),
        ::CDY::utils::json_field("AttachStderr", &ContainerConfig::AttachStderr),
        ::CDY::utils::json_field("ExposedPorts", &ContainerConfig::ExposedPorts),
        ::CDY::utils::json_field("Tty", &ContainerConfig::Tty),
        ::CDY::utils::json_field("OpenStdin", &ContainerConfig::OpenStdin),
        ::CDY::utils::json_field("StdinOnce", &ContainerConfig::StdinOnce),
        ::CDY::utils::json_field("Env", &ContainerConfig::Env),
        ::CDY::utils::json_field("Cmd", &ContainerConfig::Cmd),
        ::CDY::utils::json_field("Healthcheck", &ContainerConfig::Healthcheck),
        ::CDY::utils::json_field("ArgsEscaped", &ContainerConfig::ArgsEscaped),
        ::CDY::utils::json_field("Image", &ContainerConfig::Image),
        ::CDY::utils::json_field("Volumes", &ContainerConfig::Volumes),
        ::CDY::utils::json_field("WorkingDir", &ContainerConfig::WorkingDir),
        ::CDY::utils::json_field("Entrypoint", &ContainerConfig::Entrypoint),
        ::CDY::utils::json_field("NetworkDisabled", &ContainerConfig::NetworkDisabled),
        ::CDY::utils::json_field("OnBuild", &ContainerConfig::OnBuild),
        ::CDY::utils::json_field("Labels", &ContainerConfig::Labels),
        ::CDY::utils::json_field("StopSignal", &ContainerConfig::StopSignal),
        ::CDY::utils::json_field("StopTimeout", &ContainerConfig::StopTimeout),
        ::CDY::utils::json_field("Shell", &ContainerConfig::Shell)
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
    std::optional<std::string> User;
    std::optional<std::map<std::string, ::CDY::container_api::types::docker::ImageConfig_ExposedPorts_Value>> ExposedPorts;
    std::optional<std::vector<std::string>> Env;
    std::optional<std::vector<std::string>> Cmd;
    std::optional<::CDY::container_api::types::docker::HealthConfig> Healthcheck;
    std::optional<bool> ArgsEscaped;
    std::optional<std::map<std::string, ::CDY::container_api::types::docker::ImageConfig_Volumes_Value>> Volumes;
    std::optional<std::string> WorkingDir;
    std::optional<std::vector<std::string>> Entrypoint;
    std::optional<std::vector<std::string>> OnBuild;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> StopSignal;
    std::optional<std::vector<std::string>> Shell;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("User", &ImageConfig::User),
        ::CDY::utils::json_field("ExposedPorts", &ImageConfig::ExposedPorts),
        ::CDY::utils::json_field("Env", &ImageConfig::Env),
        ::CDY::utils::json_field("Cmd", &ImageConfig::Cmd),
        ::CDY::utils::json_field("Healthcheck", &ImageConfig::Healthcheck),
        ::CDY::utils::json_field("ArgsEscaped", &ImageConfig::ArgsEscaped),
        ::CDY::utils::json_field("Volumes", &ImageConfig::Volumes),
        ::CDY::utils::json_field("WorkingDir", &ImageConfig::WorkingDir),
        ::CDY::utils::json_field("Entrypoint", &ImageConfig::Entrypoint),
        ::CDY::utils::json_field("OnBuild", &ImageConfig::OnBuild),
        ::CDY::utils::json_field("Labels", &ImageConfig::Labels),
        ::CDY::utils::json_field("StopSignal", &ImageConfig::StopSignal),
        ::CDY::utils::json_field("Shell", &ImageConfig::Shell)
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
    std::optional<::CDY::container_api::types::docker::EndpointIPAMConfig> IPAMConfig;
    std::optional<std::vector<std::string>> Links;
    std::optional<std::string> MacAddress;
    std::optional<std::vector<std::string>> Aliases;
    std::optional<std::map<std::string, std::string>> DriverOpts;
    std::optional<std::int64_t> GwPriority;
    std::optional<std::string> NetworkID;
    std::optional<std::string> EndpointID;
    std::optional<std::string> Gateway;
    std::optional<std::string> IPAddress;
    std::optional<std::int64_t> IPPrefixLen;
    std::optional<std::string> IPv6Gateway;
    std::optional<std::string> GlobalIPv6Address;
    std::optional<std::int64_t> GlobalIPv6PrefixLen;
    std::optional<std::vector<std::string>> DNSNames;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<EndpointSettings>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("IPAMConfig", &EndpointSettings::IPAMConfig),
        ::CDY::utils::json_field("Links", &EndpointSettings::Links),
        ::CDY::utils::json_field("MacAddress", &EndpointSettings::MacAddress),
        ::CDY::utils::json_field("Aliases", &EndpointSettings::Aliases),
        ::CDY::utils::json_field("DriverOpts", &EndpointSettings::DriverOpts),
        ::CDY::utils::json_field("GwPriority", &EndpointSettings::GwPriority),
        ::CDY::utils::json_field("NetworkID", &EndpointSettings::NetworkID),
        ::CDY::utils::json_field("EndpointID", &EndpointSettings::EndpointID),
        ::CDY::utils::json_field("Gateway", &EndpointSettings::Gateway),
        ::CDY::utils::json_field("IPAddress", &EndpointSettings::IPAddress),
        ::CDY::utils::json_field("IPPrefixLen", &EndpointSettings::IPPrefixLen),
        ::CDY::utils::json_field("IPv6Gateway", &EndpointSettings::IPv6Gateway),
        ::CDY::utils::json_field("GlobalIPv6Address", &EndpointSettings::GlobalIPv6Address),
        ::CDY::utils::json_field("GlobalIPv6PrefixLen", &EndpointSettings::GlobalIPv6PrefixLen),
        ::CDY::utils::json_field("DNSNames", &EndpointSettings::DNSNames)
    };
}

struct NetworkingConfig {
    std::optional<std::map<std::string, ::CDY::container_api::types::docker::EndpointSettings>> EndpointsConfig;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkingConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("EndpointsConfig", &NetworkingConfig::EndpointsConfig)
    };
}

struct NetworkSettings {
    std::optional<std::string> SandboxID;
    std::optional<std::string> SandboxKey;
    std::optional<std::map<std::string, std::optional<std::vector<::CDY::container_api::types::docker::PortBinding>>>> Ports;
    std::optional<std::map<std::string, ::CDY::container_api::types::docker::EndpointSettings>> Networks;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkSettings>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("SandboxID", &NetworkSettings::SandboxID),
        ::CDY::utils::json_field("SandboxKey", &NetworkSettings::SandboxKey),
        ::CDY::utils::json_field("Ports", &NetworkSettings::Ports),
        ::CDY::utils::json_field("Networks", &NetworkSettings::Networks)
    };
}

struct Address {
    std::optional<std::string> Addr;
    std::optional<std::int64_t> PrefixLen;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Address>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Addr", &Address::Addr),
        ::CDY::utils::json_field("PrefixLen", &Address::PrefixLen)
    };
}

struct DriverData {
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Data;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DriverData>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &DriverData::Name),
        ::CDY::utils::json_field("Data", &DriverData::Data)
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
    std::optional<::CDY::container_api::types::docker::RootFSStorageSnapshot> Snapshot;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<RootFSStorage>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Snapshot", &RootFSStorage::Snapshot)
    };
}

struct Storage {
    std::optional<::CDY::container_api::types::docker::RootFSStorage> RootFS;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Storage>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("RootFS", &Storage::RootFS)
    };
}

struct FilesystemChange {
    std::optional<std::string> Path;
    std::optional<std::uint8_t> Kind;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<FilesystemChange>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Path", &FilesystemChange::Path),
        ::CDY::utils::json_field("Kind", &FilesystemChange::Kind)
    };
}

struct OCIPlatform {
    std::optional<std::string> architecture;
    std::optional<std::string> os;
    std::optional<std::string> os_version;
    std::optional<std::vector<std::string>> os_features;
    std::optional<std::string> variant;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<OCIPlatform>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("architecture", &OCIPlatform::architecture),
        ::CDY::utils::json_field("os", &OCIPlatform::os),
        ::CDY::utils::json_field("os.version", &OCIPlatform::os_version),
        ::CDY::utils::json_field("os.features", &OCIPlatform::os_features),
        ::CDY::utils::json_field("variant", &OCIPlatform::variant)
    };
}

struct OCIDescriptor {
    std::optional<std::string> mediaType;
    std::optional<std::string> digest;
    std::optional<std::int64_t> size;
    std::optional<std::vector<std::string>> urls;
    std::optional<std::map<std::string, std::string>> annotations;
    std::optional<std::string> data;
    std::optional<::CDY::container_api::types::docker::OCIPlatform> platform;
    std::optional<std::string> artifactType;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<OCIDescriptor>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("mediaType", &OCIDescriptor::mediaType),
        ::CDY::utils::json_field("digest", &OCIDescriptor::digest),
        ::CDY::utils::json_field("size", &OCIDescriptor::size),
        ::CDY::utils::json_field("urls", &OCIDescriptor::urls),
        ::CDY::utils::json_field("annotations", &OCIDescriptor::annotations),
        ::CDY::utils::json_field("data", &OCIDescriptor::data),
        ::CDY::utils::json_field("platform", &OCIDescriptor::platform),
        ::CDY::utils::json_field("artifactType", &OCIDescriptor::artifactType)
    };
}

struct ImageManifestSummary_Size {
    std::optional<std::int64_t> Total;
    std::optional<std::int64_t> Content;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageManifestSummary_Size>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Total", &ImageManifestSummary_Size::Total),
        ::CDY::utils::json_field("Content", &ImageManifestSummary_Size::Content)
    };
}

struct SignatureTimestamp {
    std::optional<std::string> Type;
    std::optional<std::string> URI;
    std::optional<std::string> Timestamp;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SignatureTimestamp>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Type", &SignatureTimestamp::Type),
        ::CDY::utils::json_field("URI", &SignatureTimestamp::URI),
        ::CDY::utils::json_field("Timestamp", &SignatureTimestamp::Timestamp)
    };
}

struct SignerIdentity {
    std::optional<std::string> CertificateIssuer;
    std::optional<std::string> SubjectAlternativeName;
    std::optional<std::string> Issuer;
    std::optional<std::string> BuildSignerURI;
    std::optional<std::string> BuildSignerDigest;
    std::optional<std::string> RunnerEnvironment;
    std::optional<std::string> SourceRepositoryURI;
    std::optional<std::string> SourceRepositoryDigest;
    std::optional<std::string> SourceRepositoryRef;
    std::optional<std::string> SourceRepositoryIdentifier;
    std::optional<std::string> SourceRepositoryOwnerURI;
    std::optional<std::string> SourceRepositoryOwnerIdentifier;
    std::optional<std::string> BuildConfigURI;
    std::optional<std::string> BuildConfigDigest;
    std::optional<std::string> BuildTrigger;
    std::optional<std::string> RunInvocationURI;
    std::optional<std::string> SourceRepositoryVisibilityAtSigning;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SignerIdentity>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CertificateIssuer", &SignerIdentity::CertificateIssuer),
        ::CDY::utils::json_field("SubjectAlternativeName", &SignerIdentity::SubjectAlternativeName),
        ::CDY::utils::json_field("Issuer", &SignerIdentity::Issuer),
        ::CDY::utils::json_field("BuildSignerURI", &SignerIdentity::BuildSignerURI),
        ::CDY::utils::json_field("BuildSignerDigest", &SignerIdentity::BuildSignerDigest),
        ::CDY::utils::json_field("RunnerEnvironment", &SignerIdentity::RunnerEnvironment),
        ::CDY::utils::json_field("SourceRepositoryURI", &SignerIdentity::SourceRepositoryURI),
        ::CDY::utils::json_field("SourceRepositoryDigest", &SignerIdentity::SourceRepositoryDigest),
        ::CDY::utils::json_field("SourceRepositoryRef", &SignerIdentity::SourceRepositoryRef),
        ::CDY::utils::json_field("SourceRepositoryIdentifier", &SignerIdentity::SourceRepositoryIdentifier),
        ::CDY::utils::json_field("SourceRepositoryOwnerURI", &SignerIdentity::SourceRepositoryOwnerURI),
        ::CDY::utils::json_field("SourceRepositoryOwnerIdentifier", &SignerIdentity::SourceRepositoryOwnerIdentifier),
        ::CDY::utils::json_field("BuildConfigURI", &SignerIdentity::BuildConfigURI),
        ::CDY::utils::json_field("BuildConfigDigest", &SignerIdentity::BuildConfigDigest),
        ::CDY::utils::json_field("BuildTrigger", &SignerIdentity::BuildTrigger),
        ::CDY::utils::json_field("RunInvocationURI", &SignerIdentity::RunInvocationURI),
        ::CDY::utils::json_field("SourceRepositoryVisibilityAtSigning", &SignerIdentity::SourceRepositoryVisibilityAtSigning)
    };
}

struct SignatureIdentity {
    std::optional<std::string> Name;
    std::optional<std::vector<::CDY::container_api::types::docker::SignatureTimestamp>> Timestamps;
    std::optional<std::string> KnownSigner;
    std::optional<std::string> DockerReference;
    std::optional<::CDY::container_api::types::docker::SignerIdentity> Signer;
    std::optional<std::string> SignatureType;
    std::optional<std::string> Error;
    std::optional<std::vector<std::string>> Warnings;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SignatureIdentity>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &SignatureIdentity::Name),
        ::CDY::utils::json_field("Timestamps", &SignatureIdentity::Timestamps),
        ::CDY::utils::json_field("KnownSigner", &SignatureIdentity::KnownSigner),
        ::CDY::utils::json_field("DockerReference", &SignatureIdentity::DockerReference),
        ::CDY::utils::json_field("Signer", &SignatureIdentity::Signer),
        ::CDY::utils::json_field("SignatureType", &SignatureIdentity::SignatureType),
        ::CDY::utils::json_field("Error", &SignatureIdentity::Error),
        ::CDY::utils::json_field("Warnings", &SignatureIdentity::Warnings)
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

struct BuildIdentity {
    std::optional<std::string> Ref;
    std::optional<std::string> CreatedAt;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<BuildIdentity>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Ref", &BuildIdentity::Ref),
        ::CDY::utils::json_field("CreatedAt", &BuildIdentity::CreatedAt)
    };
}

struct Identity {
    std::optional<std::vector<::CDY::container_api::types::docker::SignatureIdentity>> Signature;
    std::optional<std::vector<::CDY::container_api::types::docker::PullIdentity>> Pull;
    std::optional<std::vector<::CDY::container_api::types::docker::BuildIdentity>> Build;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Identity>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Signature", &Identity::Signature),
        ::CDY::utils::json_field("Pull", &Identity::Pull),
        ::CDY::utils::json_field("Build", &Identity::Build)
    };
}

struct ImageManifestSummary_ImageData_Size {
    std::optional<std::int64_t> Unpacked;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageManifestSummary_ImageData_Size>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Unpacked", &ImageManifestSummary_ImageData_Size::Unpacked)
    };
}

struct ImageManifestSummary_ImageData {
    std::optional<::CDY::container_api::types::docker::OCIPlatform> Platform;
    std::optional<::CDY::container_api::types::docker::Identity> Identity;
    std::optional<std::vector<std::string>> Containers;
    std::optional<::CDY::container_api::types::docker::ImageManifestSummary_ImageData_Size> Size;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageManifestSummary_ImageData>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Platform", &ImageManifestSummary_ImageData::Platform),
        ::CDY::utils::json_field("Identity", &ImageManifestSummary_ImageData::Identity),
        ::CDY::utils::json_field("Containers", &ImageManifestSummary_ImageData::Containers),
        ::CDY::utils::json_field("Size", &ImageManifestSummary_ImageData::Size)
    };
}

struct ImageManifestSummary_AttestationData {
    std::optional<std::string> For;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageManifestSummary_AttestationData>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("For", &ImageManifestSummary_AttestationData::For)
    };
}

struct ImageManifestSummary {
    std::optional<std::string> ID;
    std::optional<::CDY::container_api::types::docker::OCIDescriptor> Descriptor;
    std::optional<bool> Available;
    std::optional<::CDY::container_api::types::docker::ImageManifestSummary_Size> Size;
    std::optional<std::string> Kind;
    std::optional<::CDY::container_api::types::docker::ImageManifestSummary_ImageData> ImageData;
    std::optional<::CDY::container_api::types::docker::ImageManifestSummary_AttestationData> AttestationData;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageManifestSummary>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &ImageManifestSummary::ID),
        ::CDY::utils::json_field("Descriptor", &ImageManifestSummary::Descriptor),
        ::CDY::utils::json_field("Available", &ImageManifestSummary::Available),
        ::CDY::utils::json_field("Size", &ImageManifestSummary::Size),
        ::CDY::utils::json_field("Kind", &ImageManifestSummary::Kind),
        ::CDY::utils::json_field("ImageData", &ImageManifestSummary::ImageData),
        ::CDY::utils::json_field("AttestationData", &ImageManifestSummary::AttestationData)
    };
}

struct ImageInspect_RootFS {
    std::optional<std::string> Type;
    std::optional<std::vector<std::string>> Layers;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageInspect_RootFS>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Type", &ImageInspect_RootFS::Type),
        ::CDY::utils::json_field("Layers", &ImageInspect_RootFS::Layers)
    };
}

struct ImageInspect_Metadata {
    std::optional<std::string> LastTagTime;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageInspect_Metadata>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("LastTagTime", &ImageInspect_Metadata::LastTagTime)
    };
}

struct ImageInspect {
    std::optional<std::string> Id;
    std::optional<::CDY::container_api::types::docker::OCIDescriptor> Descriptor;
    std::optional<std::vector<::CDY::container_api::types::docker::ImageManifestSummary>> Manifests;
    std::optional<::CDY::container_api::types::docker::Identity> Identity;
    std::optional<std::vector<std::string>> RepoTags;
    std::optional<std::vector<std::string>> RepoDigests;
    std::optional<std::string> Comment;
    std::optional<std::string> Created;
    std::optional<std::string> Author;
    std::optional<::CDY::container_api::types::docker::ImageConfig> Config;
    std::optional<std::string> Architecture;
    std::optional<std::string> Variant;
    std::optional<std::string> Os;
    std::optional<std::string> OsVersion;
    std::optional<std::int64_t> Size;
    std::optional<::CDY::container_api::types::docker::DriverData> GraphDriver;
    std::optional<::CDY::container_api::types::docker::ImageInspect_RootFS> RootFS;
    std::optional<::CDY::container_api::types::docker::ImageInspect_Metadata> Metadata;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageInspect>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &ImageInspect::Id),
        ::CDY::utils::json_field("Descriptor", &ImageInspect::Descriptor),
        ::CDY::utils::json_field("Manifests", &ImageInspect::Manifests),
        ::CDY::utils::json_field("Identity", &ImageInspect::Identity),
        ::CDY::utils::json_field("RepoTags", &ImageInspect::RepoTags),
        ::CDY::utils::json_field("RepoDigests", &ImageInspect::RepoDigests),
        ::CDY::utils::json_field("Comment", &ImageInspect::Comment),
        ::CDY::utils::json_field("Created", &ImageInspect::Created),
        ::CDY::utils::json_field("Author", &ImageInspect::Author),
        ::CDY::utils::json_field("Config", &ImageInspect::Config),
        ::CDY::utils::json_field("Architecture", &ImageInspect::Architecture),
        ::CDY::utils::json_field("Variant", &ImageInspect::Variant),
        ::CDY::utils::json_field("Os", &ImageInspect::Os),
        ::CDY::utils::json_field("OsVersion", &ImageInspect::OsVersion),
        ::CDY::utils::json_field("Size", &ImageInspect::Size),
        ::CDY::utils::json_field("GraphDriver", &ImageInspect::GraphDriver),
        ::CDY::utils::json_field("RootFS", &ImageInspect::RootFS),
        ::CDY::utils::json_field("Metadata", &ImageInspect::Metadata)
    };
}

struct ImageSummary {
    std::optional<std::string> Id;
    std::optional<std::string> ParentId;
    std::optional<std::vector<std::string>> RepoTags;
    std::optional<std::vector<std::string>> RepoDigests;
    std::optional<std::int64_t> Created;
    std::optional<std::int64_t> Size;
    std::optional<std::int64_t> SharedSize;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::int64_t> Containers;
    std::optional<std::vector<::CDY::container_api::types::docker::ImageManifestSummary>> Manifests;
    std::optional<::CDY::container_api::types::docker::OCIDescriptor> Descriptor;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageSummary>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &ImageSummary::Id),
        ::CDY::utils::json_field("ParentId", &ImageSummary::ParentId),
        ::CDY::utils::json_field("RepoTags", &ImageSummary::RepoTags),
        ::CDY::utils::json_field("RepoDigests", &ImageSummary::RepoDigests),
        ::CDY::utils::json_field("Created", &ImageSummary::Created),
        ::CDY::utils::json_field("Size", &ImageSummary::Size),
        ::CDY::utils::json_field("SharedSize", &ImageSummary::SharedSize),
        ::CDY::utils::json_field("Labels", &ImageSummary::Labels),
        ::CDY::utils::json_field("Containers", &ImageSummary::Containers),
        ::CDY::utils::json_field("Manifests", &ImageSummary::Manifests),
        ::CDY::utils::json_field("Descriptor", &ImageSummary::Descriptor)
    };
}

struct ImagesDiskUsage {
    std::optional<std::int64_t> ActiveCount;
    std::optional<std::int64_t> TotalCount;
    std::optional<std::int64_t> Reclaimable;
    std::optional<std::int64_t> TotalSize;
    std::optional<std::vector<::CDY::container_api::types::docker::ImageSummary>> Items;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImagesDiskUsage>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ActiveCount", &ImagesDiskUsage::ActiveCount),
        ::CDY::utils::json_field("TotalCount", &ImagesDiskUsage::TotalCount),
        ::CDY::utils::json_field("Reclaimable", &ImagesDiskUsage::Reclaimable),
        ::CDY::utils::json_field("TotalSize", &ImagesDiskUsage::TotalSize),
        ::CDY::utils::json_field("Items", &ImagesDiskUsage::Items)
    };
}

struct AuthConfig {
    std::optional<std::string> username;
    std::optional<std::string> password;
    std::optional<std::string> serveraddress;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<AuthConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("username", &AuthConfig::username),
        ::CDY::utils::json_field("password", &AuthConfig::password),
        ::CDY::utils::json_field("serveraddress", &AuthConfig::serveraddress)
    };
}

struct AuthResponse {
    std::optional<std::string> Status;
    std::optional<std::string> IdentityToken;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<AuthResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Status", &AuthResponse::Status),
        ::CDY::utils::json_field("IdentityToken", &AuthResponse::IdentityToken)
    };
}

struct ProcessConfig {
    std::optional<bool> privileged;
    std::optional<std::string> user;
    std::optional<bool> tty;
    std::optional<std::string> entrypoint;
    std::optional<std::vector<std::string>> arguments;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ProcessConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("privileged", &ProcessConfig::privileged),
        ::CDY::utils::json_field("user", &ProcessConfig::user),
        ::CDY::utils::json_field("tty", &ProcessConfig::tty),
        ::CDY::utils::json_field("entrypoint", &ProcessConfig::entrypoint),
        ::CDY::utils::json_field("arguments", &ProcessConfig::arguments)
    };
}

struct ObjectVersion {
    std::optional<std::uint64_t> Index;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ObjectVersion>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Index", &ObjectVersion::Index)
    };
}

struct ClusterVolumeSpec_AccessMode_MountVolume {
    std::optional<std::string> FsType;
    std::optional<std::vector<std::string>> MountFlags;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ClusterVolumeSpec_AccessMode_MountVolume>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("FsType", &ClusterVolumeSpec_AccessMode_MountVolume::FsType),
        ::CDY::utils::json_field("MountFlags", &ClusterVolumeSpec_AccessMode_MountVolume::MountFlags)
    };
}

struct ClusterVolumeSpec_AccessMode_BlockVolume {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ClusterVolumeSpec_AccessMode_BlockVolume>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct ClusterVolumeSpec_AccessMode {
    std::optional<std::string> Scope;
    std::optional<std::string> Sharing;
    std::optional<::CDY::container_api::types::docker::ClusterVolumeSpec_AccessMode_MountVolume> MountVolume;
    std::optional<::CDY::container_api::types::docker::ClusterVolumeSpec_AccessMode_BlockVolume> BlockVolume;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ClusterVolumeSpec_AccessMode>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Scope", &ClusterVolumeSpec_AccessMode::Scope),
        ::CDY::utils::json_field("Sharing", &ClusterVolumeSpec_AccessMode::Sharing),
        ::CDY::utils::json_field("MountVolume", &ClusterVolumeSpec_AccessMode::MountVolume),
        ::CDY::utils::json_field("BlockVolume", &ClusterVolumeSpec_AccessMode::BlockVolume)
    };
}

struct ClusterVolumeSpec_Secrets_Item {
    std::optional<std::string> Key;
    std::optional<std::string> Secret;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ClusterVolumeSpec_Secrets_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Key", &ClusterVolumeSpec_Secrets_Item::Key),
        ::CDY::utils::json_field("Secret", &ClusterVolumeSpec_Secrets_Item::Secret)
    };
}

struct Topology {
    std::optional<std::map<std::string, std::string>> Segments;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Topology>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Segments", &Topology::Segments)
    };
}

struct ClusterVolumeSpec_AccessibilityRequirements {
    std::optional<std::vector<::CDY::container_api::types::docker::Topology>> Requisite;
    std::optional<std::vector<::CDY::container_api::types::docker::Topology>> Preferred;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ClusterVolumeSpec_AccessibilityRequirements>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Requisite", &ClusterVolumeSpec_AccessibilityRequirements::Requisite),
        ::CDY::utils::json_field("Preferred", &ClusterVolumeSpec_AccessibilityRequirements::Preferred)
    };
}

struct ClusterVolumeSpec_CapacityRange {
    std::optional<std::int64_t> RequiredBytes;
    std::optional<std::int64_t> LimitBytes;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ClusterVolumeSpec_CapacityRange>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("RequiredBytes", &ClusterVolumeSpec_CapacityRange::RequiredBytes),
        ::CDY::utils::json_field("LimitBytes", &ClusterVolumeSpec_CapacityRange::LimitBytes)
    };
}

struct ClusterVolumeSpec {
    std::optional<std::string> Group;
    std::optional<::CDY::container_api::types::docker::ClusterVolumeSpec_AccessMode> AccessMode;
    std::optional<std::vector<::CDY::container_api::types::docker::ClusterVolumeSpec_Secrets_Item>> Secrets;
    std::optional<::CDY::container_api::types::docker::ClusterVolumeSpec_AccessibilityRequirements> AccessibilityRequirements;
    std::optional<::CDY::container_api::types::docker::ClusterVolumeSpec_CapacityRange> CapacityRange;
    std::optional<std::string> Availability;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ClusterVolumeSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Group", &ClusterVolumeSpec::Group),
        ::CDY::utils::json_field("AccessMode", &ClusterVolumeSpec::AccessMode),
        ::CDY::utils::json_field("Secrets", &ClusterVolumeSpec::Secrets),
        ::CDY::utils::json_field("AccessibilityRequirements", &ClusterVolumeSpec::AccessibilityRequirements),
        ::CDY::utils::json_field("CapacityRange", &ClusterVolumeSpec::CapacityRange),
        ::CDY::utils::json_field("Availability", &ClusterVolumeSpec::Availability)
    };
}

struct ClusterVolume_Info {
    std::optional<std::int64_t> CapacityBytes;
    std::optional<std::map<std::string, std::string>> VolumeContext;
    std::optional<std::string> VolumeID;
    std::optional<std::vector<::CDY::container_api::types::docker::Topology>> AccessibleTopology;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ClusterVolume_Info>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CapacityBytes", &ClusterVolume_Info::CapacityBytes),
        ::CDY::utils::json_field("VolumeContext", &ClusterVolume_Info::VolumeContext),
        ::CDY::utils::json_field("VolumeID", &ClusterVolume_Info::VolumeID),
        ::CDY::utils::json_field("AccessibleTopology", &ClusterVolume_Info::AccessibleTopology)
    };
}

struct ClusterVolume_PublishStatus_Item {
    std::optional<std::string> NodeID;
    std::optional<std::string> State;
    std::optional<std::map<std::string, std::string>> PublishContext;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ClusterVolume_PublishStatus_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("NodeID", &ClusterVolume_PublishStatus_Item::NodeID),
        ::CDY::utils::json_field("State", &ClusterVolume_PublishStatus_Item::State),
        ::CDY::utils::json_field("PublishContext", &ClusterVolume_PublishStatus_Item::PublishContext)
    };
}

struct ClusterVolume {
    std::optional<std::string> ID;
    std::optional<::CDY::container_api::types::docker::ObjectVersion> Version;
    std::optional<std::string> CreatedAt;
    std::optional<std::string> UpdatedAt;
    std::optional<::CDY::container_api::types::docker::ClusterVolumeSpec> Spec;
    std::optional<::CDY::container_api::types::docker::ClusterVolume_Info> Info;
    std::optional<std::vector<::CDY::container_api::types::docker::ClusterVolume_PublishStatus_Item>> PublishStatus;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ClusterVolume>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &ClusterVolume::ID),
        ::CDY::utils::json_field("Version", &ClusterVolume::Version),
        ::CDY::utils::json_field("CreatedAt", &ClusterVolume::CreatedAt),
        ::CDY::utils::json_field("UpdatedAt", &ClusterVolume::UpdatedAt),
        ::CDY::utils::json_field("Spec", &ClusterVolume::Spec),
        ::CDY::utils::json_field("Info", &ClusterVolume::Info),
        ::CDY::utils::json_field("PublishStatus", &ClusterVolume::PublishStatus)
    };
}

struct Volume_UsageData {
    std::optional<std::int64_t> Size;
    std::optional<std::int64_t> RefCount;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Volume_UsageData>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Size", &Volume_UsageData::Size),
        ::CDY::utils::json_field("RefCount", &Volume_UsageData::RefCount)
    };
}

struct Volume {
    std::optional<std::string> Name;
    std::optional<std::string> Driver;
    std::optional<std::string> Mountpoint;
    std::optional<std::string> CreatedAt;
    // omitted: Status (free-form, error or recursive)
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> Scope;
    std::optional<::CDY::container_api::types::docker::ClusterVolume> ClusterVolume;
    std::optional<std::map<std::string, std::string>> Options;
    std::optional<::CDY::container_api::types::docker::Volume_UsageData> UsageData;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Volume>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &Volume::Name),
        ::CDY::utils::json_field("Driver", &Volume::Driver),
        ::CDY::utils::json_field("Mountpoint", &Volume::Mountpoint),
        ::CDY::utils::json_field("CreatedAt", &Volume::CreatedAt),
        ::CDY::utils::json_field("Labels", &Volume::Labels),
        ::CDY::utils::json_field("Scope", &Volume::Scope),
        ::CDY::utils::json_field("ClusterVolume", &Volume::ClusterVolume),
        ::CDY::utils::json_field("Options", &Volume::Options),
        ::CDY::utils::json_field("UsageData", &Volume::UsageData)
    };
}

struct VolumesDiskUsage {
    std::optional<std::int64_t> ActiveCount;
    std::optional<std::int64_t> TotalCount;
    std::optional<std::int64_t> Reclaimable;
    std::optional<std::int64_t> TotalSize;
    std::optional<std::vector<::CDY::container_api::types::docker::Volume>> Items;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<VolumesDiskUsage>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ActiveCount", &VolumesDiskUsage::ActiveCount),
        ::CDY::utils::json_field("TotalCount", &VolumesDiskUsage::TotalCount),
        ::CDY::utils::json_field("Reclaimable", &VolumesDiskUsage::Reclaimable),
        ::CDY::utils::json_field("TotalSize", &VolumesDiskUsage::TotalSize),
        ::CDY::utils::json_field("Items", &VolumesDiskUsage::Items)
    };
}

struct VolumeCreateRequest {
    std::optional<std::string> Name;
    std::optional<std::string> Driver;
    std::optional<std::map<std::string, std::string>> DriverOpts;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<::CDY::container_api::types::docker::ClusterVolumeSpec> ClusterVolumeSpec;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<VolumeCreateRequest>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &VolumeCreateRequest::Name),
        ::CDY::utils::json_field("Driver", &VolumeCreateRequest::Driver),
        ::CDY::utils::json_field("DriverOpts", &VolumeCreateRequest::DriverOpts),
        ::CDY::utils::json_field("Labels", &VolumeCreateRequest::Labels),
        ::CDY::utils::json_field("ClusterVolumeSpec", &VolumeCreateRequest::ClusterVolumeSpec)
    };
}

struct VolumeListResponse {
    std::optional<std::vector<::CDY::container_api::types::docker::Volume>> Volumes;
    std::optional<std::vector<std::string>> Warnings;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<VolumeListResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Volumes", &VolumeListResponse::Volumes),
        ::CDY::utils::json_field("Warnings", &VolumeListResponse::Warnings)
    };
}

struct IPAMConfig {
    std::optional<std::string> Subnet;
    std::optional<std::string> IPRange;
    std::optional<std::string> Gateway;
    std::optional<std::map<std::string, std::string>> AuxiliaryAddresses;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<IPAMConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Subnet", &IPAMConfig::Subnet),
        ::CDY::utils::json_field("IPRange", &IPAMConfig::IPRange),
        ::CDY::utils::json_field("Gateway", &IPAMConfig::Gateway),
        ::CDY::utils::json_field("AuxiliaryAddresses", &IPAMConfig::AuxiliaryAddresses)
    };
}

struct IPAM {
    std::optional<std::string> Driver;
    std::optional<std::vector<::CDY::container_api::types::docker::IPAMConfig>> Config;
    std::optional<std::map<std::string, std::string>> Options;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<IPAM>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Driver", &IPAM::Driver),
        ::CDY::utils::json_field("Config", &IPAM::Config),
        ::CDY::utils::json_field("Options", &IPAM::Options)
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

struct PeerInfo {
    std::optional<std::string> Name;
    std::optional<std::string> IP;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PeerInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &PeerInfo::Name),
        ::CDY::utils::json_field("IP", &PeerInfo::IP)
    };
}

struct Network {
    std::optional<std::string> Name;
    std::optional<std::string> Id;
    std::optional<std::string> Created;
    std::optional<std::string> Scope;
    std::optional<std::string> Driver;
    std::optional<bool> EnableIPv4;
    std::optional<bool> EnableIPv6;
    std::optional<::CDY::container_api::types::docker::IPAM> IPAM;
    std::optional<bool> Internal;
    std::optional<bool> Attachable;
    std::optional<bool> Ingress;
    std::optional<::CDY::container_api::types::docker::ConfigReference> ConfigFrom;
    std::optional<bool> ConfigOnly;
    std::optional<std::map<std::string, std::string>> Options;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::vector<::CDY::container_api::types::docker::PeerInfo>> Peers;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Network>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &Network::Name),
        ::CDY::utils::json_field("Id", &Network::Id),
        ::CDY::utils::json_field("Created", &Network::Created),
        ::CDY::utils::json_field("Scope", &Network::Scope),
        ::CDY::utils::json_field("Driver", &Network::Driver),
        ::CDY::utils::json_field("EnableIPv4", &Network::EnableIPv4),
        ::CDY::utils::json_field("EnableIPv6", &Network::EnableIPv6),
        ::CDY::utils::json_field("IPAM", &Network::IPAM),
        ::CDY::utils::json_field("Internal", &Network::Internal),
        ::CDY::utils::json_field("Attachable", &Network::Attachable),
        ::CDY::utils::json_field("Ingress", &Network::Ingress),
        ::CDY::utils::json_field("ConfigFrom", &Network::ConfigFrom),
        ::CDY::utils::json_field("ConfigOnly", &Network::ConfigOnly),
        ::CDY::utils::json_field("Options", &Network::Options),
        ::CDY::utils::json_field("Labels", &Network::Labels),
        ::CDY::utils::json_field("Peers", &Network::Peers)
    };
}

struct EndpointResource {
    std::optional<std::string> Name;
    std::optional<std::string> EndpointID;
    std::optional<std::string> MacAddress;
    std::optional<std::string> IPv4Address;
    std::optional<std::string> IPv6Address;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<EndpointResource>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &EndpointResource::Name),
        ::CDY::utils::json_field("EndpointID", &EndpointResource::EndpointID),
        ::CDY::utils::json_field("MacAddress", &EndpointResource::MacAddress),
        ::CDY::utils::json_field("IPv4Address", &EndpointResource::IPv4Address),
        ::CDY::utils::json_field("IPv6Address", &EndpointResource::IPv6Address)
    };
}

struct NetworkTaskInfo {
    std::optional<std::string> Name;
    std::optional<std::string> EndpointID;
    std::optional<std::string> EndpointIP;
    std::optional<std::map<std::string, std::string>> Info;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkTaskInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &NetworkTaskInfo::Name),
        ::CDY::utils::json_field("EndpointID", &NetworkTaskInfo::EndpointID),
        ::CDY::utils::json_field("EndpointIP", &NetworkTaskInfo::EndpointIP),
        ::CDY::utils::json_field("Info", &NetworkTaskInfo::Info)
    };
}

struct ServiceInfo {
    std::optional<std::string> VIP;
    std::optional<std::vector<std::string>> Ports;
    std::optional<std::int64_t> LocalLBIndex;
    std::optional<std::vector<::CDY::container_api::types::docker::NetworkTaskInfo>> Tasks;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("VIP", &ServiceInfo::VIP),
        ::CDY::utils::json_field("Ports", &ServiceInfo::Ports),
        ::CDY::utils::json_field("LocalLBIndex", &ServiceInfo::LocalLBIndex),
        ::CDY::utils::json_field("Tasks", &ServiceInfo::Tasks)
    };
}

struct SubnetStatus {
    std::optional<std::uint64_t> IPsInUse;
    std::optional<std::uint64_t> DynamicIPsAvailable;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SubnetStatus>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("IPsInUse", &SubnetStatus::IPsInUse),
        ::CDY::utils::json_field("DynamicIPsAvailable", &SubnetStatus::DynamicIPsAvailable)
    };
}

struct IPAMStatus {
    std::optional<std::map<std::string, ::CDY::container_api::types::docker::SubnetStatus>> Subnets;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<IPAMStatus>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Subnets", &IPAMStatus::Subnets)
    };
}

struct NetworkStatus {
    std::optional<::CDY::container_api::types::docker::IPAMStatus> IPAM;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkStatus>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("IPAM", &NetworkStatus::IPAM)
    };
}

struct NetworkInspect {
    std::optional<std::string> Name;
    std::optional<std::string> Id;
    std::optional<std::string> Created;
    std::optional<std::string> Scope;
    std::optional<std::string> Driver;
    std::optional<bool> EnableIPv4;
    std::optional<bool> EnableIPv6;
    std::optional<::CDY::container_api::types::docker::IPAM> IPAM;
    std::optional<bool> Internal;
    std::optional<bool> Attachable;
    std::optional<bool> Ingress;
    std::optional<::CDY::container_api::types::docker::ConfigReference> ConfigFrom;
    std::optional<bool> ConfigOnly;
    std::optional<std::map<std::string, std::string>> Options;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::vector<::CDY::container_api::types::docker::PeerInfo>> Peers;
    std::optional<std::map<std::string, ::CDY::container_api::types::docker::EndpointResource>> Containers;
    std::optional<std::map<std::string, ::CDY::container_api::types::docker::ServiceInfo>> Services;
    std::optional<::CDY::container_api::types::docker::NetworkStatus> Status;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkInspect>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &NetworkInspect::Name),
        ::CDY::utils::json_field("Id", &NetworkInspect::Id),
        ::CDY::utils::json_field("Created", &NetworkInspect::Created),
        ::CDY::utils::json_field("Scope", &NetworkInspect::Scope),
        ::CDY::utils::json_field("Driver", &NetworkInspect::Driver),
        ::CDY::utils::json_field("EnableIPv4", &NetworkInspect::EnableIPv4),
        ::CDY::utils::json_field("EnableIPv6", &NetworkInspect::EnableIPv6),
        ::CDY::utils::json_field("IPAM", &NetworkInspect::IPAM),
        ::CDY::utils::json_field("Internal", &NetworkInspect::Internal),
        ::CDY::utils::json_field("Attachable", &NetworkInspect::Attachable),
        ::CDY::utils::json_field("Ingress", &NetworkInspect::Ingress),
        ::CDY::utils::json_field("ConfigFrom", &NetworkInspect::ConfigFrom),
        ::CDY::utils::json_field("ConfigOnly", &NetworkInspect::ConfigOnly),
        ::CDY::utils::json_field("Options", &NetworkInspect::Options),
        ::CDY::utils::json_field("Labels", &NetworkInspect::Labels),
        ::CDY::utils::json_field("Peers", &NetworkInspect::Peers),
        ::CDY::utils::json_field("Containers", &NetworkInspect::Containers),
        ::CDY::utils::json_field("Services", &NetworkInspect::Services),
        ::CDY::utils::json_field("Status", &NetworkInspect::Status)
    };
}

struct NetworkCreateResponse {
    std::optional<std::string> Id;
    std::optional<std::string> Warning;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkCreateResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &NetworkCreateResponse::Id),
        ::CDY::utils::json_field("Warning", &NetworkCreateResponse::Warning)
    };
}

struct ErrorDetail {
    std::optional<std::int64_t> code;
    std::optional<std::string> message;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ErrorDetail>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("code", &ErrorDetail::code),
        ::CDY::utils::json_field("message", &ErrorDetail::message)
    };
}

struct ProgressDetail {
    std::optional<std::int64_t> current;
    std::optional<std::int64_t> total;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ProgressDetail>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("current", &ProgressDetail::current),
        ::CDY::utils::json_field("total", &ProgressDetail::total)
    };
}

struct ImageID {
    std::optional<std::string> ID;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageID>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &ImageID::ID)
    };
}

struct BuildInfo {
    std::optional<std::string> id;
    std::optional<std::string> stream;
    std::optional<::CDY::container_api::types::docker::ErrorDetail> errorDetail;
    std::optional<std::string> status;
    std::optional<::CDY::container_api::types::docker::ProgressDetail> progressDetail;
    std::optional<::CDY::container_api::types::docker::ImageID> aux;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<BuildInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("id", &BuildInfo::id),
        ::CDY::utils::json_field("stream", &BuildInfo::stream),
        ::CDY::utils::json_field("errorDetail", &BuildInfo::errorDetail),
        ::CDY::utils::json_field("status", &BuildInfo::status),
        ::CDY::utils::json_field("progressDetail", &BuildInfo::progressDetail),
        ::CDY::utils::json_field("aux", &BuildInfo::aux)
    };
}

struct BuildCache {
    std::optional<std::string> ID;
    std::optional<std::vector<std::string>> Parents;
    std::optional<std::string> Type;
    std::optional<std::string> Description;
    std::optional<bool> InUse;
    std::optional<bool> Shared;
    std::optional<std::int64_t> Size;
    std::optional<std::string> CreatedAt;
    std::optional<std::string> LastUsedAt;
    std::optional<std::int64_t> UsageCount;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<BuildCache>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &BuildCache::ID),
        ::CDY::utils::json_field("Parents", &BuildCache::Parents),
        ::CDY::utils::json_field("Type", &BuildCache::Type),
        ::CDY::utils::json_field("Description", &BuildCache::Description),
        ::CDY::utils::json_field("InUse", &BuildCache::InUse),
        ::CDY::utils::json_field("Shared", &BuildCache::Shared),
        ::CDY::utils::json_field("Size", &BuildCache::Size),
        ::CDY::utils::json_field("CreatedAt", &BuildCache::CreatedAt),
        ::CDY::utils::json_field("LastUsedAt", &BuildCache::LastUsedAt),
        ::CDY::utils::json_field("UsageCount", &BuildCache::UsageCount)
    };
}

struct BuildCacheDiskUsage {
    std::optional<std::int64_t> ActiveCount;
    std::optional<std::int64_t> TotalCount;
    std::optional<std::int64_t> Reclaimable;
    std::optional<std::int64_t> TotalSize;
    std::optional<std::vector<::CDY::container_api::types::docker::BuildCache>> Items;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<BuildCacheDiskUsage>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ActiveCount", &BuildCacheDiskUsage::ActiveCount),
        ::CDY::utils::json_field("TotalCount", &BuildCacheDiskUsage::TotalCount),
        ::CDY::utils::json_field("Reclaimable", &BuildCacheDiskUsage::Reclaimable),
        ::CDY::utils::json_field("TotalSize", &BuildCacheDiskUsage::TotalSize),
        ::CDY::utils::json_field("Items", &BuildCacheDiskUsage::Items)
    };
}

struct CreateImageInfo {
    std::optional<std::string> id;
    std::optional<::CDY::container_api::types::docker::ErrorDetail> errorDetail;
    std::optional<std::string> status;
    std::optional<::CDY::container_api::types::docker::ProgressDetail> progressDetail;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<CreateImageInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("id", &CreateImageInfo::id),
        ::CDY::utils::json_field("errorDetail", &CreateImageInfo::errorDetail),
        ::CDY::utils::json_field("status", &CreateImageInfo::status),
        ::CDY::utils::json_field("progressDetail", &CreateImageInfo::progressDetail)
    };
}

struct PushImageInfo {
    std::optional<::CDY::container_api::types::docker::ErrorDetail> errorDetail;
    std::optional<std::string> status;
    std::optional<::CDY::container_api::types::docker::ProgressDetail> progressDetail;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PushImageInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("errorDetail", &PushImageInfo::errorDetail),
        ::CDY::utils::json_field("status", &PushImageInfo::status),
        ::CDY::utils::json_field("progressDetail", &PushImageInfo::progressDetail)
    };
}

struct DeviceInfo {
    std::optional<std::string> Source;
    std::optional<std::string> ID;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DeviceInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Source", &DeviceInfo::Source),
        ::CDY::utils::json_field("ID", &DeviceInfo::ID)
    };
}

struct NRIInfo {
    std::optional<std::vector<std::vector<std::string>>> Info;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NRIInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Info", &NRIInfo::Info)
    };
}

struct ErrorResponse {
    std::optional<std::string> message;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ErrorResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("message", &ErrorResponse::message)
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

struct NetworkConnectRequest {
    std::optional<std::string> Container;
    std::optional<::CDY::container_api::types::docker::EndpointSettings> EndpointConfig;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkConnectRequest>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Container", &NetworkConnectRequest::Container),
        ::CDY::utils::json_field("EndpointConfig", &NetworkConnectRequest::EndpointConfig)
    };
}

struct NetworkDisconnectRequest {
    std::optional<std::string> Container;
    std::optional<bool> Force;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkDisconnectRequest>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Container", &NetworkDisconnectRequest::Container),
        ::CDY::utils::json_field("Force", &NetworkDisconnectRequest::Force)
    };
}

struct PluginMount {
    std::optional<std::string> Name;
    std::optional<std::string> Description;
    std::optional<std::vector<std::string>> Settable;
    std::optional<std::string> Source;
    std::optional<std::string> Destination;
    std::optional<std::string> Type;
    std::optional<std::vector<std::string>> Options;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PluginMount>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &PluginMount::Name),
        ::CDY::utils::json_field("Description", &PluginMount::Description),
        ::CDY::utils::json_field("Settable", &PluginMount::Settable),
        ::CDY::utils::json_field("Source", &PluginMount::Source),
        ::CDY::utils::json_field("Destination", &PluginMount::Destination),
        ::CDY::utils::json_field("Type", &PluginMount::Type),
        ::CDY::utils::json_field("Options", &PluginMount::Options)
    };
}

struct PluginDevice {
    std::optional<std::string> Name;
    std::optional<std::string> Description;
    std::optional<std::vector<std::string>> Settable;
    std::optional<std::string> Path;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PluginDevice>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &PluginDevice::Name),
        ::CDY::utils::json_field("Description", &PluginDevice::Description),
        ::CDY::utils::json_field("Settable", &PluginDevice::Settable),
        ::CDY::utils::json_field("Path", &PluginDevice::Path)
    };
}

struct PluginEnv {
    std::optional<std::string> Name;
    std::optional<std::string> Description;
    std::optional<std::vector<std::string>> Settable;
    std::optional<std::string> Value;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PluginEnv>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &PluginEnv::Name),
        ::CDY::utils::json_field("Description", &PluginEnv::Description),
        ::CDY::utils::json_field("Settable", &PluginEnv::Settable),
        ::CDY::utils::json_field("Value", &PluginEnv::Value)
    };
}

struct PluginPrivilege {
    std::optional<std::string> Name;
    std::optional<std::string> Description;
    std::optional<std::vector<std::string>> Value;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PluginPrivilege>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &PluginPrivilege::Name),
        ::CDY::utils::json_field("Description", &PluginPrivilege::Description),
        ::CDY::utils::json_field("Value", &PluginPrivilege::Value)
    };
}

struct Plugin_Settings {
    std::optional<std::vector<::CDY::container_api::types::docker::PluginMount>> Mounts;
    std::optional<std::vector<std::string>> Env;
    std::optional<std::vector<std::string>> Args;
    std::optional<std::vector<::CDY::container_api::types::docker::PluginDevice>> Devices;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Plugin_Settings>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Mounts", &Plugin_Settings::Mounts),
        ::CDY::utils::json_field("Env", &Plugin_Settings::Env),
        ::CDY::utils::json_field("Args", &Plugin_Settings::Args),
        ::CDY::utils::json_field("Devices", &Plugin_Settings::Devices)
    };
}

struct Plugin_Config_Interface {
    std::optional<std::vector<std::string>> Types;
    std::optional<std::string> Socket;
    std::optional<std::string> ProtocolScheme;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Plugin_Config_Interface>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Types", &Plugin_Config_Interface::Types),
        ::CDY::utils::json_field("Socket", &Plugin_Config_Interface::Socket),
        ::CDY::utils::json_field("ProtocolScheme", &Plugin_Config_Interface::ProtocolScheme)
    };
}

struct Plugin_Config_User {
    std::optional<std::uint32_t> UID;
    std::optional<std::uint32_t> GID;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Plugin_Config_User>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("UID", &Plugin_Config_User::UID),
        ::CDY::utils::json_field("GID", &Plugin_Config_User::GID)
    };
}

struct Plugin_Config_Network {
    std::optional<std::string> Type;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Plugin_Config_Network>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Type", &Plugin_Config_Network::Type)
    };
}

struct Plugin_Config_Linux {
    std::optional<std::vector<std::string>> Capabilities;
    std::optional<bool> AllowAllDevices;
    std::optional<std::vector<::CDY::container_api::types::docker::PluginDevice>> Devices;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Plugin_Config_Linux>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Capabilities", &Plugin_Config_Linux::Capabilities),
        ::CDY::utils::json_field("AllowAllDevices", &Plugin_Config_Linux::AllowAllDevices),
        ::CDY::utils::json_field("Devices", &Plugin_Config_Linux::Devices)
    };
}

struct Plugin_Config_Args {
    std::optional<std::string> Name;
    std::optional<std::string> Description;
    std::optional<std::vector<std::string>> Settable;
    std::optional<std::vector<std::string>> Value;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Plugin_Config_Args>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &Plugin_Config_Args::Name),
        ::CDY::utils::json_field("Description", &Plugin_Config_Args::Description),
        ::CDY::utils::json_field("Settable", &Plugin_Config_Args::Settable),
        ::CDY::utils::json_field("Value", &Plugin_Config_Args::Value)
    };
}

struct Plugin_Config_rootfs {
    std::optional<std::string> type;
    std::optional<std::vector<std::string>> diff_ids;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Plugin_Config_rootfs>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("type", &Plugin_Config_rootfs::type),
        ::CDY::utils::json_field("diff_ids", &Plugin_Config_rootfs::diff_ids)
    };
}

struct Plugin_Config {
    std::optional<std::string> Description;
    std::optional<std::string> Documentation;
    std::optional<::CDY::container_api::types::docker::Plugin_Config_Interface> Interface;
    std::optional<std::vector<std::string>> Entrypoint;
    std::optional<std::string> WorkDir;
    std::optional<::CDY::container_api::types::docker::Plugin_Config_User> User;
    std::optional<::CDY::container_api::types::docker::Plugin_Config_Network> Network;
    std::optional<::CDY::container_api::types::docker::Plugin_Config_Linux> Linux;
    std::optional<std::string> PropagatedMount;
    std::optional<bool> IpcHost;
    std::optional<bool> PidHost;
    std::optional<std::vector<::CDY::container_api::types::docker::PluginMount>> Mounts;
    std::optional<std::vector<::CDY::container_api::types::docker::PluginEnv>> Env;
    std::optional<::CDY::container_api::types::docker::Plugin_Config_Args> Args;
    std::optional<::CDY::container_api::types::docker::Plugin_Config_rootfs> rootfs;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Plugin_Config>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Description", &Plugin_Config::Description),
        ::CDY::utils::json_field("Documentation", &Plugin_Config::Documentation),
        ::CDY::utils::json_field("Interface", &Plugin_Config::Interface),
        ::CDY::utils::json_field("Entrypoint", &Plugin_Config::Entrypoint),
        ::CDY::utils::json_field("WorkDir", &Plugin_Config::WorkDir),
        ::CDY::utils::json_field("User", &Plugin_Config::User),
        ::CDY::utils::json_field("Network", &Plugin_Config::Network),
        ::CDY::utils::json_field("Linux", &Plugin_Config::Linux),
        ::CDY::utils::json_field("PropagatedMount", &Plugin_Config::PropagatedMount),
        ::CDY::utils::json_field("IpcHost", &Plugin_Config::IpcHost),
        ::CDY::utils::json_field("PidHost", &Plugin_Config::PidHost),
        ::CDY::utils::json_field("Mounts", &Plugin_Config::Mounts),
        ::CDY::utils::json_field("Env", &Plugin_Config::Env),
        ::CDY::utils::json_field("Args", &Plugin_Config::Args),
        ::CDY::utils::json_field("rootfs", &Plugin_Config::rootfs)
    };
}

struct Plugin {
    std::optional<std::string> Id;
    std::optional<std::string> Name;
    std::optional<bool> Enabled;
    std::optional<::CDY::container_api::types::docker::Plugin_Settings> Settings;
    std::optional<std::string> PluginReference;
    std::optional<::CDY::container_api::types::docker::Plugin_Config> Config;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Plugin>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &Plugin::Id),
        ::CDY::utils::json_field("Name", &Plugin::Name),
        ::CDY::utils::json_field("Enabled", &Plugin::Enabled),
        ::CDY::utils::json_field("Settings", &Plugin::Settings),
        ::CDY::utils::json_field("PluginReference", &Plugin::PluginReference),
        ::CDY::utils::json_field("Config", &Plugin::Config)
    };
}

struct NodeSpec {
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> Role;
    std::optional<std::string> Availability;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NodeSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &NodeSpec::Name),
        ::CDY::utils::json_field("Labels", &NodeSpec::Labels),
        ::CDY::utils::json_field("Role", &NodeSpec::Role),
        ::CDY::utils::json_field("Availability", &NodeSpec::Availability)
    };
}

struct Platform {
    std::optional<std::string> Architecture;
    std::optional<std::string> OS;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Platform>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Architecture", &Platform::Architecture),
        ::CDY::utils::json_field("OS", &Platform::OS)
    };
}

struct EngineDescription_Plugins_Item {
    std::optional<std::string> Type;
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<EngineDescription_Plugins_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Type", &EngineDescription_Plugins_Item::Type),
        ::CDY::utils::json_field("Name", &EngineDescription_Plugins_Item::Name)
    };
}

struct EngineDescription {
    std::optional<std::string> EngineVersion;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::vector<::CDY::container_api::types::docker::EngineDescription_Plugins_Item>> Plugins;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<EngineDescription>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("EngineVersion", &EngineDescription::EngineVersion),
        ::CDY::utils::json_field("Labels", &EngineDescription::Labels),
        ::CDY::utils::json_field("Plugins", &EngineDescription::Plugins)
    };
}

struct TLSInfo {
    std::optional<std::string> TrustRoot;
    std::optional<std::string> CertIssuerSubject;
    std::optional<std::string> CertIssuerPublicKey;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TLSInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("TrustRoot", &TLSInfo::TrustRoot),
        ::CDY::utils::json_field("CertIssuerSubject", &TLSInfo::CertIssuerSubject),
        ::CDY::utils::json_field("CertIssuerPublicKey", &TLSInfo::CertIssuerPublicKey)
    };
}

struct NodeDescription {
    std::optional<std::string> Hostname;
    std::optional<::CDY::container_api::types::docker::Platform> Platform;
    std::optional<::CDY::container_api::types::docker::ResourceObject> Resources;
    std::optional<::CDY::container_api::types::docker::EngineDescription> Engine;
    std::optional<::CDY::container_api::types::docker::TLSInfo> TLSInfo;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NodeDescription>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Hostname", &NodeDescription::Hostname),
        ::CDY::utils::json_field("Platform", &NodeDescription::Platform),
        ::CDY::utils::json_field("Resources", &NodeDescription::Resources),
        ::CDY::utils::json_field("Engine", &NodeDescription::Engine),
        ::CDY::utils::json_field("TLSInfo", &NodeDescription::TLSInfo)
    };
}

struct NodeStatus {
    std::optional<std::string> State;
    std::optional<std::string> Message;
    std::optional<std::string> Addr;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NodeStatus>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("State", &NodeStatus::State),
        ::CDY::utils::json_field("Message", &NodeStatus::Message),
        ::CDY::utils::json_field("Addr", &NodeStatus::Addr)
    };
}

struct ManagerStatus {
    std::optional<bool> Leader;
    std::optional<std::string> Reachability;
    std::optional<std::string> Addr;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ManagerStatus>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Leader", &ManagerStatus::Leader),
        ::CDY::utils::json_field("Reachability", &ManagerStatus::Reachability),
        ::CDY::utils::json_field("Addr", &ManagerStatus::Addr)
    };
}

struct Node {
    std::optional<std::string> ID;
    std::optional<::CDY::container_api::types::docker::ObjectVersion> Version;
    std::optional<std::string> CreatedAt;
    std::optional<std::string> UpdatedAt;
    std::optional<::CDY::container_api::types::docker::NodeSpec> Spec;
    std::optional<::CDY::container_api::types::docker::NodeDescription> Description;
    std::optional<::CDY::container_api::types::docker::NodeStatus> Status;
    std::optional<::CDY::container_api::types::docker::ManagerStatus> ManagerStatus;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Node>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &Node::ID),
        ::CDY::utils::json_field("Version", &Node::Version),
        ::CDY::utils::json_field("CreatedAt", &Node::CreatedAt),
        ::CDY::utils::json_field("UpdatedAt", &Node::UpdatedAt),
        ::CDY::utils::json_field("Spec", &Node::Spec),
        ::CDY::utils::json_field("Description", &Node::Description),
        ::CDY::utils::json_field("Status", &Node::Status),
        ::CDY::utils::json_field("ManagerStatus", &Node::ManagerStatus)
    };
}

struct SwarmSpec_Orchestration {
    std::optional<std::int64_t> TaskHistoryRetentionLimit;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SwarmSpec_Orchestration>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("TaskHistoryRetentionLimit", &SwarmSpec_Orchestration::TaskHistoryRetentionLimit)
    };
}

struct SwarmSpec_Raft {
    std::optional<std::uint64_t> SnapshotInterval;
    std::optional<std::uint64_t> KeepOldSnapshots;
    std::optional<std::uint64_t> LogEntriesForSlowFollowers;
    std::optional<std::int64_t> ElectionTick;
    std::optional<std::int64_t> HeartbeatTick;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SwarmSpec_Raft>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("SnapshotInterval", &SwarmSpec_Raft::SnapshotInterval),
        ::CDY::utils::json_field("KeepOldSnapshots", &SwarmSpec_Raft::KeepOldSnapshots),
        ::CDY::utils::json_field("LogEntriesForSlowFollowers", &SwarmSpec_Raft::LogEntriesForSlowFollowers),
        ::CDY::utils::json_field("ElectionTick", &SwarmSpec_Raft::ElectionTick),
        ::CDY::utils::json_field("HeartbeatTick", &SwarmSpec_Raft::HeartbeatTick)
    };
}

struct SwarmSpec_Dispatcher {
    std::optional<std::int64_t> HeartbeatPeriod;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SwarmSpec_Dispatcher>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("HeartbeatPeriod", &SwarmSpec_Dispatcher::HeartbeatPeriod)
    };
}

struct SwarmSpec_CAConfig_ExternalCAs_Item {
    std::optional<std::string> Protocol;
    std::optional<std::string> URL;
    std::optional<std::map<std::string, std::string>> Options;
    std::optional<std::string> CACert;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SwarmSpec_CAConfig_ExternalCAs_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Protocol", &SwarmSpec_CAConfig_ExternalCAs_Item::Protocol),
        ::CDY::utils::json_field("URL", &SwarmSpec_CAConfig_ExternalCAs_Item::URL),
        ::CDY::utils::json_field("Options", &SwarmSpec_CAConfig_ExternalCAs_Item::Options),
        ::CDY::utils::json_field("CACert", &SwarmSpec_CAConfig_ExternalCAs_Item::CACert)
    };
}

struct SwarmSpec_CAConfig {
    std::optional<std::int64_t> NodeCertExpiry;
    std::optional<std::vector<::CDY::container_api::types::docker::SwarmSpec_CAConfig_ExternalCAs_Item>> ExternalCAs;
    std::optional<std::string> SigningCACert;
    std::optional<std::string> SigningCAKey;
    std::optional<std::uint64_t> ForceRotate;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SwarmSpec_CAConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("NodeCertExpiry", &SwarmSpec_CAConfig::NodeCertExpiry),
        ::CDY::utils::json_field("ExternalCAs", &SwarmSpec_CAConfig::ExternalCAs),
        ::CDY::utils::json_field("SigningCACert", &SwarmSpec_CAConfig::SigningCACert),
        ::CDY::utils::json_field("SigningCAKey", &SwarmSpec_CAConfig::SigningCAKey),
        ::CDY::utils::json_field("ForceRotate", &SwarmSpec_CAConfig::ForceRotate)
    };
}

struct SwarmSpec_EncryptionConfig {
    std::optional<bool> AutoLockManagers;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SwarmSpec_EncryptionConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AutoLockManagers", &SwarmSpec_EncryptionConfig::AutoLockManagers)
    };
}

struct SwarmSpec_TaskDefaults_LogDriver {
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Options;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SwarmSpec_TaskDefaults_LogDriver>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &SwarmSpec_TaskDefaults_LogDriver::Name),
        ::CDY::utils::json_field("Options", &SwarmSpec_TaskDefaults_LogDriver::Options)
    };
}

struct SwarmSpec_TaskDefaults {
    std::optional<::CDY::container_api::types::docker::SwarmSpec_TaskDefaults_LogDriver> LogDriver;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SwarmSpec_TaskDefaults>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("LogDriver", &SwarmSpec_TaskDefaults::LogDriver)
    };
}

struct SwarmSpec {
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<::CDY::container_api::types::docker::SwarmSpec_Orchestration> Orchestration;
    std::optional<::CDY::container_api::types::docker::SwarmSpec_Raft> Raft;
    std::optional<::CDY::container_api::types::docker::SwarmSpec_Dispatcher> Dispatcher;
    std::optional<::CDY::container_api::types::docker::SwarmSpec_CAConfig> CAConfig;
    std::optional<::CDY::container_api::types::docker::SwarmSpec_EncryptionConfig> EncryptionConfig;
    std::optional<::CDY::container_api::types::docker::SwarmSpec_TaskDefaults> TaskDefaults;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SwarmSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &SwarmSpec::Name),
        ::CDY::utils::json_field("Labels", &SwarmSpec::Labels),
        ::CDY::utils::json_field("Orchestration", &SwarmSpec::Orchestration),
        ::CDY::utils::json_field("Raft", &SwarmSpec::Raft),
        ::CDY::utils::json_field("Dispatcher", &SwarmSpec::Dispatcher),
        ::CDY::utils::json_field("CAConfig", &SwarmSpec::CAConfig),
        ::CDY::utils::json_field("EncryptionConfig", &SwarmSpec::EncryptionConfig),
        ::CDY::utils::json_field("TaskDefaults", &SwarmSpec::TaskDefaults)
    };
}

struct ClusterInfo {
    std::optional<std::string> ID;
    std::optional<::CDY::container_api::types::docker::ObjectVersion> Version;
    std::optional<std::string> CreatedAt;
    std::optional<std::string> UpdatedAt;
    std::optional<::CDY::container_api::types::docker::SwarmSpec> Spec;
    std::optional<::CDY::container_api::types::docker::TLSInfo> TLSInfo;
    std::optional<bool> RootRotationInProgress;
    std::optional<std::uint32_t> DataPathPort;
    std::optional<std::vector<std::string>> DefaultAddrPool;
    std::optional<std::uint32_t> SubnetSize;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ClusterInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &ClusterInfo::ID),
        ::CDY::utils::json_field("Version", &ClusterInfo::Version),
        ::CDY::utils::json_field("CreatedAt", &ClusterInfo::CreatedAt),
        ::CDY::utils::json_field("UpdatedAt", &ClusterInfo::UpdatedAt),
        ::CDY::utils::json_field("Spec", &ClusterInfo::Spec),
        ::CDY::utils::json_field("TLSInfo", &ClusterInfo::TLSInfo),
        ::CDY::utils::json_field("RootRotationInProgress", &ClusterInfo::RootRotationInProgress),
        ::CDY::utils::json_field("DataPathPort", &ClusterInfo::DataPathPort),
        ::CDY::utils::json_field("DefaultAddrPool", &ClusterInfo::DefaultAddrPool),
        ::CDY::utils::json_field("SubnetSize", &ClusterInfo::SubnetSize)
    };
}

struct JoinTokens {
    std::optional<std::string> Worker;
    std::optional<std::string> Manager;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<JoinTokens>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Worker", &JoinTokens::Worker),
        ::CDY::utils::json_field("Manager", &JoinTokens::Manager)
    };
}

struct Swarm {
    std::optional<std::string> ID;
    std::optional<::CDY::container_api::types::docker::ObjectVersion> Version;
    std::optional<std::string> CreatedAt;
    std::optional<std::string> UpdatedAt;
    std::optional<::CDY::container_api::types::docker::SwarmSpec> Spec;
    std::optional<::CDY::container_api::types::docker::TLSInfo> TLSInfo;
    std::optional<bool> RootRotationInProgress;
    std::optional<std::uint32_t> DataPathPort;
    std::optional<std::vector<std::string>> DefaultAddrPool;
    std::optional<std::uint32_t> SubnetSize;
    std::optional<::CDY::container_api::types::docker::JoinTokens> JoinTokens;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Swarm>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &Swarm::ID),
        ::CDY::utils::json_field("Version", &Swarm::Version),
        ::CDY::utils::json_field("CreatedAt", &Swarm::CreatedAt),
        ::CDY::utils::json_field("UpdatedAt", &Swarm::UpdatedAt),
        ::CDY::utils::json_field("Spec", &Swarm::Spec),
        ::CDY::utils::json_field("TLSInfo", &Swarm::TLSInfo),
        ::CDY::utils::json_field("RootRotationInProgress", &Swarm::RootRotationInProgress),
        ::CDY::utils::json_field("DataPathPort", &Swarm::DataPathPort),
        ::CDY::utils::json_field("DefaultAddrPool", &Swarm::DefaultAddrPool),
        ::CDY::utils::json_field("SubnetSize", &Swarm::SubnetSize),
        ::CDY::utils::json_field("JoinTokens", &Swarm::JoinTokens)
    };
}

struct TaskSpec_PluginSpec {
    std::optional<std::string> Name;
    std::optional<std::string> Remote;
    std::optional<bool> Disabled;
    std::optional<std::vector<::CDY::container_api::types::docker::PluginPrivilege>> PluginPrivilege;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_PluginSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &TaskSpec_PluginSpec::Name),
        ::CDY::utils::json_field("Remote", &TaskSpec_PluginSpec::Remote),
        ::CDY::utils::json_field("Disabled", &TaskSpec_PluginSpec::Disabled),
        ::CDY::utils::json_field("PluginPrivilege", &TaskSpec_PluginSpec::PluginPrivilege)
    };
}

struct TaskSpec_ContainerSpec_Privileges_CredentialSpec {
    std::optional<std::string> Config;
    std::optional<std::string> File;
    std::optional<std::string> Registry;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_ContainerSpec_Privileges_CredentialSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Config", &TaskSpec_ContainerSpec_Privileges_CredentialSpec::Config),
        ::CDY::utils::json_field("File", &TaskSpec_ContainerSpec_Privileges_CredentialSpec::File),
        ::CDY::utils::json_field("Registry", &TaskSpec_ContainerSpec_Privileges_CredentialSpec::Registry)
    };
}

struct TaskSpec_ContainerSpec_Privileges_SELinuxContext {
    std::optional<bool> Disable;
    std::optional<std::string> User;
    std::optional<std::string> Role;
    std::optional<std::string> Type;
    std::optional<std::string> Level;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_ContainerSpec_Privileges_SELinuxContext>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Disable", &TaskSpec_ContainerSpec_Privileges_SELinuxContext::Disable),
        ::CDY::utils::json_field("User", &TaskSpec_ContainerSpec_Privileges_SELinuxContext::User),
        ::CDY::utils::json_field("Role", &TaskSpec_ContainerSpec_Privileges_SELinuxContext::Role),
        ::CDY::utils::json_field("Type", &TaskSpec_ContainerSpec_Privileges_SELinuxContext::Type),
        ::CDY::utils::json_field("Level", &TaskSpec_ContainerSpec_Privileges_SELinuxContext::Level)
    };
}

struct TaskSpec_ContainerSpec_Privileges_Seccomp {
    std::optional<std::string> Mode;
    std::optional<std::string> Profile;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_ContainerSpec_Privileges_Seccomp>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Mode", &TaskSpec_ContainerSpec_Privileges_Seccomp::Mode),
        ::CDY::utils::json_field("Profile", &TaskSpec_ContainerSpec_Privileges_Seccomp::Profile)
    };
}

struct TaskSpec_ContainerSpec_Privileges_AppArmor {
    std::optional<std::string> Mode;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_ContainerSpec_Privileges_AppArmor>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Mode", &TaskSpec_ContainerSpec_Privileges_AppArmor::Mode)
    };
}

struct TaskSpec_ContainerSpec_Privileges {
    std::optional<::CDY::container_api::types::docker::TaskSpec_ContainerSpec_Privileges_CredentialSpec> CredentialSpec;
    std::optional<::CDY::container_api::types::docker::TaskSpec_ContainerSpec_Privileges_SELinuxContext> SELinuxContext;
    std::optional<::CDY::container_api::types::docker::TaskSpec_ContainerSpec_Privileges_Seccomp> Seccomp;
    std::optional<::CDY::container_api::types::docker::TaskSpec_ContainerSpec_Privileges_AppArmor> AppArmor;
    std::optional<bool> NoNewPrivileges;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_ContainerSpec_Privileges>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CredentialSpec", &TaskSpec_ContainerSpec_Privileges::CredentialSpec),
        ::CDY::utils::json_field("SELinuxContext", &TaskSpec_ContainerSpec_Privileges::SELinuxContext),
        ::CDY::utils::json_field("Seccomp", &TaskSpec_ContainerSpec_Privileges::Seccomp),
        ::CDY::utils::json_field("AppArmor", &TaskSpec_ContainerSpec_Privileges::AppArmor),
        ::CDY::utils::json_field("NoNewPrivileges", &TaskSpec_ContainerSpec_Privileges::NoNewPrivileges)
    };
}

struct TaskSpec_ContainerSpec_DNSConfig {
    std::optional<std::vector<std::string>> Nameservers;
    std::optional<std::vector<std::string>> Search;
    std::optional<std::vector<std::string>> Options;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_ContainerSpec_DNSConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Nameservers", &TaskSpec_ContainerSpec_DNSConfig::Nameservers),
        ::CDY::utils::json_field("Search", &TaskSpec_ContainerSpec_DNSConfig::Search),
        ::CDY::utils::json_field("Options", &TaskSpec_ContainerSpec_DNSConfig::Options)
    };
}

struct TaskSpec_ContainerSpec_Secrets_Item_File {
    std::optional<std::string> Name;
    std::optional<std::string> UID;
    std::optional<std::string> GID;
    std::optional<std::uint32_t> Mode;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_ContainerSpec_Secrets_Item_File>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &TaskSpec_ContainerSpec_Secrets_Item_File::Name),
        ::CDY::utils::json_field("UID", &TaskSpec_ContainerSpec_Secrets_Item_File::UID),
        ::CDY::utils::json_field("GID", &TaskSpec_ContainerSpec_Secrets_Item_File::GID),
        ::CDY::utils::json_field("Mode", &TaskSpec_ContainerSpec_Secrets_Item_File::Mode)
    };
}

struct TaskSpec_ContainerSpec_Secrets_Item {
    std::optional<::CDY::container_api::types::docker::TaskSpec_ContainerSpec_Secrets_Item_File> File;
    std::optional<std::string> SecretID;
    std::optional<std::string> SecretName;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_ContainerSpec_Secrets_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("File", &TaskSpec_ContainerSpec_Secrets_Item::File),
        ::CDY::utils::json_field("SecretID", &TaskSpec_ContainerSpec_Secrets_Item::SecretID),
        ::CDY::utils::json_field("SecretName", &TaskSpec_ContainerSpec_Secrets_Item::SecretName)
    };
}

struct TaskSpec_ContainerSpec_Configs_Item_File {
    std::optional<std::string> Name;
    std::optional<std::string> UID;
    std::optional<std::string> GID;
    std::optional<std::uint32_t> Mode;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_ContainerSpec_Configs_Item_File>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &TaskSpec_ContainerSpec_Configs_Item_File::Name),
        ::CDY::utils::json_field("UID", &TaskSpec_ContainerSpec_Configs_Item_File::UID),
        ::CDY::utils::json_field("GID", &TaskSpec_ContainerSpec_Configs_Item_File::GID),
        ::CDY::utils::json_field("Mode", &TaskSpec_ContainerSpec_Configs_Item_File::Mode)
    };
}

struct TaskSpec_ContainerSpec_Configs_Item_Runtime {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_ContainerSpec_Configs_Item_Runtime>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct TaskSpec_ContainerSpec_Configs_Item {
    std::optional<::CDY::container_api::types::docker::TaskSpec_ContainerSpec_Configs_Item_File> File;
    std::optional<::CDY::container_api::types::docker::TaskSpec_ContainerSpec_Configs_Item_Runtime> Runtime;
    std::optional<std::string> ConfigID;
    std::optional<std::string> ConfigName;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_ContainerSpec_Configs_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("File", &TaskSpec_ContainerSpec_Configs_Item::File),
        ::CDY::utils::json_field("Runtime", &TaskSpec_ContainerSpec_Configs_Item::Runtime),
        ::CDY::utils::json_field("ConfigID", &TaskSpec_ContainerSpec_Configs_Item::ConfigID),
        ::CDY::utils::json_field("ConfigName", &TaskSpec_ContainerSpec_Configs_Item::ConfigName)
    };
}

struct TaskSpec_ContainerSpec_Ulimits_Item {
    std::optional<std::string> Name;
    std::optional<std::int64_t> Soft;
    std::optional<std::int64_t> Hard;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_ContainerSpec_Ulimits_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &TaskSpec_ContainerSpec_Ulimits_Item::Name),
        ::CDY::utils::json_field("Soft", &TaskSpec_ContainerSpec_Ulimits_Item::Soft),
        ::CDY::utils::json_field("Hard", &TaskSpec_ContainerSpec_Ulimits_Item::Hard)
    };
}

struct TaskSpec_ContainerSpec {
    std::optional<std::string> Image;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::vector<std::string>> Command;
    std::optional<std::vector<std::string>> Args;
    std::optional<std::string> Hostname;
    std::optional<std::vector<std::string>> Env;
    std::optional<std::string> Dir;
    std::optional<std::string> User;
    std::optional<std::vector<std::string>> Groups;
    std::optional<::CDY::container_api::types::docker::TaskSpec_ContainerSpec_Privileges> Privileges;
    std::optional<bool> TTY;
    std::optional<bool> OpenStdin;
    std::optional<bool> ReadOnly;
    std::optional<std::vector<::CDY::container_api::types::docker::Mount>> Mounts;
    std::optional<std::string> StopSignal;
    std::optional<std::int64_t> StopGracePeriod;
    std::optional<::CDY::container_api::types::docker::HealthConfig> Healthcheck;
    std::optional<std::vector<std::string>> Hosts;
    std::optional<::CDY::container_api::types::docker::TaskSpec_ContainerSpec_DNSConfig> DNSConfig;
    std::optional<std::vector<::CDY::container_api::types::docker::TaskSpec_ContainerSpec_Secrets_Item>> Secrets;
    std::optional<std::int64_t> OomScoreAdj;
    std::optional<std::vector<::CDY::container_api::types::docker::TaskSpec_ContainerSpec_Configs_Item>> Configs;
    std::optional<std::string> Isolation;
    std::optional<bool> Init;
    std::optional<std::map<std::string, std::string>> Sysctls;
    std::optional<std::vector<std::string>> CapabilityAdd;
    std::optional<std::vector<std::string>> CapabilityDrop;
    std::optional<std::vector<::CDY::container_api::types::docker::TaskSpec_ContainerSpec_Ulimits_Item>> Ulimits;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_ContainerSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Image", &TaskSpec_ContainerSpec::Image),
        ::CDY::utils::json_field("Labels", &TaskSpec_ContainerSpec::Labels),
        ::CDY::utils::json_field("Command", &TaskSpec_ContainerSpec::Command),
        ::CDY::utils::json_field("Args", &TaskSpec_ContainerSpec::Args),
        ::CDY::utils::json_field("Hostname", &TaskSpec_ContainerSpec::Hostname),
        ::CDY::utils::json_field("Env", &TaskSpec_ContainerSpec::Env),
        ::CDY::utils::json_field("Dir", &TaskSpec_ContainerSpec::Dir),
        ::CDY::utils::json_field("User", &TaskSpec_ContainerSpec::User),
        ::CDY::utils::json_field("Groups", &TaskSpec_ContainerSpec::Groups),
        ::CDY::utils::json_field("Privileges", &TaskSpec_ContainerSpec::Privileges),
        ::CDY::utils::json_field("TTY", &TaskSpec_ContainerSpec::TTY),
        ::CDY::utils::json_field("OpenStdin", &TaskSpec_ContainerSpec::OpenStdin),
        ::CDY::utils::json_field("ReadOnly", &TaskSpec_ContainerSpec::ReadOnly),
        ::CDY::utils::json_field("Mounts", &TaskSpec_ContainerSpec::Mounts),
        ::CDY::utils::json_field("StopSignal", &TaskSpec_ContainerSpec::StopSignal),
        ::CDY::utils::json_field("StopGracePeriod", &TaskSpec_ContainerSpec::StopGracePeriod),
        ::CDY::utils::json_field("Healthcheck", &TaskSpec_ContainerSpec::Healthcheck),
        ::CDY::utils::json_field("Hosts", &TaskSpec_ContainerSpec::Hosts),
        ::CDY::utils::json_field("DNSConfig", &TaskSpec_ContainerSpec::DNSConfig),
        ::CDY::utils::json_field("Secrets", &TaskSpec_ContainerSpec::Secrets),
        ::CDY::utils::json_field("OomScoreAdj", &TaskSpec_ContainerSpec::OomScoreAdj),
        ::CDY::utils::json_field("Configs", &TaskSpec_ContainerSpec::Configs),
        ::CDY::utils::json_field("Isolation", &TaskSpec_ContainerSpec::Isolation),
        ::CDY::utils::json_field("Init", &TaskSpec_ContainerSpec::Init),
        ::CDY::utils::json_field("Sysctls", &TaskSpec_ContainerSpec::Sysctls),
        ::CDY::utils::json_field("CapabilityAdd", &TaskSpec_ContainerSpec::CapabilityAdd),
        ::CDY::utils::json_field("CapabilityDrop", &TaskSpec_ContainerSpec::CapabilityDrop),
        ::CDY::utils::json_field("Ulimits", &TaskSpec_ContainerSpec::Ulimits)
    };
}

struct TaskSpec_NetworkAttachmentSpec {
    std::optional<std::string> ContainerID;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_NetworkAttachmentSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ContainerID", &TaskSpec_NetworkAttachmentSpec::ContainerID)
    };
}

struct TaskSpec_Resources {
    std::optional<::CDY::container_api::types::docker::Limit> Limits;
    std::optional<::CDY::container_api::types::docker::ResourceObject> Reservations;
    std::optional<std::int64_t> SwapBytes;
    std::optional<std::int64_t> MemorySwappiness;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_Resources>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Limits", &TaskSpec_Resources::Limits),
        ::CDY::utils::json_field("Reservations", &TaskSpec_Resources::Reservations),
        ::CDY::utils::json_field("SwapBytes", &TaskSpec_Resources::SwapBytes),
        ::CDY::utils::json_field("MemorySwappiness", &TaskSpec_Resources::MemorySwappiness)
    };
}

struct TaskSpec_RestartPolicy {
    std::optional<std::string> Condition;
    std::optional<std::int64_t> Delay;
    std::optional<std::int64_t> MaxAttempts;
    std::optional<std::int64_t> Window;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_RestartPolicy>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Condition", &TaskSpec_RestartPolicy::Condition),
        ::CDY::utils::json_field("Delay", &TaskSpec_RestartPolicy::Delay),
        ::CDY::utils::json_field("MaxAttempts", &TaskSpec_RestartPolicy::MaxAttempts),
        ::CDY::utils::json_field("Window", &TaskSpec_RestartPolicy::Window)
    };
}

struct TaskSpec_Placement_Preferences_Item_Spread {
    std::optional<std::string> SpreadDescriptor;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_Placement_Preferences_Item_Spread>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("SpreadDescriptor", &TaskSpec_Placement_Preferences_Item_Spread::SpreadDescriptor)
    };
}

struct TaskSpec_Placement_Preferences_Item {
    std::optional<::CDY::container_api::types::docker::TaskSpec_Placement_Preferences_Item_Spread> Spread;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_Placement_Preferences_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Spread", &TaskSpec_Placement_Preferences_Item::Spread)
    };
}

struct TaskSpec_Placement {
    std::optional<std::vector<std::string>> Constraints;
    std::optional<std::vector<::CDY::container_api::types::docker::TaskSpec_Placement_Preferences_Item>> Preferences;
    std::optional<std::int64_t> MaxReplicas;
    std::optional<std::vector<::CDY::container_api::types::docker::Platform>> Platforms;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_Placement>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Constraints", &TaskSpec_Placement::Constraints),
        ::CDY::utils::json_field("Preferences", &TaskSpec_Placement::Preferences),
        ::CDY::utils::json_field("MaxReplicas", &TaskSpec_Placement::MaxReplicas),
        ::CDY::utils::json_field("Platforms", &TaskSpec_Placement::Platforms)
    };
}

struct NetworkAttachmentConfig {
    std::optional<std::string> Target;
    std::optional<std::vector<std::string>> Aliases;
    std::optional<std::map<std::string, std::string>> DriverOpts;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkAttachmentConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Target", &NetworkAttachmentConfig::Target),
        ::CDY::utils::json_field("Aliases", &NetworkAttachmentConfig::Aliases),
        ::CDY::utils::json_field("DriverOpts", &NetworkAttachmentConfig::DriverOpts)
    };
}

struct TaskSpec_LogDriver {
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Options;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec_LogDriver>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &TaskSpec_LogDriver::Name),
        ::CDY::utils::json_field("Options", &TaskSpec_LogDriver::Options)
    };
}

struct TaskSpec {
    std::optional<::CDY::container_api::types::docker::TaskSpec_PluginSpec> PluginSpec;
    std::optional<::CDY::container_api::types::docker::TaskSpec_ContainerSpec> ContainerSpec;
    std::optional<::CDY::container_api::types::docker::TaskSpec_NetworkAttachmentSpec> NetworkAttachmentSpec;
    std::optional<::CDY::container_api::types::docker::TaskSpec_Resources> Resources;
    std::optional<::CDY::container_api::types::docker::TaskSpec_RestartPolicy> RestartPolicy;
    std::optional<::CDY::container_api::types::docker::TaskSpec_Placement> Placement;
    std::optional<std::uint64_t> ForceUpdate;
    std::optional<std::string> Runtime;
    std::optional<std::vector<::CDY::container_api::types::docker::NetworkAttachmentConfig>> Networks;
    std::optional<::CDY::container_api::types::docker::TaskSpec_LogDriver> LogDriver;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("PluginSpec", &TaskSpec::PluginSpec),
        ::CDY::utils::json_field("ContainerSpec", &TaskSpec::ContainerSpec),
        ::CDY::utils::json_field("NetworkAttachmentSpec", &TaskSpec::NetworkAttachmentSpec),
        ::CDY::utils::json_field("Resources", &TaskSpec::Resources),
        ::CDY::utils::json_field("RestartPolicy", &TaskSpec::RestartPolicy),
        ::CDY::utils::json_field("Placement", &TaskSpec::Placement),
        ::CDY::utils::json_field("ForceUpdate", &TaskSpec::ForceUpdate),
        ::CDY::utils::json_field("Runtime", &TaskSpec::Runtime),
        ::CDY::utils::json_field("Networks", &TaskSpec::Networks),
        ::CDY::utils::json_field("LogDriver", &TaskSpec::LogDriver)
    };
}

struct ContainerStatus {
    std::optional<std::string> ContainerID;
    std::optional<std::int64_t> PID;
    std::optional<std::int64_t> ExitCode;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerStatus>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ContainerID", &ContainerStatus::ContainerID),
        ::CDY::utils::json_field("PID", &ContainerStatus::PID),
        ::CDY::utils::json_field("ExitCode", &ContainerStatus::ExitCode)
    };
}

struct EndpointPortConfig {
    std::optional<std::string> Name;
    std::optional<std::string> Protocol;
    std::optional<std::int64_t> TargetPort;
    std::optional<std::int64_t> PublishedPort;
    std::optional<std::string> PublishMode;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<EndpointPortConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &EndpointPortConfig::Name),
        ::CDY::utils::json_field("Protocol", &EndpointPortConfig::Protocol),
        ::CDY::utils::json_field("TargetPort", &EndpointPortConfig::TargetPort),
        ::CDY::utils::json_field("PublishedPort", &EndpointPortConfig::PublishedPort),
        ::CDY::utils::json_field("PublishMode", &EndpointPortConfig::PublishMode)
    };
}

struct PortStatus {
    std::optional<std::vector<::CDY::container_api::types::docker::EndpointPortConfig>> Ports;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PortStatus>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Ports", &PortStatus::Ports)
    };
}

struct TaskStatus {
    std::optional<std::string> Timestamp;
    std::optional<std::string> State;
    std::optional<std::string> Message;
    std::optional<std::string> Err;
    std::optional<::CDY::container_api::types::docker::ContainerStatus> ContainerStatus;
    std::optional<::CDY::container_api::types::docker::PortStatus> PortStatus;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<TaskStatus>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Timestamp", &TaskStatus::Timestamp),
        ::CDY::utils::json_field("State", &TaskStatus::State),
        ::CDY::utils::json_field("Message", &TaskStatus::Message),
        ::CDY::utils::json_field("Err", &TaskStatus::Err),
        ::CDY::utils::json_field("ContainerStatus", &TaskStatus::ContainerStatus),
        ::CDY::utils::json_field("PortStatus", &TaskStatus::PortStatus)
    };
}

struct NetworkAttachment {
    std::optional<::CDY::container_api::types::docker::Network> Network;
    std::optional<std::vector<std::string>> Addresses;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkAttachment>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Network", &NetworkAttachment::Network),
        ::CDY::utils::json_field("Addresses", &NetworkAttachment::Addresses)
    };
}

struct Task {
    std::optional<std::string> ID;
    std::optional<::CDY::container_api::types::docker::ObjectVersion> Version;
    std::optional<std::string> CreatedAt;
    std::optional<std::string> UpdatedAt;
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<::CDY::container_api::types::docker::TaskSpec> Spec;
    std::optional<std::string> ServiceID;
    std::optional<std::int64_t> Slot;
    std::optional<std::string> NodeID;
    std::optional<std::vector<::CDY::container_api::types::docker::GenericResources_Item>> AssignedGenericResources;
    std::optional<::CDY::container_api::types::docker::TaskStatus> Status;
    std::optional<std::string> DesiredState;
    std::optional<::CDY::container_api::types::docker::ObjectVersion> JobIteration;
    std::optional<std::vector<::CDY::container_api::types::docker::NetworkAttachment>> NetworksAttachments;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Task>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &Task::ID),
        ::CDY::utils::json_field("Version", &Task::Version),
        ::CDY::utils::json_field("CreatedAt", &Task::CreatedAt),
        ::CDY::utils::json_field("UpdatedAt", &Task::UpdatedAt),
        ::CDY::utils::json_field("Name", &Task::Name),
        ::CDY::utils::json_field("Labels", &Task::Labels),
        ::CDY::utils::json_field("Spec", &Task::Spec),
        ::CDY::utils::json_field("ServiceID", &Task::ServiceID),
        ::CDY::utils::json_field("Slot", &Task::Slot),
        ::CDY::utils::json_field("NodeID", &Task::NodeID),
        ::CDY::utils::json_field("AssignedGenericResources", &Task::AssignedGenericResources),
        ::CDY::utils::json_field("Status", &Task::Status),
        ::CDY::utils::json_field("DesiredState", &Task::DesiredState),
        ::CDY::utils::json_field("JobIteration", &Task::JobIteration),
        ::CDY::utils::json_field("NetworksAttachments", &Task::NetworksAttachments)
    };
}

struct ServiceSpec_Mode_Replicated {
    std::optional<std::int64_t> Replicas;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceSpec_Mode_Replicated>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Replicas", &ServiceSpec_Mode_Replicated::Replicas)
    };
}

struct ServiceSpec_Mode_Global {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceSpec_Mode_Global>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct ServiceSpec_Mode_ReplicatedJob {
    std::optional<std::int64_t> MaxConcurrent;
    std::optional<std::int64_t> TotalCompletions;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceSpec_Mode_ReplicatedJob>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("MaxConcurrent", &ServiceSpec_Mode_ReplicatedJob::MaxConcurrent),
        ::CDY::utils::json_field("TotalCompletions", &ServiceSpec_Mode_ReplicatedJob::TotalCompletions)
    };
}

struct ServiceSpec_Mode_GlobalJob {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceSpec_Mode_GlobalJob>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct ServiceSpec_Mode {
    std::optional<::CDY::container_api::types::docker::ServiceSpec_Mode_Replicated> Replicated;
    std::optional<::CDY::container_api::types::docker::ServiceSpec_Mode_Global> Global;
    std::optional<::CDY::container_api::types::docker::ServiceSpec_Mode_ReplicatedJob> ReplicatedJob;
    std::optional<::CDY::container_api::types::docker::ServiceSpec_Mode_GlobalJob> GlobalJob;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceSpec_Mode>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Replicated", &ServiceSpec_Mode::Replicated),
        ::CDY::utils::json_field("Global", &ServiceSpec_Mode::Global),
        ::CDY::utils::json_field("ReplicatedJob", &ServiceSpec_Mode::ReplicatedJob),
        ::CDY::utils::json_field("GlobalJob", &ServiceSpec_Mode::GlobalJob)
    };
}

struct ServiceSpec_UpdateConfig {
    std::optional<std::int64_t> Parallelism;
    std::optional<std::int64_t> Delay;
    std::optional<std::string> FailureAction;
    std::optional<std::int64_t> Monitor;
    std::optional<double> MaxFailureRatio;
    std::optional<std::string> Order;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceSpec_UpdateConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Parallelism", &ServiceSpec_UpdateConfig::Parallelism),
        ::CDY::utils::json_field("Delay", &ServiceSpec_UpdateConfig::Delay),
        ::CDY::utils::json_field("FailureAction", &ServiceSpec_UpdateConfig::FailureAction),
        ::CDY::utils::json_field("Monitor", &ServiceSpec_UpdateConfig::Monitor),
        ::CDY::utils::json_field("MaxFailureRatio", &ServiceSpec_UpdateConfig::MaxFailureRatio),
        ::CDY::utils::json_field("Order", &ServiceSpec_UpdateConfig::Order)
    };
}

struct ServiceSpec_RollbackConfig {
    std::optional<std::int64_t> Parallelism;
    std::optional<std::int64_t> Delay;
    std::optional<std::string> FailureAction;
    std::optional<std::int64_t> Monitor;
    std::optional<double> MaxFailureRatio;
    std::optional<std::string> Order;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceSpec_RollbackConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Parallelism", &ServiceSpec_RollbackConfig::Parallelism),
        ::CDY::utils::json_field("Delay", &ServiceSpec_RollbackConfig::Delay),
        ::CDY::utils::json_field("FailureAction", &ServiceSpec_RollbackConfig::FailureAction),
        ::CDY::utils::json_field("Monitor", &ServiceSpec_RollbackConfig::Monitor),
        ::CDY::utils::json_field("MaxFailureRatio", &ServiceSpec_RollbackConfig::MaxFailureRatio),
        ::CDY::utils::json_field("Order", &ServiceSpec_RollbackConfig::Order)
    };
}

struct EndpointSpec {
    std::optional<std::string> Mode;
    std::optional<std::vector<::CDY::container_api::types::docker::EndpointPortConfig>> Ports;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<EndpointSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Mode", &EndpointSpec::Mode),
        ::CDY::utils::json_field("Ports", &EndpointSpec::Ports)
    };
}

struct ServiceSpec {
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<::CDY::container_api::types::docker::TaskSpec> TaskTemplate;
    std::optional<::CDY::container_api::types::docker::ServiceSpec_Mode> Mode;
    std::optional<::CDY::container_api::types::docker::ServiceSpec_UpdateConfig> UpdateConfig;
    std::optional<::CDY::container_api::types::docker::ServiceSpec_RollbackConfig> RollbackConfig;
    std::optional<std::vector<::CDY::container_api::types::docker::NetworkAttachmentConfig>> Networks;
    std::optional<::CDY::container_api::types::docker::EndpointSpec> EndpointSpec;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &ServiceSpec::Name),
        ::CDY::utils::json_field("Labels", &ServiceSpec::Labels),
        ::CDY::utils::json_field("TaskTemplate", &ServiceSpec::TaskTemplate),
        ::CDY::utils::json_field("Mode", &ServiceSpec::Mode),
        ::CDY::utils::json_field("UpdateConfig", &ServiceSpec::UpdateConfig),
        ::CDY::utils::json_field("RollbackConfig", &ServiceSpec::RollbackConfig),
        ::CDY::utils::json_field("Networks", &ServiceSpec::Networks),
        ::CDY::utils::json_field("EndpointSpec", &ServiceSpec::EndpointSpec)
    };
}

struct Service_Endpoint_VirtualIPs_Item {
    std::optional<std::string> NetworkID;
    std::optional<std::string> Addr;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Service_Endpoint_VirtualIPs_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("NetworkID", &Service_Endpoint_VirtualIPs_Item::NetworkID),
        ::CDY::utils::json_field("Addr", &Service_Endpoint_VirtualIPs_Item::Addr)
    };
}

struct Service_Endpoint {
    std::optional<::CDY::container_api::types::docker::EndpointSpec> Spec;
    std::optional<std::vector<::CDY::container_api::types::docker::EndpointPortConfig>> Ports;
    std::optional<std::vector<::CDY::container_api::types::docker::Service_Endpoint_VirtualIPs_Item>> VirtualIPs;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Service_Endpoint>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Spec", &Service_Endpoint::Spec),
        ::CDY::utils::json_field("Ports", &Service_Endpoint::Ports),
        ::CDY::utils::json_field("VirtualIPs", &Service_Endpoint::VirtualIPs)
    };
}

struct Service_UpdateStatus {
    std::optional<std::string> State;
    std::optional<std::string> StartedAt;
    std::optional<std::string> CompletedAt;
    std::optional<std::string> Message;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Service_UpdateStatus>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("State", &Service_UpdateStatus::State),
        ::CDY::utils::json_field("StartedAt", &Service_UpdateStatus::StartedAt),
        ::CDY::utils::json_field("CompletedAt", &Service_UpdateStatus::CompletedAt),
        ::CDY::utils::json_field("Message", &Service_UpdateStatus::Message)
    };
}

struct Service_ServiceStatus {
    std::optional<std::uint64_t> RunningTasks;
    std::optional<std::uint64_t> DesiredTasks;
    std::optional<std::uint64_t> CompletedTasks;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Service_ServiceStatus>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("RunningTasks", &Service_ServiceStatus::RunningTasks),
        ::CDY::utils::json_field("DesiredTasks", &Service_ServiceStatus::DesiredTasks),
        ::CDY::utils::json_field("CompletedTasks", &Service_ServiceStatus::CompletedTasks)
    };
}

struct Service_JobStatus {
    std::optional<::CDY::container_api::types::docker::ObjectVersion> JobIteration;
    std::optional<std::string> LastExecution;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Service_JobStatus>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("JobIteration", &Service_JobStatus::JobIteration),
        ::CDY::utils::json_field("LastExecution", &Service_JobStatus::LastExecution)
    };
}

struct Service {
    std::optional<std::string> ID;
    std::optional<::CDY::container_api::types::docker::ObjectVersion> Version;
    std::optional<std::string> CreatedAt;
    std::optional<std::string> UpdatedAt;
    std::optional<::CDY::container_api::types::docker::ServiceSpec> Spec;
    std::optional<::CDY::container_api::types::docker::ServiceSpec> PreviousSpec;
    std::optional<::CDY::container_api::types::docker::Service_Endpoint> Endpoint;
    std::optional<::CDY::container_api::types::docker::Service_UpdateStatus> UpdateStatus;
    std::optional<::CDY::container_api::types::docker::Service_ServiceStatus> ServiceStatus;
    std::optional<::CDY::container_api::types::docker::Service_JobStatus> JobStatus;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Service>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &Service::ID),
        ::CDY::utils::json_field("Version", &Service::Version),
        ::CDY::utils::json_field("CreatedAt", &Service::CreatedAt),
        ::CDY::utils::json_field("UpdatedAt", &Service::UpdatedAt),
        ::CDY::utils::json_field("Spec", &Service::Spec),
        ::CDY::utils::json_field("PreviousSpec", &Service::PreviousSpec),
        ::CDY::utils::json_field("Endpoint", &Service::Endpoint),
        ::CDY::utils::json_field("UpdateStatus", &Service::UpdateStatus),
        ::CDY::utils::json_field("ServiceStatus", &Service::ServiceStatus),
        ::CDY::utils::json_field("JobStatus", &Service::JobStatus)
    };
}

struct ImageDeleteResponseItem {
    std::optional<std::string> Untagged;
    std::optional<std::string> Deleted;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageDeleteResponseItem>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Untagged", &ImageDeleteResponseItem::Untagged),
        ::CDY::utils::json_field("Deleted", &ImageDeleteResponseItem::Deleted)
    };
}

struct ServiceCreateResponse {
    std::optional<std::string> ID;
    std::optional<std::vector<std::string>> Warnings;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceCreateResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &ServiceCreateResponse::ID),
        ::CDY::utils::json_field("Warnings", &ServiceCreateResponse::Warnings)
    };
}

struct ServiceUpdateResponse {
    std::optional<std::vector<std::string>> Warnings;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceUpdateResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Warnings", &ServiceUpdateResponse::Warnings)
    };
}

struct ContainerState {
    std::optional<std::string> Status;
    std::optional<bool> Running;
    std::optional<bool> Paused;
    std::optional<bool> Restarting;
    std::optional<bool> OOMKilled;
    std::optional<bool> Dead;
    std::optional<std::int64_t> Pid;
    std::optional<std::int64_t> ExitCode;
    std::optional<std::string> Error;
    std::optional<std::string> StartedAt;
    std::optional<std::string> FinishedAt;
    std::optional<::CDY::container_api::types::docker::Health> Health;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerState>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Status", &ContainerState::Status),
        ::CDY::utils::json_field("Running", &ContainerState::Running),
        ::CDY::utils::json_field("Paused", &ContainerState::Paused),
        ::CDY::utils::json_field("Restarting", &ContainerState::Restarting),
        ::CDY::utils::json_field("OOMKilled", &ContainerState::OOMKilled),
        ::CDY::utils::json_field("Dead", &ContainerState::Dead),
        ::CDY::utils::json_field("Pid", &ContainerState::Pid),
        ::CDY::utils::json_field("ExitCode", &ContainerState::ExitCode),
        ::CDY::utils::json_field("Error", &ContainerState::Error),
        ::CDY::utils::json_field("StartedAt", &ContainerState::StartedAt),
        ::CDY::utils::json_field("FinishedAt", &ContainerState::FinishedAt),
        ::CDY::utils::json_field("Health", &ContainerState::Health)
    };
}

struct ContainerInspectResponse {
    std::optional<std::string> Id;
    std::optional<std::string> Created;
    std::optional<std::string> Path;
    std::optional<std::vector<std::string>> Args;
    std::optional<::CDY::container_api::types::docker::ContainerState> State;
    std::optional<std::string> Image;
    std::optional<std::string> ResolvConfPath;
    std::optional<std::string> HostnamePath;
    std::optional<std::string> HostsPath;
    std::optional<std::string> LogPath;
    std::optional<std::string> Name;
    std::optional<std::int64_t> RestartCount;
    std::optional<std::string> Driver;
    std::optional<std::string> Platform;
    std::optional<::CDY::container_api::types::docker::OCIDescriptor> ImageManifestDescriptor;
    std::optional<std::string> MountLabel;
    std::optional<std::string> ProcessLabel;
    std::optional<std::string> AppArmorProfile;
    std::optional<std::vector<std::string>> ExecIDs;
    std::optional<::CDY::container_api::types::docker::HostConfig> HostConfig;
    std::optional<::CDY::container_api::types::docker::DriverData> GraphDriver;
    std::optional<::CDY::container_api::types::docker::Storage> Storage;
    std::optional<std::int64_t> SizeRw;
    std::optional<std::int64_t> SizeRootFs;
    std::optional<std::vector<::CDY::container_api::types::docker::MountPoint>> Mounts;
    std::optional<::CDY::container_api::types::docker::ContainerConfig> Config;
    std::optional<::CDY::container_api::types::docker::NetworkSettings> NetworkSettings;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerInspectResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &ContainerInspectResponse::Id),
        ::CDY::utils::json_field("Created", &ContainerInspectResponse::Created),
        ::CDY::utils::json_field("Path", &ContainerInspectResponse::Path),
        ::CDY::utils::json_field("Args", &ContainerInspectResponse::Args),
        ::CDY::utils::json_field("State", &ContainerInspectResponse::State),
        ::CDY::utils::json_field("Image", &ContainerInspectResponse::Image),
        ::CDY::utils::json_field("ResolvConfPath", &ContainerInspectResponse::ResolvConfPath),
        ::CDY::utils::json_field("HostnamePath", &ContainerInspectResponse::HostnamePath),
        ::CDY::utils::json_field("HostsPath", &ContainerInspectResponse::HostsPath),
        ::CDY::utils::json_field("LogPath", &ContainerInspectResponse::LogPath),
        ::CDY::utils::json_field("Name", &ContainerInspectResponse::Name),
        ::CDY::utils::json_field("RestartCount", &ContainerInspectResponse::RestartCount),
        ::CDY::utils::json_field("Driver", &ContainerInspectResponse::Driver),
        ::CDY::utils::json_field("Platform", &ContainerInspectResponse::Platform),
        ::CDY::utils::json_field("ImageManifestDescriptor", &ContainerInspectResponse::ImageManifestDescriptor),
        ::CDY::utils::json_field("MountLabel", &ContainerInspectResponse::MountLabel),
        ::CDY::utils::json_field("ProcessLabel", &ContainerInspectResponse::ProcessLabel),
        ::CDY::utils::json_field("AppArmorProfile", &ContainerInspectResponse::AppArmorProfile),
        ::CDY::utils::json_field("ExecIDs", &ContainerInspectResponse::ExecIDs),
        ::CDY::utils::json_field("HostConfig", &ContainerInspectResponse::HostConfig),
        ::CDY::utils::json_field("GraphDriver", &ContainerInspectResponse::GraphDriver),
        ::CDY::utils::json_field("Storage", &ContainerInspectResponse::Storage),
        ::CDY::utils::json_field("SizeRw", &ContainerInspectResponse::SizeRw),
        ::CDY::utils::json_field("SizeRootFs", &ContainerInspectResponse::SizeRootFs),
        ::CDY::utils::json_field("Mounts", &ContainerInspectResponse::Mounts),
        ::CDY::utils::json_field("Config", &ContainerInspectResponse::Config),
        ::CDY::utils::json_field("NetworkSettings", &ContainerInspectResponse::NetworkSettings)
    };
}

struct ContainerSummary_HostConfig {
    std::optional<std::string> NetworkMode;
    std::optional<std::map<std::string, std::string>> Annotations;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerSummary_HostConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("NetworkMode", &ContainerSummary_HostConfig::NetworkMode),
        ::CDY::utils::json_field("Annotations", &ContainerSummary_HostConfig::Annotations)
    };
}

struct ContainerSummary_NetworkSettings {
    std::optional<std::map<std::string, ::CDY::container_api::types::docker::EndpointSettings>> Networks;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerSummary_NetworkSettings>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Networks", &ContainerSummary_NetworkSettings::Networks)
    };
}

struct ContainerSummary_Health {
    std::optional<std::string> Status;
    std::optional<std::int64_t> FailingStreak;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerSummary_Health>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Status", &ContainerSummary_Health::Status),
        ::CDY::utils::json_field("FailingStreak", &ContainerSummary_Health::FailingStreak)
    };
}

struct ContainerSummary {
    std::optional<std::string> Id;
    std::optional<std::vector<std::string>> Names;
    std::optional<std::string> Image;
    std::optional<std::string> ImageID;
    std::optional<::CDY::container_api::types::docker::OCIDescriptor> ImageManifestDescriptor;
    std::optional<std::string> Command;
    std::optional<std::int64_t> Created;
    std::optional<std::vector<::CDY::container_api::types::docker::PortSummary>> Ports;
    std::optional<std::int64_t> SizeRw;
    std::optional<std::int64_t> SizeRootFs;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> State;
    std::optional<std::string> Status;
    std::optional<::CDY::container_api::types::docker::ContainerSummary_HostConfig> HostConfig;
    std::optional<::CDY::container_api::types::docker::ContainerSummary_NetworkSettings> NetworkSettings;
    std::optional<std::vector<::CDY::container_api::types::docker::MountPoint>> Mounts;
    std::optional<::CDY::container_api::types::docker::ContainerSummary_Health> Health;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerSummary>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &ContainerSummary::Id),
        ::CDY::utils::json_field("Names", &ContainerSummary::Names),
        ::CDY::utils::json_field("Image", &ContainerSummary::Image),
        ::CDY::utils::json_field("ImageID", &ContainerSummary::ImageID),
        ::CDY::utils::json_field("ImageManifestDescriptor", &ContainerSummary::ImageManifestDescriptor),
        ::CDY::utils::json_field("Command", &ContainerSummary::Command),
        ::CDY::utils::json_field("Created", &ContainerSummary::Created),
        ::CDY::utils::json_field("Ports", &ContainerSummary::Ports),
        ::CDY::utils::json_field("SizeRw", &ContainerSummary::SizeRw),
        ::CDY::utils::json_field("SizeRootFs", &ContainerSummary::SizeRootFs),
        ::CDY::utils::json_field("Labels", &ContainerSummary::Labels),
        ::CDY::utils::json_field("State", &ContainerSummary::State),
        ::CDY::utils::json_field("Status", &ContainerSummary::Status),
        ::CDY::utils::json_field("HostConfig", &ContainerSummary::HostConfig),
        ::CDY::utils::json_field("NetworkSettings", &ContainerSummary::NetworkSettings),
        ::CDY::utils::json_field("Mounts", &ContainerSummary::Mounts),
        ::CDY::utils::json_field("Health", &ContainerSummary::Health)
    };
}

struct ContainersDiskUsage {
    std::optional<std::int64_t> ActiveCount;
    std::optional<std::int64_t> TotalCount;
    std::optional<std::int64_t> Reclaimable;
    std::optional<std::int64_t> TotalSize;
    std::optional<std::vector<::CDY::container_api::types::docker::ContainerSummary>> Items;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainersDiskUsage>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ActiveCount", &ContainersDiskUsage::ActiveCount),
        ::CDY::utils::json_field("TotalCount", &ContainersDiskUsage::TotalCount),
        ::CDY::utils::json_field("Reclaimable", &ContainersDiskUsage::Reclaimable),
        ::CDY::utils::json_field("TotalSize", &ContainersDiskUsage::TotalSize),
        ::CDY::utils::json_field("Items", &ContainersDiskUsage::Items)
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

struct SecretSpec {
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> Data;
    std::optional<::CDY::container_api::types::docker::Driver> Driver;
    std::optional<::CDY::container_api::types::docker::Driver> Templating;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SecretSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &SecretSpec::Name),
        ::CDY::utils::json_field("Labels", &SecretSpec::Labels),
        ::CDY::utils::json_field("Data", &SecretSpec::Data),
        ::CDY::utils::json_field("Driver", &SecretSpec::Driver),
        ::CDY::utils::json_field("Templating", &SecretSpec::Templating)
    };
}

struct Secret {
    std::optional<std::string> ID;
    std::optional<::CDY::container_api::types::docker::ObjectVersion> Version;
    std::optional<std::string> CreatedAt;
    std::optional<std::string> UpdatedAt;
    std::optional<::CDY::container_api::types::docker::SecretSpec> Spec;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Secret>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &Secret::ID),
        ::CDY::utils::json_field("Version", &Secret::Version),
        ::CDY::utils::json_field("CreatedAt", &Secret::CreatedAt),
        ::CDY::utils::json_field("UpdatedAt", &Secret::UpdatedAt),
        ::CDY::utils::json_field("Spec", &Secret::Spec)
    };
}

struct ConfigSpec {
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> Data;
    std::optional<::CDY::container_api::types::docker::Driver> Templating;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ConfigSpec>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &ConfigSpec::Name),
        ::CDY::utils::json_field("Labels", &ConfigSpec::Labels),
        ::CDY::utils::json_field("Data", &ConfigSpec::Data),
        ::CDY::utils::json_field("Templating", &ConfigSpec::Templating)
    };
}

struct Config {
    std::optional<std::string> ID;
    std::optional<::CDY::container_api::types::docker::ObjectVersion> Version;
    std::optional<std::string> CreatedAt;
    std::optional<std::string> UpdatedAt;
    std::optional<::CDY::container_api::types::docker::ConfigSpec> Spec;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Config>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &Config::ID),
        ::CDY::utils::json_field("Version", &Config::Version),
        ::CDY::utils::json_field("CreatedAt", &Config::CreatedAt),
        ::CDY::utils::json_field("UpdatedAt", &Config::UpdatedAt),
        ::CDY::utils::json_field("Spec", &Config::Spec)
    };
}

struct ContainerCreateResponse {
    std::optional<std::string> Id;
    std::optional<std::vector<std::string>> Warnings;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerCreateResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Id", &ContainerCreateResponse::Id),
        ::CDY::utils::json_field("Warnings", &ContainerCreateResponse::Warnings)
    };
}

struct ContainerUpdateResponse {
    std::optional<std::vector<std::string>> Warnings;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerUpdateResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Warnings", &ContainerUpdateResponse::Warnings)
    };
}

struct ContainerCPUUsage {
    std::optional<std::uint64_t> total_usage;
    std::optional<std::vector<std::uint64_t>> percpu_usage;
    std::optional<std::uint64_t> usage_in_kernelmode;
    std::optional<std::uint64_t> usage_in_usermode;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerCPUUsage>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("total_usage", &ContainerCPUUsage::total_usage),
        ::CDY::utils::json_field("percpu_usage", &ContainerCPUUsage::percpu_usage),
        ::CDY::utils::json_field("usage_in_kernelmode", &ContainerCPUUsage::usage_in_kernelmode),
        ::CDY::utils::json_field("usage_in_usermode", &ContainerCPUUsage::usage_in_usermode)
    };
}

struct ContainerThrottlingData {
    std::optional<std::uint64_t> periods;
    std::optional<std::uint64_t> throttled_periods;
    std::optional<std::uint64_t> throttled_time;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerThrottlingData>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("periods", &ContainerThrottlingData::periods),
        ::CDY::utils::json_field("throttled_periods", &ContainerThrottlingData::throttled_periods),
        ::CDY::utils::json_field("throttled_time", &ContainerThrottlingData::throttled_time)
    };
}

struct ContainerCPUStats {
    std::optional<::CDY::container_api::types::docker::ContainerCPUUsage> cpu_usage;
    std::optional<std::uint64_t> system_cpu_usage;
    std::optional<std::uint32_t> online_cpus;
    std::optional<::CDY::container_api::types::docker::ContainerThrottlingData> throttling_data;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerCPUStats>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("cpu_usage", &ContainerCPUStats::cpu_usage),
        ::CDY::utils::json_field("system_cpu_usage", &ContainerCPUStats::system_cpu_usage),
        ::CDY::utils::json_field("online_cpus", &ContainerCPUStats::online_cpus),
        ::CDY::utils::json_field("throttling_data", &ContainerCPUStats::throttling_data)
    };
}

struct ContainerMemoryStats {
    std::optional<std::uint64_t> usage;
    std::optional<std::uint64_t> max_usage;
    std::optional<std::map<std::string, std::uint64_t>> stats;
    std::optional<std::uint64_t> failcnt;
    std::optional<std::uint64_t> limit;
    std::optional<std::uint64_t> commitbytes;
    std::optional<std::uint64_t> commitpeakbytes;
    std::optional<std::uint64_t> privateworkingset;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerMemoryStats>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("usage", &ContainerMemoryStats::usage),
        ::CDY::utils::json_field("max_usage", &ContainerMemoryStats::max_usage),
        ::CDY::utils::json_field("stats", &ContainerMemoryStats::stats),
        ::CDY::utils::json_field("failcnt", &ContainerMemoryStats::failcnt),
        ::CDY::utils::json_field("limit", &ContainerMemoryStats::limit),
        ::CDY::utils::json_field("commitbytes", &ContainerMemoryStats::commitbytes),
        ::CDY::utils::json_field("commitpeakbytes", &ContainerMemoryStats::commitpeakbytes),
        ::CDY::utils::json_field("privateworkingset", &ContainerMemoryStats::privateworkingset)
    };
}

struct ContainerNetworkStats {
    std::optional<std::uint64_t> rx_bytes;
    std::optional<std::uint64_t> rx_packets;
    std::optional<std::uint64_t> rx_errors;
    std::optional<std::uint64_t> rx_dropped;
    std::optional<std::uint64_t> tx_bytes;
    std::optional<std::uint64_t> tx_packets;
    std::optional<std::uint64_t> tx_errors;
    std::optional<std::uint64_t> tx_dropped;
    std::optional<std::string> endpoint_id;
    std::optional<std::string> instance_id;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerNetworkStats>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("rx_bytes", &ContainerNetworkStats::rx_bytes),
        ::CDY::utils::json_field("rx_packets", &ContainerNetworkStats::rx_packets),
        ::CDY::utils::json_field("rx_errors", &ContainerNetworkStats::rx_errors),
        ::CDY::utils::json_field("rx_dropped", &ContainerNetworkStats::rx_dropped),
        ::CDY::utils::json_field("tx_bytes", &ContainerNetworkStats::tx_bytes),
        ::CDY::utils::json_field("tx_packets", &ContainerNetworkStats::tx_packets),
        ::CDY::utils::json_field("tx_errors", &ContainerNetworkStats::tx_errors),
        ::CDY::utils::json_field("tx_dropped", &ContainerNetworkStats::tx_dropped),
        ::CDY::utils::json_field("endpoint_id", &ContainerNetworkStats::endpoint_id),
        ::CDY::utils::json_field("instance_id", &ContainerNetworkStats::instance_id)
    };
}

struct ContainerPidsStats {
    std::optional<std::uint64_t> current;
    std::optional<std::uint64_t> limit;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerPidsStats>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("current", &ContainerPidsStats::current),
        ::CDY::utils::json_field("limit", &ContainerPidsStats::limit)
    };
}

struct ContainerBlkioStatEntry {
    std::optional<std::uint64_t> major;
    std::optional<std::uint64_t> minor;
    std::optional<std::string> op;
    std::optional<std::uint64_t> value;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerBlkioStatEntry>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("major", &ContainerBlkioStatEntry::major),
        ::CDY::utils::json_field("minor", &ContainerBlkioStatEntry::minor),
        ::CDY::utils::json_field("op", &ContainerBlkioStatEntry::op),
        ::CDY::utils::json_field("value", &ContainerBlkioStatEntry::value)
    };
}

struct ContainerBlkioStats {
    std::optional<std::vector<::CDY::container_api::types::docker::ContainerBlkioStatEntry>> io_service_bytes_recursive;
    std::optional<std::vector<::CDY::container_api::types::docker::ContainerBlkioStatEntry>> io_serviced_recursive;
    std::optional<std::vector<::CDY::container_api::types::docker::ContainerBlkioStatEntry>> io_queue_recursive;
    std::optional<std::vector<::CDY::container_api::types::docker::ContainerBlkioStatEntry>> io_service_time_recursive;
    std::optional<std::vector<::CDY::container_api::types::docker::ContainerBlkioStatEntry>> io_wait_time_recursive;
    std::optional<std::vector<::CDY::container_api::types::docker::ContainerBlkioStatEntry>> io_merged_recursive;
    std::optional<std::vector<::CDY::container_api::types::docker::ContainerBlkioStatEntry>> io_time_recursive;
    std::optional<std::vector<::CDY::container_api::types::docker::ContainerBlkioStatEntry>> sectors_recursive;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerBlkioStats>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("io_service_bytes_recursive", &ContainerBlkioStats::io_service_bytes_recursive),
        ::CDY::utils::json_field("io_serviced_recursive", &ContainerBlkioStats::io_serviced_recursive),
        ::CDY::utils::json_field("io_queue_recursive", &ContainerBlkioStats::io_queue_recursive),
        ::CDY::utils::json_field("io_service_time_recursive", &ContainerBlkioStats::io_service_time_recursive),
        ::CDY::utils::json_field("io_wait_time_recursive", &ContainerBlkioStats::io_wait_time_recursive),
        ::CDY::utils::json_field("io_merged_recursive", &ContainerBlkioStats::io_merged_recursive),
        ::CDY::utils::json_field("io_time_recursive", &ContainerBlkioStats::io_time_recursive),
        ::CDY::utils::json_field("sectors_recursive", &ContainerBlkioStats::sectors_recursive)
    };
}

struct ContainerStorageStats {
    std::optional<std::uint64_t> read_count_normalized;
    std::optional<std::uint64_t> read_size_bytes;
    std::optional<std::uint64_t> write_count_normalized;
    std::optional<std::uint64_t> write_size_bytes;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerStorageStats>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("read_count_normalized", &ContainerStorageStats::read_count_normalized),
        ::CDY::utils::json_field("read_size_bytes", &ContainerStorageStats::read_size_bytes),
        ::CDY::utils::json_field("write_count_normalized", &ContainerStorageStats::write_count_normalized),
        ::CDY::utils::json_field("write_size_bytes", &ContainerStorageStats::write_size_bytes)
    };
}

struct ContainerStatsResponse {
    std::optional<std::string> id;
    std::optional<std::string> name;
    std::optional<std::string> os_type;
    std::optional<std::string> read;
    std::optional<::CDY::container_api::types::docker::ContainerCPUStats> cpu_stats;
    std::optional<::CDY::container_api::types::docker::ContainerMemoryStats> memory_stats;
    std::optional<std::map<std::string, ::CDY::container_api::types::docker::ContainerNetworkStats>> networks;
    std::optional<::CDY::container_api::types::docker::ContainerPidsStats> pids_stats;
    std::optional<::CDY::container_api::types::docker::ContainerBlkioStats> blkio_stats;
    std::optional<std::uint32_t> num_procs;
    std::optional<::CDY::container_api::types::docker::ContainerStorageStats> storage_stats;
    std::optional<std::string> preread;
    std::optional<::CDY::container_api::types::docker::ContainerCPUStats> precpu_stats;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerStatsResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("id", &ContainerStatsResponse::id),
        ::CDY::utils::json_field("name", &ContainerStatsResponse::name),
        ::CDY::utils::json_field("os_type", &ContainerStatsResponse::os_type),
        ::CDY::utils::json_field("read", &ContainerStatsResponse::read),
        ::CDY::utils::json_field("cpu_stats", &ContainerStatsResponse::cpu_stats),
        ::CDY::utils::json_field("memory_stats", &ContainerStatsResponse::memory_stats),
        ::CDY::utils::json_field("networks", &ContainerStatsResponse::networks),
        ::CDY::utils::json_field("pids_stats", &ContainerStatsResponse::pids_stats),
        ::CDY::utils::json_field("blkio_stats", &ContainerStatsResponse::blkio_stats),
        ::CDY::utils::json_field("num_procs", &ContainerStatsResponse::num_procs),
        ::CDY::utils::json_field("storage_stats", &ContainerStatsResponse::storage_stats),
        ::CDY::utils::json_field("preread", &ContainerStatsResponse::preread),
        ::CDY::utils::json_field("precpu_stats", &ContainerStatsResponse::precpu_stats)
    };
}

struct ContainerTopResponse {
    std::optional<std::vector<std::string>> Titles;
    std::optional<std::vector<std::vector<std::string>>> Processes;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerTopResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Titles", &ContainerTopResponse::Titles),
        ::CDY::utils::json_field("Processes", &ContainerTopResponse::Processes)
    };
}

struct ContainerWaitExitError {
    std::optional<std::string> Message;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerWaitExitError>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Message", &ContainerWaitExitError::Message)
    };
}

struct ContainerWaitResponse {
    std::optional<std::int64_t> StatusCode;
    std::optional<::CDY::container_api::types::docker::ContainerWaitExitError> Error;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerWaitResponse>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("StatusCode", &ContainerWaitResponse::StatusCode),
        ::CDY::utils::json_field("Error", &ContainerWaitResponse::Error)
    };
}

struct SystemVersion_Platform {
    std::optional<std::string> Name;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SystemVersion_Platform>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &SystemVersion_Platform::Name)
    };
}

struct SystemVersion_Components_Item_Details {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SystemVersion_Components_Item_Details>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct SystemVersion_Components_Item {
    std::optional<std::string> Name;
    std::optional<std::string> Version;
    std::optional<::CDY::container_api::types::docker::SystemVersion_Components_Item_Details> Details;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SystemVersion_Components_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &SystemVersion_Components_Item::Name),
        ::CDY::utils::json_field("Version", &SystemVersion_Components_Item::Version),
        ::CDY::utils::json_field("Details", &SystemVersion_Components_Item::Details)
    };
}

struct SystemVersion {
    std::optional<::CDY::container_api::types::docker::SystemVersion_Platform> Platform;
    std::optional<std::vector<::CDY::container_api::types::docker::SystemVersion_Components_Item>> Components;
    std::optional<std::string> Version;
    std::optional<std::string> ApiVersion;
    std::optional<std::string> MinAPIVersion;
    std::optional<std::string> GitCommit;
    std::optional<std::string> GoVersion;
    std::optional<std::string> Os;
    std::optional<std::string> Arch;
    std::optional<std::string> KernelVersion;
    std::optional<bool> Experimental;
    std::optional<std::string> BuildTime;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SystemVersion>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Platform", &SystemVersion::Platform),
        ::CDY::utils::json_field("Components", &SystemVersion::Components),
        ::CDY::utils::json_field("Version", &SystemVersion::Version),
        ::CDY::utils::json_field("ApiVersion", &SystemVersion::ApiVersion),
        ::CDY::utils::json_field("MinAPIVersion", &SystemVersion::MinAPIVersion),
        ::CDY::utils::json_field("GitCommit", &SystemVersion::GitCommit),
        ::CDY::utils::json_field("GoVersion", &SystemVersion::GoVersion),
        ::CDY::utils::json_field("Os", &SystemVersion::Os),
        ::CDY::utils::json_field("Arch", &SystemVersion::Arch),
        ::CDY::utils::json_field("KernelVersion", &SystemVersion::KernelVersion),
        ::CDY::utils::json_field("Experimental", &SystemVersion::Experimental),
        ::CDY::utils::json_field("BuildTime", &SystemVersion::BuildTime)
    };
}

struct PluginsInfo {
    std::optional<std::vector<std::string>> Volume;
    std::optional<std::vector<std::string>> Network;
    std::optional<std::vector<std::string>> Authorization;
    std::optional<std::vector<std::string>> Log;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PluginsInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Volume", &PluginsInfo::Volume),
        ::CDY::utils::json_field("Network", &PluginsInfo::Network),
        ::CDY::utils::json_field("Authorization", &PluginsInfo::Authorization),
        ::CDY::utils::json_field("Log", &PluginsInfo::Log)
    };
}

struct IndexInfo {
    std::optional<std::string> Name;
    std::optional<std::vector<std::string>> Mirrors;
    std::optional<bool> Secure;
    std::optional<bool> Official;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<IndexInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &IndexInfo::Name),
        ::CDY::utils::json_field("Mirrors", &IndexInfo::Mirrors),
        ::CDY::utils::json_field("Secure", &IndexInfo::Secure),
        ::CDY::utils::json_field("Official", &IndexInfo::Official)
    };
}

struct RegistryServiceConfig {
    std::optional<std::vector<std::string>> InsecureRegistryCIDRs;
    std::optional<std::map<std::string, ::CDY::container_api::types::docker::IndexInfo>> IndexConfigs;
    std::optional<std::vector<std::string>> Mirrors;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<RegistryServiceConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("InsecureRegistryCIDRs", &RegistryServiceConfig::InsecureRegistryCIDRs),
        ::CDY::utils::json_field("IndexConfigs", &RegistryServiceConfig::IndexConfigs),
        ::CDY::utils::json_field("Mirrors", &RegistryServiceConfig::Mirrors)
    };
}

struct Runtime {
    std::optional<std::string> path;
    std::optional<std::vector<std::string>> runtimeArgs;
    std::optional<std::map<std::string, std::string>> status;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Runtime>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("path", &Runtime::path),
        ::CDY::utils::json_field("runtimeArgs", &Runtime::runtimeArgs),
        ::CDY::utils::json_field("status", &Runtime::status)
    };
}

struct PeerNode {
    std::optional<std::string> NodeID;
    std::optional<std::string> Addr;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<PeerNode>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("NodeID", &PeerNode::NodeID),
        ::CDY::utils::json_field("Addr", &PeerNode::Addr)
    };
}

struct SwarmInfo {
    std::optional<std::string> NodeID;
    std::optional<std::string> NodeAddr;
    std::optional<std::string> LocalNodeState;
    std::optional<bool> ControlAvailable;
    std::optional<std::string> Error;
    std::optional<std::vector<::CDY::container_api::types::docker::PeerNode>> RemoteManagers;
    std::optional<std::int64_t> Nodes;
    std::optional<std::int64_t> Managers;
    std::optional<::CDY::container_api::types::docker::ClusterInfo> Cluster;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SwarmInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("NodeID", &SwarmInfo::NodeID),
        ::CDY::utils::json_field("NodeAddr", &SwarmInfo::NodeAddr),
        ::CDY::utils::json_field("LocalNodeState", &SwarmInfo::LocalNodeState),
        ::CDY::utils::json_field("ControlAvailable", &SwarmInfo::ControlAvailable),
        ::CDY::utils::json_field("Error", &SwarmInfo::Error),
        ::CDY::utils::json_field("RemoteManagers", &SwarmInfo::RemoteManagers),
        ::CDY::utils::json_field("Nodes", &SwarmInfo::Nodes),
        ::CDY::utils::json_field("Managers", &SwarmInfo::Managers),
        ::CDY::utils::json_field("Cluster", &SwarmInfo::Cluster)
    };
}

struct Commit {
    std::optional<std::string> ID;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Commit>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &Commit::ID)
    };
}

struct SystemInfo_DefaultAddressPools_Item {
    std::optional<std::string> Base;
    std::optional<std::int64_t> Size;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SystemInfo_DefaultAddressPools_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Base", &SystemInfo_DefaultAddressPools_Item::Base),
        ::CDY::utils::json_field("Size", &SystemInfo_DefaultAddressPools_Item::Size)
    };
}

struct FirewallInfo {
    std::optional<std::string> Driver;
    std::optional<std::vector<std::vector<std::string>>> Info;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<FirewallInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Driver", &FirewallInfo::Driver),
        ::CDY::utils::json_field("Info", &FirewallInfo::Info)
    };
}

struct ContainerdInfo_Namespaces {
    std::optional<std::string> Containers;
    std::optional<std::string> Plugins;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerdInfo_Namespaces>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Containers", &ContainerdInfo_Namespaces::Containers),
        ::CDY::utils::json_field("Plugins", &ContainerdInfo_Namespaces::Plugins)
    };
}

struct ContainerdInfo {
    std::optional<std::string> Address;
    std::optional<::CDY::container_api::types::docker::ContainerdInfo_Namespaces> Namespaces;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerdInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Address", &ContainerdInfo::Address),
        ::CDY::utils::json_field("Namespaces", &ContainerdInfo::Namespaces)
    };
}

struct SystemInfo {
    std::optional<std::string> ID;
    std::optional<std::int64_t> Containers;
    std::optional<std::int64_t> ContainersRunning;
    std::optional<std::int64_t> ContainersPaused;
    std::optional<std::int64_t> ContainersStopped;
    std::optional<std::int64_t> Images;
    std::optional<std::string> Driver;
    std::optional<std::vector<std::vector<std::string>>> DriverStatus;
    std::optional<std::string> DockerRootDir;
    std::optional<::CDY::container_api::types::docker::PluginsInfo> Plugins;
    std::optional<bool> MemoryLimit;
    std::optional<bool> SwapLimit;
    std::optional<bool> CpuCfsPeriod;
    std::optional<bool> CpuCfsQuota;
    std::optional<bool> CPUShares;
    std::optional<bool> CPUSet;
    std::optional<bool> PidsLimit;
    std::optional<bool> OomKillDisable;
    std::optional<bool> IPv4Forwarding;
    std::optional<bool> Debug;
    std::optional<std::int64_t> NFd;
    std::optional<std::int64_t> NGoroutines;
    std::optional<std::string> SystemTime;
    std::optional<std::string> LoggingDriver;
    std::optional<std::string> CgroupDriver;
    std::optional<std::string> CgroupVersion;
    std::optional<std::int64_t> NEventsListener;
    std::optional<std::string> KernelVersion;
    std::optional<std::string> OperatingSystem;
    std::optional<std::string> OSVersion;
    std::optional<std::string> OSType;
    std::optional<std::string> Architecture;
    std::optional<std::int64_t> NCPU;
    std::optional<std::int64_t> MemTotal;
    std::optional<std::string> IndexServerAddress;
    std::optional<::CDY::container_api::types::docker::RegistryServiceConfig> RegistryConfig;
    std::optional<std::vector<::CDY::container_api::types::docker::GenericResources_Item>> GenericResources;
    std::optional<std::string> HttpProxy;
    std::optional<std::string> HttpsProxy;
    std::optional<std::string> NoProxy;
    std::optional<std::string> Name;
    std::optional<std::vector<std::string>> Labels;
    std::optional<bool> ExperimentalBuild;
    std::optional<std::string> ServerVersion;
    std::optional<std::map<std::string, ::CDY::container_api::types::docker::Runtime>> Runtimes;
    std::optional<std::string> DefaultRuntime;
    std::optional<::CDY::container_api::types::docker::SwarmInfo> Swarm;
    std::optional<bool> LiveRestoreEnabled;
    std::optional<std::string> Isolation;
    std::optional<std::string> InitBinary;
    std::optional<::CDY::container_api::types::docker::Commit> ContainerdCommit;
    std::optional<::CDY::container_api::types::docker::Commit> RuncCommit;
    std::optional<::CDY::container_api::types::docker::Commit> InitCommit;
    std::optional<std::vector<std::string>> SecurityOptions;
    std::optional<std::string> ProductLicense;
    std::optional<std::vector<::CDY::container_api::types::docker::SystemInfo_DefaultAddressPools_Item>> DefaultAddressPools;
    std::optional<::CDY::container_api::types::docker::FirewallInfo> FirewallBackend;
    std::optional<std::vector<::CDY::container_api::types::docker::DeviceInfo>> DiscoveredDevices;
    std::optional<::CDY::container_api::types::docker::NRIInfo> NRI;
    std::optional<std::vector<std::string>> Warnings;
    std::optional<std::vector<std::string>> CDISpecDirs;
    std::optional<::CDY::container_api::types::docker::ContainerdInfo> Containerd;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SystemInfo>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &SystemInfo::ID),
        ::CDY::utils::json_field("Containers", &SystemInfo::Containers),
        ::CDY::utils::json_field("ContainersRunning", &SystemInfo::ContainersRunning),
        ::CDY::utils::json_field("ContainersPaused", &SystemInfo::ContainersPaused),
        ::CDY::utils::json_field("ContainersStopped", &SystemInfo::ContainersStopped),
        ::CDY::utils::json_field("Images", &SystemInfo::Images),
        ::CDY::utils::json_field("Driver", &SystemInfo::Driver),
        ::CDY::utils::json_field("DriverStatus", &SystemInfo::DriverStatus),
        ::CDY::utils::json_field("DockerRootDir", &SystemInfo::DockerRootDir),
        ::CDY::utils::json_field("Plugins", &SystemInfo::Plugins),
        ::CDY::utils::json_field("MemoryLimit", &SystemInfo::MemoryLimit),
        ::CDY::utils::json_field("SwapLimit", &SystemInfo::SwapLimit),
        ::CDY::utils::json_field("CpuCfsPeriod", &SystemInfo::CpuCfsPeriod),
        ::CDY::utils::json_field("CpuCfsQuota", &SystemInfo::CpuCfsQuota),
        ::CDY::utils::json_field("CPUShares", &SystemInfo::CPUShares),
        ::CDY::utils::json_field("CPUSet", &SystemInfo::CPUSet),
        ::CDY::utils::json_field("PidsLimit", &SystemInfo::PidsLimit),
        ::CDY::utils::json_field("OomKillDisable", &SystemInfo::OomKillDisable),
        ::CDY::utils::json_field("IPv4Forwarding", &SystemInfo::IPv4Forwarding),
        ::CDY::utils::json_field("Debug", &SystemInfo::Debug),
        ::CDY::utils::json_field("NFd", &SystemInfo::NFd),
        ::CDY::utils::json_field("NGoroutines", &SystemInfo::NGoroutines),
        ::CDY::utils::json_field("SystemTime", &SystemInfo::SystemTime),
        ::CDY::utils::json_field("LoggingDriver", &SystemInfo::LoggingDriver),
        ::CDY::utils::json_field("CgroupDriver", &SystemInfo::CgroupDriver),
        ::CDY::utils::json_field("CgroupVersion", &SystemInfo::CgroupVersion),
        ::CDY::utils::json_field("NEventsListener", &SystemInfo::NEventsListener),
        ::CDY::utils::json_field("KernelVersion", &SystemInfo::KernelVersion),
        ::CDY::utils::json_field("OperatingSystem", &SystemInfo::OperatingSystem),
        ::CDY::utils::json_field("OSVersion", &SystemInfo::OSVersion),
        ::CDY::utils::json_field("OSType", &SystemInfo::OSType),
        ::CDY::utils::json_field("Architecture", &SystemInfo::Architecture),
        ::CDY::utils::json_field("NCPU", &SystemInfo::NCPU),
        ::CDY::utils::json_field("MemTotal", &SystemInfo::MemTotal),
        ::CDY::utils::json_field("IndexServerAddress", &SystemInfo::IndexServerAddress),
        ::CDY::utils::json_field("RegistryConfig", &SystemInfo::RegistryConfig),
        ::CDY::utils::json_field("GenericResources", &SystemInfo::GenericResources),
        ::CDY::utils::json_field("HttpProxy", &SystemInfo::HttpProxy),
        ::CDY::utils::json_field("HttpsProxy", &SystemInfo::HttpsProxy),
        ::CDY::utils::json_field("NoProxy", &SystemInfo::NoProxy),
        ::CDY::utils::json_field("Name", &SystemInfo::Name),
        ::CDY::utils::json_field("Labels", &SystemInfo::Labels),
        ::CDY::utils::json_field("ExperimentalBuild", &SystemInfo::ExperimentalBuild),
        ::CDY::utils::json_field("ServerVersion", &SystemInfo::ServerVersion),
        ::CDY::utils::json_field("Runtimes", &SystemInfo::Runtimes),
        ::CDY::utils::json_field("DefaultRuntime", &SystemInfo::DefaultRuntime),
        ::CDY::utils::json_field("Swarm", &SystemInfo::Swarm),
        ::CDY::utils::json_field("LiveRestoreEnabled", &SystemInfo::LiveRestoreEnabled),
        ::CDY::utils::json_field("Isolation", &SystemInfo::Isolation),
        ::CDY::utils::json_field("InitBinary", &SystemInfo::InitBinary),
        ::CDY::utils::json_field("ContainerdCommit", &SystemInfo::ContainerdCommit),
        ::CDY::utils::json_field("RuncCommit", &SystemInfo::RuncCommit),
        ::CDY::utils::json_field("InitCommit", &SystemInfo::InitCommit),
        ::CDY::utils::json_field("SecurityOptions", &SystemInfo::SecurityOptions),
        ::CDY::utils::json_field("ProductLicense", &SystemInfo::ProductLicense),
        ::CDY::utils::json_field("DefaultAddressPools", &SystemInfo::DefaultAddressPools),
        ::CDY::utils::json_field("FirewallBackend", &SystemInfo::FirewallBackend),
        ::CDY::utils::json_field("DiscoveredDevices", &SystemInfo::DiscoveredDevices),
        ::CDY::utils::json_field("NRI", &SystemInfo::NRI),
        ::CDY::utils::json_field("Warnings", &SystemInfo::Warnings),
        ::CDY::utils::json_field("CDISpecDirs", &SystemInfo::CDISpecDirs),
        ::CDY::utils::json_field("Containerd", &SystemInfo::Containerd)
    };
}

struct EventActor {
    std::optional<std::string> ID;
    std::optional<std::map<std::string, std::string>> Attributes;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<EventActor>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ID", &EventActor::ID),
        ::CDY::utils::json_field("Attributes", &EventActor::Attributes)
    };
}

struct EventMessage {
    std::optional<std::string> Type;
    std::optional<std::string> Action;
    std::optional<::CDY::container_api::types::docker::EventActor> Actor;
    std::optional<std::string> scope;
    std::optional<std::int64_t> time;
    std::optional<std::int64_t> timeNano;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<EventMessage>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Type", &EventMessage::Type),
        ::CDY::utils::json_field("Action", &EventMessage::Action),
        ::CDY::utils::json_field("Actor", &EventMessage::Actor),
        ::CDY::utils::json_field("scope", &EventMessage::scope),
        ::CDY::utils::json_field("time", &EventMessage::time),
        ::CDY::utils::json_field("timeNano", &EventMessage::timeNano)
    };
}

struct DistributionInspect {
    std::optional<::CDY::container_api::types::docker::OCIDescriptor> Descriptor;
    std::optional<std::vector<::CDY::container_api::types::docker::OCIPlatform>> Platforms;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<DistributionInspect>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Descriptor", &DistributionInspect::Descriptor),
        ::CDY::utils::json_field("Platforms", &DistributionInspect::Platforms)
    };
}

struct AttestationStatement_Statement {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<AttestationStatement_Statement>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct AttestationStatement {
    std::optional<::CDY::container_api::types::docker::OCIDescriptor> Descriptor;
    std::optional<std::string> PredicateType;
    std::optional<::CDY::container_api::types::docker::AttestationStatement_Statement> Statement;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<AttestationStatement>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Descriptor", &AttestationStatement::Descriptor),
        ::CDY::utils::json_field("PredicateType", &AttestationStatement::PredicateType),
        ::CDY::utils::json_field("Statement", &AttestationStatement::Statement)
    };
}

using ContainerList_Response = std::vector<::CDY::container_api::types::docker::ContainerSummary>;

struct ContainerCreate_RequestBody_ExposedPorts_Value {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerCreate_RequestBody_ExposedPorts_Value>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct ContainerCreate_RequestBody_Volumes_Value {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerCreate_RequestBody_Volumes_Value>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct ContainerCreate_RequestBody {
    std::optional<std::string> Hostname;
    std::optional<std::string> Domainname;
    std::optional<std::string> User;
    std::optional<bool> AttachStdin;
    std::optional<bool> AttachStdout;
    std::optional<bool> AttachStderr;
    std::optional<std::map<std::string, ::CDY::container_api::types::docker::ContainerCreate_RequestBody_ExposedPorts_Value>> ExposedPorts;
    std::optional<bool> Tty;
    std::optional<bool> OpenStdin;
    std::optional<bool> StdinOnce;
    std::optional<std::vector<std::string>> Env;
    std::optional<std::vector<std::string>> Cmd;
    std::optional<::CDY::container_api::types::docker::HealthConfig> Healthcheck;
    std::optional<bool> ArgsEscaped;
    std::optional<std::string> Image;
    std::optional<std::map<std::string, ::CDY::container_api::types::docker::ContainerCreate_RequestBody_Volumes_Value>> Volumes;
    std::optional<std::string> WorkingDir;
    std::optional<std::vector<std::string>> Entrypoint;
    std::optional<bool> NetworkDisabled;
    std::optional<std::vector<std::string>> OnBuild;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> StopSignal;
    std::optional<std::int64_t> StopTimeout;
    std::optional<std::vector<std::string>> Shell;
    std::optional<::CDY::container_api::types::docker::HostConfig> HostConfig;
    std::optional<::CDY::container_api::types::docker::NetworkingConfig> NetworkingConfig;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerCreate_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Hostname", &ContainerCreate_RequestBody::Hostname),
        ::CDY::utils::json_field("Domainname", &ContainerCreate_RequestBody::Domainname),
        ::CDY::utils::json_field("User", &ContainerCreate_RequestBody::User),
        ::CDY::utils::json_field("AttachStdin", &ContainerCreate_RequestBody::AttachStdin),
        ::CDY::utils::json_field("AttachStdout", &ContainerCreate_RequestBody::AttachStdout),
        ::CDY::utils::json_field("AttachStderr", &ContainerCreate_RequestBody::AttachStderr),
        ::CDY::utils::json_field("ExposedPorts", &ContainerCreate_RequestBody::ExposedPorts),
        ::CDY::utils::json_field("Tty", &ContainerCreate_RequestBody::Tty),
        ::CDY::utils::json_field("OpenStdin", &ContainerCreate_RequestBody::OpenStdin),
        ::CDY::utils::json_field("StdinOnce", &ContainerCreate_RequestBody::StdinOnce),
        ::CDY::utils::json_field("Env", &ContainerCreate_RequestBody::Env),
        ::CDY::utils::json_field("Cmd", &ContainerCreate_RequestBody::Cmd),
        ::CDY::utils::json_field("Healthcheck", &ContainerCreate_RequestBody::Healthcheck),
        ::CDY::utils::json_field("ArgsEscaped", &ContainerCreate_RequestBody::ArgsEscaped),
        ::CDY::utils::json_field("Image", &ContainerCreate_RequestBody::Image),
        ::CDY::utils::json_field("Volumes", &ContainerCreate_RequestBody::Volumes),
        ::CDY::utils::json_field("WorkingDir", &ContainerCreate_RequestBody::WorkingDir),
        ::CDY::utils::json_field("Entrypoint", &ContainerCreate_RequestBody::Entrypoint),
        ::CDY::utils::json_field("NetworkDisabled", &ContainerCreate_RequestBody::NetworkDisabled),
        ::CDY::utils::json_field("OnBuild", &ContainerCreate_RequestBody::OnBuild),
        ::CDY::utils::json_field("Labels", &ContainerCreate_RequestBody::Labels),
        ::CDY::utils::json_field("StopSignal", &ContainerCreate_RequestBody::StopSignal),
        ::CDY::utils::json_field("StopTimeout", &ContainerCreate_RequestBody::StopTimeout),
        ::CDY::utils::json_field("Shell", &ContainerCreate_RequestBody::Shell),
        ::CDY::utils::json_field("HostConfig", &ContainerCreate_RequestBody::HostConfig),
        ::CDY::utils::json_field("NetworkingConfig", &ContainerCreate_RequestBody::NetworkingConfig)
    };
}

using ContainerCreate_Request = ::CDY::container_api::types::docker::ContainerCreate_RequestBody;

using ContainerCreate_Response = ::CDY::container_api::types::docker::ContainerCreateResponse;

using ContainerInspect_Response = ::CDY::container_api::types::docker::ContainerInspectResponse;

using ContainerTop_Response = ::CDY::container_api::types::docker::ContainerTopResponse;

using ContainerChanges_Response = std::vector<::CDY::container_api::types::docker::FilesystemChange>;

using ContainerStats_Response = ::CDY::container_api::types::docker::ContainerStatsResponse;

struct ContainerUpdate_RequestBody_BlkioWeightDevice_Item {
    std::optional<std::string> Path;
    std::optional<std::int64_t> Weight;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerUpdate_RequestBody_BlkioWeightDevice_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Path", &ContainerUpdate_RequestBody_BlkioWeightDevice_Item::Path),
        ::CDY::utils::json_field("Weight", &ContainerUpdate_RequestBody_BlkioWeightDevice_Item::Weight)
    };
}

struct ContainerUpdate_RequestBody_Ulimits_Item {
    std::optional<std::string> Name;
    std::optional<std::int64_t> Soft;
    std::optional<std::int64_t> Hard;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerUpdate_RequestBody_Ulimits_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &ContainerUpdate_RequestBody_Ulimits_Item::Name),
        ::CDY::utils::json_field("Soft", &ContainerUpdate_RequestBody_Ulimits_Item::Soft),
        ::CDY::utils::json_field("Hard", &ContainerUpdate_RequestBody_Ulimits_Item::Hard)
    };
}

struct ContainerUpdate_RequestBody {
    std::optional<std::int64_t> CpuShares;
    std::optional<std::int64_t> Memory;
    std::optional<std::string> CgroupParent;
    std::optional<std::int64_t> BlkioWeight;
    std::optional<std::vector<::CDY::container_api::types::docker::ContainerUpdate_RequestBody_BlkioWeightDevice_Item>> BlkioWeightDevice;
    std::optional<std::vector<::CDY::container_api::types::docker::ThrottleDevice>> BlkioDeviceReadBps;
    std::optional<std::vector<::CDY::container_api::types::docker::ThrottleDevice>> BlkioDeviceWriteBps;
    std::optional<std::vector<::CDY::container_api::types::docker::ThrottleDevice>> BlkioDeviceReadIOps;
    std::optional<std::vector<::CDY::container_api::types::docker::ThrottleDevice>> BlkioDeviceWriteIOps;
    std::optional<std::int64_t> CpuPeriod;
    std::optional<std::int64_t> CpuQuota;
    std::optional<std::int64_t> CpuRealtimePeriod;
    std::optional<std::int64_t> CpuRealtimeRuntime;
    std::optional<std::string> CpusetCpus;
    std::optional<std::string> CpusetMems;
    std::optional<std::vector<::CDY::container_api::types::docker::DeviceMapping>> Devices;
    std::optional<std::vector<std::string>> DeviceCgroupRules;
    std::optional<std::vector<::CDY::container_api::types::docker::DeviceRequest>> DeviceRequests;
    std::optional<std::int64_t> MemoryReservation;
    std::optional<std::int64_t> MemorySwap;
    std::optional<std::int64_t> MemorySwappiness;
    std::optional<std::int64_t> NanoCpus;
    std::optional<bool> OomKillDisable;
    std::optional<bool> Init;
    std::optional<std::int64_t> PidsLimit;
    std::optional<std::vector<::CDY::container_api::types::docker::ContainerUpdate_RequestBody_Ulimits_Item>> Ulimits;
    std::optional<std::int64_t> CpuCount;
    std::optional<std::int64_t> CpuPercent;
    std::optional<std::int64_t> IOMaximumIOps;
    std::optional<std::int64_t> IOMaximumBandwidth;
    std::optional<::CDY::container_api::types::docker::RestartPolicy> RestartPolicy;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerUpdate_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CpuShares", &ContainerUpdate_RequestBody::CpuShares),
        ::CDY::utils::json_field("Memory", &ContainerUpdate_RequestBody::Memory),
        ::CDY::utils::json_field("CgroupParent", &ContainerUpdate_RequestBody::CgroupParent),
        ::CDY::utils::json_field("BlkioWeight", &ContainerUpdate_RequestBody::BlkioWeight),
        ::CDY::utils::json_field("BlkioWeightDevice", &ContainerUpdate_RequestBody::BlkioWeightDevice),
        ::CDY::utils::json_field("BlkioDeviceReadBps", &ContainerUpdate_RequestBody::BlkioDeviceReadBps),
        ::CDY::utils::json_field("BlkioDeviceWriteBps", &ContainerUpdate_RequestBody::BlkioDeviceWriteBps),
        ::CDY::utils::json_field("BlkioDeviceReadIOps", &ContainerUpdate_RequestBody::BlkioDeviceReadIOps),
        ::CDY::utils::json_field("BlkioDeviceWriteIOps", &ContainerUpdate_RequestBody::BlkioDeviceWriteIOps),
        ::CDY::utils::json_field("CpuPeriod", &ContainerUpdate_RequestBody::CpuPeriod),
        ::CDY::utils::json_field("CpuQuota", &ContainerUpdate_RequestBody::CpuQuota),
        ::CDY::utils::json_field("CpuRealtimePeriod", &ContainerUpdate_RequestBody::CpuRealtimePeriod),
        ::CDY::utils::json_field("CpuRealtimeRuntime", &ContainerUpdate_RequestBody::CpuRealtimeRuntime),
        ::CDY::utils::json_field("CpusetCpus", &ContainerUpdate_RequestBody::CpusetCpus),
        ::CDY::utils::json_field("CpusetMems", &ContainerUpdate_RequestBody::CpusetMems),
        ::CDY::utils::json_field("Devices", &ContainerUpdate_RequestBody::Devices),
        ::CDY::utils::json_field("DeviceCgroupRules", &ContainerUpdate_RequestBody::DeviceCgroupRules),
        ::CDY::utils::json_field("DeviceRequests", &ContainerUpdate_RequestBody::DeviceRequests),
        ::CDY::utils::json_field("MemoryReservation", &ContainerUpdate_RequestBody::MemoryReservation),
        ::CDY::utils::json_field("MemorySwap", &ContainerUpdate_RequestBody::MemorySwap),
        ::CDY::utils::json_field("MemorySwappiness", &ContainerUpdate_RequestBody::MemorySwappiness),
        ::CDY::utils::json_field("NanoCpus", &ContainerUpdate_RequestBody::NanoCpus),
        ::CDY::utils::json_field("OomKillDisable", &ContainerUpdate_RequestBody::OomKillDisable),
        ::CDY::utils::json_field("Init", &ContainerUpdate_RequestBody::Init),
        ::CDY::utils::json_field("PidsLimit", &ContainerUpdate_RequestBody::PidsLimit),
        ::CDY::utils::json_field("Ulimits", &ContainerUpdate_RequestBody::Ulimits),
        ::CDY::utils::json_field("CpuCount", &ContainerUpdate_RequestBody::CpuCount),
        ::CDY::utils::json_field("CpuPercent", &ContainerUpdate_RequestBody::CpuPercent),
        ::CDY::utils::json_field("IOMaximumIOps", &ContainerUpdate_RequestBody::IOMaximumIOps),
        ::CDY::utils::json_field("IOMaximumBandwidth", &ContainerUpdate_RequestBody::IOMaximumBandwidth),
        ::CDY::utils::json_field("RestartPolicy", &ContainerUpdate_RequestBody::RestartPolicy)
    };
}

using ContainerUpdate_Request = ::CDY::container_api::types::docker::ContainerUpdate_RequestBody;

using ContainerUpdate_Response = ::CDY::container_api::types::docker::ContainerUpdateResponse;

using ContainerWait_Response = ::CDY::container_api::types::docker::ContainerWaitResponse;

struct ContainerPrune_ResponseBody {
    std::optional<std::vector<std::string>> ContainersDeleted;
    std::optional<std::int64_t> SpaceReclaimed;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerPrune_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ContainersDeleted", &ContainerPrune_ResponseBody::ContainersDeleted),
        ::CDY::utils::json_field("SpaceReclaimed", &ContainerPrune_ResponseBody::SpaceReclaimed)
    };
}

using ContainerPrune_Response = ::CDY::container_api::types::docker::ContainerPrune_ResponseBody;

using ImageList_Response = std::vector<::CDY::container_api::types::docker::ImageSummary>;

struct BuildPrune_ResponseBody {
    std::optional<std::vector<std::string>> CachesDeleted;
    std::optional<std::int64_t> SpaceReclaimed;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<BuildPrune_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CachesDeleted", &BuildPrune_ResponseBody::CachesDeleted),
        ::CDY::utils::json_field("SpaceReclaimed", &BuildPrune_ResponseBody::SpaceReclaimed)
    };
}

using BuildPrune_Response = ::CDY::container_api::types::docker::BuildPrune_ResponseBody;

using ImageInspect_Response = ::CDY::container_api::types::docker::ImageInspect;

using ImageAttestations_Response = std::vector<::CDY::container_api::types::docker::AttestationStatement>;

using ImageHistory_Response = std::vector<::CDY::container_api::types::docker::ImageHistoryResponseItem>;

using ImageDelete_Response = std::vector<::CDY::container_api::types::docker::ImageDeleteResponseItem>;

struct ImageSearch_ResponseBody_Item {
    std::optional<std::string> description;
    std::optional<bool> is_official;
    std::optional<bool> is_automated;
    std::optional<std::string> name;
    std::optional<std::int64_t> star_count;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImageSearch_ResponseBody_Item>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("description", &ImageSearch_ResponseBody_Item::description),
        ::CDY::utils::json_field("is_official", &ImageSearch_ResponseBody_Item::is_official),
        ::CDY::utils::json_field("is_automated", &ImageSearch_ResponseBody_Item::is_automated),
        ::CDY::utils::json_field("name", &ImageSearch_ResponseBody_Item::name),
        ::CDY::utils::json_field("star_count", &ImageSearch_ResponseBody_Item::star_count)
    };
}

using ImageSearch_Response = std::vector<::CDY::container_api::types::docker::ImageSearch_ResponseBody_Item>;

struct ImagePrune_ResponseBody {
    std::optional<std::vector<::CDY::container_api::types::docker::ImageDeleteResponseItem>> ImagesDeleted;
    std::optional<std::int64_t> SpaceReclaimed;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ImagePrune_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ImagesDeleted", &ImagePrune_ResponseBody::ImagesDeleted),
        ::CDY::utils::json_field("SpaceReclaimed", &ImagePrune_ResponseBody::SpaceReclaimed)
    };
}

using ImagePrune_Response = ::CDY::container_api::types::docker::ImagePrune_ResponseBody;

using SystemAuth_Request = ::CDY::container_api::types::docker::AuthConfig;

using SystemAuth_Response = ::CDY::container_api::types::docker::AuthResponse;

using SystemInfo_Response = ::CDY::container_api::types::docker::SystemInfo;

using SystemVersion_Response = ::CDY::container_api::types::docker::SystemVersion;

using ImageCommit_Request = ::CDY::container_api::types::docker::ContainerConfig;

using ImageCommit_Response = ::CDY::container_api::types::docker::IDResponse;

struct SystemDataUsage_ResponseBody {
    std::optional<::CDY::container_api::types::docker::ImagesDiskUsage> ImageUsage;
    std::optional<::CDY::container_api::types::docker::ContainersDiskUsage> ContainerUsage;
    std::optional<::CDY::container_api::types::docker::VolumesDiskUsage> VolumeUsage;
    std::optional<::CDY::container_api::types::docker::BuildCacheDiskUsage> BuildCacheUsage;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SystemDataUsage_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ImageUsage", &SystemDataUsage_ResponseBody::ImageUsage),
        ::CDY::utils::json_field("ContainerUsage", &SystemDataUsage_ResponseBody::ContainerUsage),
        ::CDY::utils::json_field("VolumeUsage", &SystemDataUsage_ResponseBody::VolumeUsage),
        ::CDY::utils::json_field("BuildCacheUsage", &SystemDataUsage_ResponseBody::BuildCacheUsage)
    };
}

using SystemDataUsage_Response = ::CDY::container_api::types::docker::SystemDataUsage_ResponseBody;

struct ContainerExec_RequestBody {
    std::optional<bool> AttachStdin;
    std::optional<bool> AttachStdout;
    std::optional<bool> AttachStderr;
    std::optional<std::vector<std::int64_t>> ConsoleSize;
    std::optional<std::string> DetachKeys;
    std::optional<bool> Tty;
    std::optional<std::vector<std::string>> Env;
    std::optional<std::vector<std::string>> Cmd;
    std::optional<bool> Privileged;
    std::optional<std::string> User;
    std::optional<std::string> WorkingDir;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ContainerExec_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("AttachStdin", &ContainerExec_RequestBody::AttachStdin),
        ::CDY::utils::json_field("AttachStdout", &ContainerExec_RequestBody::AttachStdout),
        ::CDY::utils::json_field("AttachStderr", &ContainerExec_RequestBody::AttachStderr),
        ::CDY::utils::json_field("ConsoleSize", &ContainerExec_RequestBody::ConsoleSize),
        ::CDY::utils::json_field("DetachKeys", &ContainerExec_RequestBody::DetachKeys),
        ::CDY::utils::json_field("Tty", &ContainerExec_RequestBody::Tty),
        ::CDY::utils::json_field("Env", &ContainerExec_RequestBody::Env),
        ::CDY::utils::json_field("Cmd", &ContainerExec_RequestBody::Cmd),
        ::CDY::utils::json_field("Privileged", &ContainerExec_RequestBody::Privileged),
        ::CDY::utils::json_field("User", &ContainerExec_RequestBody::User),
        ::CDY::utils::json_field("WorkingDir", &ContainerExec_RequestBody::WorkingDir)
    };
}

using ContainerExec_Request = ::CDY::container_api::types::docker::ContainerExec_RequestBody;

using ContainerExec_Response = ::CDY::container_api::types::docker::IDResponse;

struct ExecStart_RequestBody {
    std::optional<bool> Detach;
    std::optional<bool> Tty;
    std::optional<std::vector<std::int64_t>> ConsoleSize;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ExecStart_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Detach", &ExecStart_RequestBody::Detach),
        ::CDY::utils::json_field("Tty", &ExecStart_RequestBody::Tty),
        ::CDY::utils::json_field("ConsoleSize", &ExecStart_RequestBody::ConsoleSize)
    };
}

using ExecStart_Request = ::CDY::container_api::types::docker::ExecStart_RequestBody;

struct ExecInspect_ResponseBody {
    std::optional<bool> CanRemove;
    std::optional<std::string> DetachKeys;
    std::optional<std::string> ID;
    std::optional<bool> Running;
    std::optional<std::int64_t> ExitCode;
    std::optional<::CDY::container_api::types::docker::ProcessConfig> ProcessConfig;
    std::optional<bool> OpenStdin;
    std::optional<bool> OpenStderr;
    std::optional<bool> OpenStdout;
    std::optional<std::string> ContainerID;
    std::optional<std::int64_t> Pid;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ExecInspect_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("CanRemove", &ExecInspect_ResponseBody::CanRemove),
        ::CDY::utils::json_field("DetachKeys", &ExecInspect_ResponseBody::DetachKeys),
        ::CDY::utils::json_field("ID", &ExecInspect_ResponseBody::ID),
        ::CDY::utils::json_field("Running", &ExecInspect_ResponseBody::Running),
        ::CDY::utils::json_field("ExitCode", &ExecInspect_ResponseBody::ExitCode),
        ::CDY::utils::json_field("ProcessConfig", &ExecInspect_ResponseBody::ProcessConfig),
        ::CDY::utils::json_field("OpenStdin", &ExecInspect_ResponseBody::OpenStdin),
        ::CDY::utils::json_field("OpenStderr", &ExecInspect_ResponseBody::OpenStderr),
        ::CDY::utils::json_field("OpenStdout", &ExecInspect_ResponseBody::OpenStdout),
        ::CDY::utils::json_field("ContainerID", &ExecInspect_ResponseBody::ContainerID),
        ::CDY::utils::json_field("Pid", &ExecInspect_ResponseBody::Pid)
    };
}

using ExecInspect_Response = ::CDY::container_api::types::docker::ExecInspect_ResponseBody;

using VolumeList_Response = ::CDY::container_api::types::docker::VolumeListResponse;

using VolumeCreate_Request = ::CDY::container_api::types::docker::VolumeCreateRequest;

using VolumeCreate_Response = ::CDY::container_api::types::docker::Volume;

using VolumeInspect_Response = ::CDY::container_api::types::docker::Volume;

struct VolumeUpdate_RequestBody {
    std::optional<::CDY::container_api::types::docker::ClusterVolumeSpec> Spec;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<VolumeUpdate_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Spec", &VolumeUpdate_RequestBody::Spec)
    };
}

using VolumeUpdate_Request = ::CDY::container_api::types::docker::VolumeUpdate_RequestBody;

struct VolumePrune_ResponseBody {
    std::optional<std::vector<std::string>> VolumesDeleted;
    std::optional<std::int64_t> SpaceReclaimed;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<VolumePrune_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("VolumesDeleted", &VolumePrune_ResponseBody::VolumesDeleted),
        ::CDY::utils::json_field("SpaceReclaimed", &VolumePrune_ResponseBody::SpaceReclaimed)
    };
}

using VolumePrune_Response = ::CDY::container_api::types::docker::VolumePrune_ResponseBody;

using NetworkList_Response = std::vector<::CDY::container_api::types::docker::Network>;

using NetworkInspect_Response = ::CDY::container_api::types::docker::NetworkInspect;

struct NetworkCreate_RequestBody {
    std::optional<std::string> Name;
    std::optional<std::string> Driver;
    std::optional<std::string> Scope;
    std::optional<bool> Internal;
    std::optional<bool> Attachable;
    std::optional<bool> Ingress;
    std::optional<bool> ConfigOnly;
    std::optional<::CDY::container_api::types::docker::ConfigReference> ConfigFrom;
    std::optional<::CDY::container_api::types::docker::IPAM> IPAM;
    std::optional<bool> EnableIPv4;
    std::optional<bool> EnableIPv6;
    std::optional<std::map<std::string, std::string>> Options;
    std::optional<std::map<std::string, std::string>> Labels;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkCreate_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &NetworkCreate_RequestBody::Name),
        ::CDY::utils::json_field("Driver", &NetworkCreate_RequestBody::Driver),
        ::CDY::utils::json_field("Scope", &NetworkCreate_RequestBody::Scope),
        ::CDY::utils::json_field("Internal", &NetworkCreate_RequestBody::Internal),
        ::CDY::utils::json_field("Attachable", &NetworkCreate_RequestBody::Attachable),
        ::CDY::utils::json_field("Ingress", &NetworkCreate_RequestBody::Ingress),
        ::CDY::utils::json_field("ConfigOnly", &NetworkCreate_RequestBody::ConfigOnly),
        ::CDY::utils::json_field("ConfigFrom", &NetworkCreate_RequestBody::ConfigFrom),
        ::CDY::utils::json_field("IPAM", &NetworkCreate_RequestBody::IPAM),
        ::CDY::utils::json_field("EnableIPv4", &NetworkCreate_RequestBody::EnableIPv4),
        ::CDY::utils::json_field("EnableIPv6", &NetworkCreate_RequestBody::EnableIPv6),
        ::CDY::utils::json_field("Options", &NetworkCreate_RequestBody::Options),
        ::CDY::utils::json_field("Labels", &NetworkCreate_RequestBody::Labels)
    };
}

using NetworkCreate_Request = ::CDY::container_api::types::docker::NetworkCreate_RequestBody;

using NetworkCreate_Response = ::CDY::container_api::types::docker::NetworkCreateResponse;

using NetworkConnect_Request = ::CDY::container_api::types::docker::NetworkConnectRequest;

using NetworkDisconnect_Request = ::CDY::container_api::types::docker::NetworkDisconnectRequest;

struct NetworkPrune_ResponseBody {
    std::optional<std::vector<std::string>> NetworksDeleted;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<NetworkPrune_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("NetworksDeleted", &NetworkPrune_ResponseBody::NetworksDeleted)
    };
}

using NetworkPrune_Response = ::CDY::container_api::types::docker::NetworkPrune_ResponseBody;

using PluginList_Response = std::vector<::CDY::container_api::types::docker::Plugin>;

using GetPluginPrivileges_Response = std::vector<::CDY::container_api::types::docker::PluginPrivilege>;

using PluginPull_Request = std::vector<::CDY::container_api::types::docker::PluginPrivilege>;

using PluginInspect_Response = ::CDY::container_api::types::docker::Plugin;

using PluginDelete_Response = ::CDY::container_api::types::docker::Plugin;

using PluginUpgrade_Request = std::vector<::CDY::container_api::types::docker::PluginPrivilege>;

using PluginSet_Request = std::vector<std::string>;

using NodeList_Response = std::vector<::CDY::container_api::types::docker::Node>;

using NodeInspect_Response = ::CDY::container_api::types::docker::Node;

using NodeUpdate_Request = ::CDY::container_api::types::docker::NodeSpec;

using SwarmInspect_Response = ::CDY::container_api::types::docker::Swarm;

struct SwarmInit_RequestBody {
    std::optional<std::string> ListenAddr;
    std::optional<std::string> AdvertiseAddr;
    std::optional<std::string> DataPathAddr;
    std::optional<std::uint32_t> DataPathPort;
    std::optional<std::vector<std::string>> DefaultAddrPool;
    std::optional<bool> ForceNewCluster;
    std::optional<std::uint32_t> SubnetSize;
    std::optional<::CDY::container_api::types::docker::SwarmSpec> Spec;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SwarmInit_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ListenAddr", &SwarmInit_RequestBody::ListenAddr),
        ::CDY::utils::json_field("AdvertiseAddr", &SwarmInit_RequestBody::AdvertiseAddr),
        ::CDY::utils::json_field("DataPathAddr", &SwarmInit_RequestBody::DataPathAddr),
        ::CDY::utils::json_field("DataPathPort", &SwarmInit_RequestBody::DataPathPort),
        ::CDY::utils::json_field("DefaultAddrPool", &SwarmInit_RequestBody::DefaultAddrPool),
        ::CDY::utils::json_field("ForceNewCluster", &SwarmInit_RequestBody::ForceNewCluster),
        ::CDY::utils::json_field("SubnetSize", &SwarmInit_RequestBody::SubnetSize),
        ::CDY::utils::json_field("Spec", &SwarmInit_RequestBody::Spec)
    };
}

using SwarmInit_Request = ::CDY::container_api::types::docker::SwarmInit_RequestBody;

using SwarmInit_Response = std::string;

struct SwarmJoin_RequestBody {
    std::optional<std::string> ListenAddr;
    std::optional<std::string> AdvertiseAddr;
    std::optional<std::string> DataPathAddr;
    std::optional<std::vector<std::string>> RemoteAddrs;
    std::optional<std::string> JoinToken;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SwarmJoin_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("ListenAddr", &SwarmJoin_RequestBody::ListenAddr),
        ::CDY::utils::json_field("AdvertiseAddr", &SwarmJoin_RequestBody::AdvertiseAddr),
        ::CDY::utils::json_field("DataPathAddr", &SwarmJoin_RequestBody::DataPathAddr),
        ::CDY::utils::json_field("RemoteAddrs", &SwarmJoin_RequestBody::RemoteAddrs),
        ::CDY::utils::json_field("JoinToken", &SwarmJoin_RequestBody::JoinToken)
    };
}

using SwarmJoin_Request = ::CDY::container_api::types::docker::SwarmJoin_RequestBody;

using SwarmUpdate_Request = ::CDY::container_api::types::docker::SwarmSpec;

struct SwarmUnlockkey_ResponseBody {
    std::optional<std::string> UnlockKey;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SwarmUnlockkey_ResponseBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("UnlockKey", &SwarmUnlockkey_ResponseBody::UnlockKey)
    };
}

using SwarmUnlockkey_Response = ::CDY::container_api::types::docker::SwarmUnlockkey_ResponseBody;

struct SwarmUnlock_RequestBody {
    std::optional<std::string> UnlockKey;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SwarmUnlock_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("UnlockKey", &SwarmUnlock_RequestBody::UnlockKey)
    };
}

using SwarmUnlock_Request = ::CDY::container_api::types::docker::SwarmUnlock_RequestBody;

using ServiceList_Response = std::vector<::CDY::container_api::types::docker::Service>;

struct ServiceCreate_RequestBody_Mode_Replicated {
    std::optional<std::int64_t> Replicas;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceCreate_RequestBody_Mode_Replicated>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Replicas", &ServiceCreate_RequestBody_Mode_Replicated::Replicas)
    };
}

struct ServiceCreate_RequestBody_Mode_Global {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceCreate_RequestBody_Mode_Global>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct ServiceCreate_RequestBody_Mode_ReplicatedJob {
    std::optional<std::int64_t> MaxConcurrent;
    std::optional<std::int64_t> TotalCompletions;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceCreate_RequestBody_Mode_ReplicatedJob>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("MaxConcurrent", &ServiceCreate_RequestBody_Mode_ReplicatedJob::MaxConcurrent),
        ::CDY::utils::json_field("TotalCompletions", &ServiceCreate_RequestBody_Mode_ReplicatedJob::TotalCompletions)
    };
}

struct ServiceCreate_RequestBody_Mode_GlobalJob {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceCreate_RequestBody_Mode_GlobalJob>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct ServiceCreate_RequestBody_Mode {
    std::optional<::CDY::container_api::types::docker::ServiceCreate_RequestBody_Mode_Replicated> Replicated;
    std::optional<::CDY::container_api::types::docker::ServiceCreate_RequestBody_Mode_Global> Global;
    std::optional<::CDY::container_api::types::docker::ServiceCreate_RequestBody_Mode_ReplicatedJob> ReplicatedJob;
    std::optional<::CDY::container_api::types::docker::ServiceCreate_RequestBody_Mode_GlobalJob> GlobalJob;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceCreate_RequestBody_Mode>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Replicated", &ServiceCreate_RequestBody_Mode::Replicated),
        ::CDY::utils::json_field("Global", &ServiceCreate_RequestBody_Mode::Global),
        ::CDY::utils::json_field("ReplicatedJob", &ServiceCreate_RequestBody_Mode::ReplicatedJob),
        ::CDY::utils::json_field("GlobalJob", &ServiceCreate_RequestBody_Mode::GlobalJob)
    };
}

struct ServiceCreate_RequestBody_UpdateConfig {
    std::optional<std::int64_t> Parallelism;
    std::optional<std::int64_t> Delay;
    std::optional<std::string> FailureAction;
    std::optional<std::int64_t> Monitor;
    std::optional<double> MaxFailureRatio;
    std::optional<std::string> Order;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceCreate_RequestBody_UpdateConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Parallelism", &ServiceCreate_RequestBody_UpdateConfig::Parallelism),
        ::CDY::utils::json_field("Delay", &ServiceCreate_RequestBody_UpdateConfig::Delay),
        ::CDY::utils::json_field("FailureAction", &ServiceCreate_RequestBody_UpdateConfig::FailureAction),
        ::CDY::utils::json_field("Monitor", &ServiceCreate_RequestBody_UpdateConfig::Monitor),
        ::CDY::utils::json_field("MaxFailureRatio", &ServiceCreate_RequestBody_UpdateConfig::MaxFailureRatio),
        ::CDY::utils::json_field("Order", &ServiceCreate_RequestBody_UpdateConfig::Order)
    };
}

struct ServiceCreate_RequestBody_RollbackConfig {
    std::optional<std::int64_t> Parallelism;
    std::optional<std::int64_t> Delay;
    std::optional<std::string> FailureAction;
    std::optional<std::int64_t> Monitor;
    std::optional<double> MaxFailureRatio;
    std::optional<std::string> Order;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceCreate_RequestBody_RollbackConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Parallelism", &ServiceCreate_RequestBody_RollbackConfig::Parallelism),
        ::CDY::utils::json_field("Delay", &ServiceCreate_RequestBody_RollbackConfig::Delay),
        ::CDY::utils::json_field("FailureAction", &ServiceCreate_RequestBody_RollbackConfig::FailureAction),
        ::CDY::utils::json_field("Monitor", &ServiceCreate_RequestBody_RollbackConfig::Monitor),
        ::CDY::utils::json_field("MaxFailureRatio", &ServiceCreate_RequestBody_RollbackConfig::MaxFailureRatio),
        ::CDY::utils::json_field("Order", &ServiceCreate_RequestBody_RollbackConfig::Order)
    };
}

struct ServiceCreate_RequestBody {
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<::CDY::container_api::types::docker::TaskSpec> TaskTemplate;
    std::optional<::CDY::container_api::types::docker::ServiceCreate_RequestBody_Mode> Mode;
    std::optional<::CDY::container_api::types::docker::ServiceCreate_RequestBody_UpdateConfig> UpdateConfig;
    std::optional<::CDY::container_api::types::docker::ServiceCreate_RequestBody_RollbackConfig> RollbackConfig;
    std::optional<std::vector<::CDY::container_api::types::docker::NetworkAttachmentConfig>> Networks;
    std::optional<::CDY::container_api::types::docker::EndpointSpec> EndpointSpec;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceCreate_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &ServiceCreate_RequestBody::Name),
        ::CDY::utils::json_field("Labels", &ServiceCreate_RequestBody::Labels),
        ::CDY::utils::json_field("TaskTemplate", &ServiceCreate_RequestBody::TaskTemplate),
        ::CDY::utils::json_field("Mode", &ServiceCreate_RequestBody::Mode),
        ::CDY::utils::json_field("UpdateConfig", &ServiceCreate_RequestBody::UpdateConfig),
        ::CDY::utils::json_field("RollbackConfig", &ServiceCreate_RequestBody::RollbackConfig),
        ::CDY::utils::json_field("Networks", &ServiceCreate_RequestBody::Networks),
        ::CDY::utils::json_field("EndpointSpec", &ServiceCreate_RequestBody::EndpointSpec)
    };
}

using ServiceCreate_Request = ::CDY::container_api::types::docker::ServiceCreate_RequestBody;

using ServiceCreate_Response = ::CDY::container_api::types::docker::ServiceCreateResponse;

using ServiceInspect_Response = ::CDY::container_api::types::docker::Service;

struct ServiceUpdate_RequestBody_Mode_Replicated {
    std::optional<std::int64_t> Replicas;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceUpdate_RequestBody_Mode_Replicated>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Replicas", &ServiceUpdate_RequestBody_Mode_Replicated::Replicas)
    };
}

struct ServiceUpdate_RequestBody_Mode_Global {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceUpdate_RequestBody_Mode_Global>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct ServiceUpdate_RequestBody_Mode_ReplicatedJob {
    std::optional<std::int64_t> MaxConcurrent;
    std::optional<std::int64_t> TotalCompletions;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceUpdate_RequestBody_Mode_ReplicatedJob>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("MaxConcurrent", &ServiceUpdate_RequestBody_Mode_ReplicatedJob::MaxConcurrent),
        ::CDY::utils::json_field("TotalCompletions", &ServiceUpdate_RequestBody_Mode_ReplicatedJob::TotalCompletions)
    };
}

struct ServiceUpdate_RequestBody_Mode_GlobalJob {
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceUpdate_RequestBody_Mode_GlobalJob>) noexcept {
    return ::CDY::utils::json_schema<>{};
}

struct ServiceUpdate_RequestBody_Mode {
    std::optional<::CDY::container_api::types::docker::ServiceUpdate_RequestBody_Mode_Replicated> Replicated;
    std::optional<::CDY::container_api::types::docker::ServiceUpdate_RequestBody_Mode_Global> Global;
    std::optional<::CDY::container_api::types::docker::ServiceUpdate_RequestBody_Mode_ReplicatedJob> ReplicatedJob;
    std::optional<::CDY::container_api::types::docker::ServiceUpdate_RequestBody_Mode_GlobalJob> GlobalJob;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceUpdate_RequestBody_Mode>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Replicated", &ServiceUpdate_RequestBody_Mode::Replicated),
        ::CDY::utils::json_field("Global", &ServiceUpdate_RequestBody_Mode::Global),
        ::CDY::utils::json_field("ReplicatedJob", &ServiceUpdate_RequestBody_Mode::ReplicatedJob),
        ::CDY::utils::json_field("GlobalJob", &ServiceUpdate_RequestBody_Mode::GlobalJob)
    };
}

struct ServiceUpdate_RequestBody_UpdateConfig {
    std::optional<std::int64_t> Parallelism;
    std::optional<std::int64_t> Delay;
    std::optional<std::string> FailureAction;
    std::optional<std::int64_t> Monitor;
    std::optional<double> MaxFailureRatio;
    std::optional<std::string> Order;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceUpdate_RequestBody_UpdateConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Parallelism", &ServiceUpdate_RequestBody_UpdateConfig::Parallelism),
        ::CDY::utils::json_field("Delay", &ServiceUpdate_RequestBody_UpdateConfig::Delay),
        ::CDY::utils::json_field("FailureAction", &ServiceUpdate_RequestBody_UpdateConfig::FailureAction),
        ::CDY::utils::json_field("Monitor", &ServiceUpdate_RequestBody_UpdateConfig::Monitor),
        ::CDY::utils::json_field("MaxFailureRatio", &ServiceUpdate_RequestBody_UpdateConfig::MaxFailureRatio),
        ::CDY::utils::json_field("Order", &ServiceUpdate_RequestBody_UpdateConfig::Order)
    };
}

struct ServiceUpdate_RequestBody_RollbackConfig {
    std::optional<std::int64_t> Parallelism;
    std::optional<std::int64_t> Delay;
    std::optional<std::string> FailureAction;
    std::optional<std::int64_t> Monitor;
    std::optional<double> MaxFailureRatio;
    std::optional<std::string> Order;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceUpdate_RequestBody_RollbackConfig>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Parallelism", &ServiceUpdate_RequestBody_RollbackConfig::Parallelism),
        ::CDY::utils::json_field("Delay", &ServiceUpdate_RequestBody_RollbackConfig::Delay),
        ::CDY::utils::json_field("FailureAction", &ServiceUpdate_RequestBody_RollbackConfig::FailureAction),
        ::CDY::utils::json_field("Monitor", &ServiceUpdate_RequestBody_RollbackConfig::Monitor),
        ::CDY::utils::json_field("MaxFailureRatio", &ServiceUpdate_RequestBody_RollbackConfig::MaxFailureRatio),
        ::CDY::utils::json_field("Order", &ServiceUpdate_RequestBody_RollbackConfig::Order)
    };
}

struct ServiceUpdate_RequestBody {
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<::CDY::container_api::types::docker::TaskSpec> TaskTemplate;
    std::optional<::CDY::container_api::types::docker::ServiceUpdate_RequestBody_Mode> Mode;
    std::optional<::CDY::container_api::types::docker::ServiceUpdate_RequestBody_UpdateConfig> UpdateConfig;
    std::optional<::CDY::container_api::types::docker::ServiceUpdate_RequestBody_RollbackConfig> RollbackConfig;
    std::optional<std::vector<::CDY::container_api::types::docker::NetworkAttachmentConfig>> Networks;
    std::optional<::CDY::container_api::types::docker::EndpointSpec> EndpointSpec;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ServiceUpdate_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &ServiceUpdate_RequestBody::Name),
        ::CDY::utils::json_field("Labels", &ServiceUpdate_RequestBody::Labels),
        ::CDY::utils::json_field("TaskTemplate", &ServiceUpdate_RequestBody::TaskTemplate),
        ::CDY::utils::json_field("Mode", &ServiceUpdate_RequestBody::Mode),
        ::CDY::utils::json_field("UpdateConfig", &ServiceUpdate_RequestBody::UpdateConfig),
        ::CDY::utils::json_field("RollbackConfig", &ServiceUpdate_RequestBody::RollbackConfig),
        ::CDY::utils::json_field("Networks", &ServiceUpdate_RequestBody::Networks),
        ::CDY::utils::json_field("EndpointSpec", &ServiceUpdate_RequestBody::EndpointSpec)
    };
}

using ServiceUpdate_Request = ::CDY::container_api::types::docker::ServiceUpdate_RequestBody;

using ServiceUpdate_Response = ::CDY::container_api::types::docker::ServiceUpdateResponse;

using TaskList_Response = std::vector<::CDY::container_api::types::docker::Task>;

using TaskInspect_Response = ::CDY::container_api::types::docker::Task;

using SecretList_Response = std::vector<::CDY::container_api::types::docker::Secret>;

struct SecretCreate_RequestBody {
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> Data;
    std::optional<::CDY::container_api::types::docker::Driver> Driver;
    std::optional<::CDY::container_api::types::docker::Driver> Templating;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<SecretCreate_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &SecretCreate_RequestBody::Name),
        ::CDY::utils::json_field("Labels", &SecretCreate_RequestBody::Labels),
        ::CDY::utils::json_field("Data", &SecretCreate_RequestBody::Data),
        ::CDY::utils::json_field("Driver", &SecretCreate_RequestBody::Driver),
        ::CDY::utils::json_field("Templating", &SecretCreate_RequestBody::Templating)
    };
}

using SecretCreate_Request = ::CDY::container_api::types::docker::SecretCreate_RequestBody;

using SecretCreate_Response = ::CDY::container_api::types::docker::IDResponse;

using SecretInspect_Response = ::CDY::container_api::types::docker::Secret;

using SecretUpdate_Request = ::CDY::container_api::types::docker::SecretSpec;

using ConfigList_Response = std::vector<::CDY::container_api::types::docker::Config>;

struct ConfigCreate_RequestBody {
    std::optional<std::string> Name;
    std::optional<std::map<std::string, std::string>> Labels;
    std::optional<std::string> Data;
    std::optional<::CDY::container_api::types::docker::Driver> Templating;
};
constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<ConfigCreate_RequestBody>) noexcept {
    return ::CDY::utils::json_schema{
        ::CDY::utils::json_field("Name", &ConfigCreate_RequestBody::Name),
        ::CDY::utils::json_field("Labels", &ConfigCreate_RequestBody::Labels),
        ::CDY::utils::json_field("Data", &ConfigCreate_RequestBody::Data),
        ::CDY::utils::json_field("Templating", &ConfigCreate_RequestBody::Templating)
    };
}

using ConfigCreate_Request = ::CDY::container_api::types::docker::ConfigCreate_RequestBody;

using ConfigCreate_Response = ::CDY::container_api::types::docker::IDResponse;

using ConfigInspect_Response = ::CDY::container_api::types::docker::Config;

using ConfigUpdate_Request = ::CDY::container_api::types::docker::ConfigSpec;

using DistributionInspect_Response = ::CDY::container_api::types::docker::DistributionInspect;

}
