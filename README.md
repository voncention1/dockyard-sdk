# Dockyard SDK

A simple, lightweight C++ abstraction for Podman.

Dockyard SDK provides a straightforward C++ interface for interacting with Podman, making container management easier to integrate into native C++ applications.

Instead of manually invoking Podman commands and handling their output, Dockyard SDK aims to provide a cleaner, more convenient way to work with containers programmatically.

## Features
- Podman integration — Interact with Podman from C++.
- Native C++ — Designed for modern C++ applications.
- Lightweight — Minimal abstraction over existing Podman functionality.

### Requirements
- A C++ compiler supporting C++20.
- CMake 3.24.
- Podman installed and configured.

# Installation

```sh
git clone https://github.com/voncention1/dockyard-sdk/
cd dockyard-sdk
```
# Build
```sh
cmake -B build -S .
cmake --build build
```

### Usage
Basic example:
```cpp
#include <cdy/container_api/podman.hpp>

#include <iostream>
#include <string>

int main() {
    using namespace CDY::container_api;

    // Connect to the Podman Unix socket.
    Podman podman("/run/user/1000/podman/podman.sock");

    // Queue a request.
    auto request = podman.info();

    if (!request) {
        std::cerr << "Failed to queue info request\n";
        return 1;
    }

    // Execute queued requests.
    auto result = podman.run();

    if (!result) {
        std::cerr << "Request execution failed: "
                  << result.error() << '\n';
        return 1;
    }

    // Process responses.
    for (const auto& response : result.value()) {
        std::cout << "HTTP Status: "
                  << response.status_code << '\n';

        std::cout << "Request ID: "
                  << response.id << '\n';
    }

    return 0;
}

```

Batching operations:
```cpp
#include <cdy/container_api/podman.hpp>

#include <iostream>
#include <type_traits>
#include <variant>

int main() {
    using namespace CDY::container_api;

    Podman podman("/run/user/1000/podman/podman.sock");

    // Queue requests.
    auto version = podman.version();
    auto info    = podman.info();
    auto df      = podman.df();

    // Execute all pending requests.
    auto result = podman.run();

    if (!result) {
        std::cerr << result.error() << '\n';
        return 1;
    }

    for (const auto& response : result.value()) {
        std::cout << "Request ID: " << response.id
                  << ", Status: " << response.status_code
                  << '\n';

        std::visit([](const auto& body) {
            using T = std::decay_t<decltype(body)>;

            if constexpr (std::is_same_v<T, types::podman::LibpodVersion>) {
                std::cout << "Podman Version: "
                          << body.Version.value_or("Unknown") << '\n';

                std::cout << "API Version: "
                          << body.APIVersion.value_or("Unknown") << '\n';

                std::cout << "Go Version: "
                          << body.GoVersion.value_or("Unknown") << '\n';

                std::cout << "Git Commit: "
                          << body.GitCommit.value_or("Unknown") << '\n';

                std::cout << "OS: "
                          << body.Os.value_or("Unknown") << '\n';

                std::cout << "Architecture: "
                          << body.OsArch.value_or("Unknown") << '\n';
            } else {
                // Handle other response types.
                // Process the specific response type.
            // Access its fields here.
            /*
                Available types:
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
            */
                std::cout << "Received another response type\n";
            }
        }, response.body);
    }

    return 0;
}

```

More usage examples and API documentation soon!

# Project Status

Dockyard SDK is currently under development. APIs and functionality may change between releases.

Upcoming support for Docker in the future

# Contributing

Contributions, suggestions, and bug reports are welcome.

Feel free to open an issue or submit a pull request.

# License

The project is licensed under MIT License. For more information, see LICENSE file.

## Acknowledgements
- [libcurl](https://curl.se/) — Requests handling
- [yyjson](https://github.com/ibireme/yyjson) — JSON parser
- [ankerl/unordered_dense](https://github.com/martinus/unordered_dense) — Better unordered_map
#### Development libraries
- [googletest](https://github.com/google/googletest) — Testing suite