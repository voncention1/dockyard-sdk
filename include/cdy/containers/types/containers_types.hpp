#ifndef CDY_CONTAINER_TYPES_API
#define CDY_CONTAINER_TYPES_API

#include "docker.hpp"
#include "podman.hpp"

namespace CDY::container_api::types {
    enum class ApiType : uint16_t {
        Version,
        Ping,
        Info,
        Df,
        CreateContainer,
        StartContainer,
        StopContainer,
        ExistContainer,
        KillContainer,
        RemoveContainer,
        UpdateContainer,
        InspectContainer,
        WaitContainer,
        AttachContainer,
        NetworksInspect,
        NetworksCreate,
        NetworksRemove,
        ImagesList,
        ImagesExist,
        ImagesPull,
        Undefined
    };
}

#endif /* CDY_CONTAINER_TYPES_API */