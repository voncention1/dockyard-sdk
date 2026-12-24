#ifndef CDY_CONTAINER_TYPES_API
#define CDY_CONTAINER_TYPES_API

#include "docker.hpp"
#include "podman.hpp"

namespace CDY::container_api::types {
    enum class ApiType : uint16_t {
        Version,
        Ping,
        CreateContainer,
        StartContainer,
        StopContainer,
        ExistContainer,
        RemoveContainer,
        ImagesExist,
        Undefined
    };
}

#endif /* CDY_CONTAINER_TYPES_API */