cmake_minimum_required(VERSION 3.24)

project(container-dockyard-sdk 
    LANGUAGES CXX C
    VERSION 1.0
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 17)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(CDY_SDK_IS_TOP_LEVEL_DEFAULT ON)
else()
    set(CDY_SDK_IS_TOP_LEVEL_DEFAULT OFF)
endif()

option(CDY_SDK_IS_TOP_LEVEL "Whether Dockyard itself were actively developed" ${CDY_SDK_IS_TOP_LEVEL_DEFAULT})
option(CDY_SDK_BUILD_EXAMPLE "Whether to build main.cpp" ${CDY_SDK_IS_TOP_LEVEL_DEFAULT})
option(CDY_WITH_TESTS "Build and run tests" ${CDY_SDK_IS_TOP_LEVEL_DEFAULT})

if(CDY_SDK_IS_TOP_LEVEL)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cmake/CompileFlags.cmake")
    include(cmake/CompileFlags.cmake)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cmake/StandardProjectSettings.cmake")
    include(cmake/StandardProjectSettings.cmake)
endif()

add_subdirectory(dependencies/)

add_library(${PROJECT_NAME})
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

set(
    SOURCES_WRAPPER
        src/wrappers/curl/curl.cc
        src/wrappers/curl/curl_http_usocket.cc
        src/wrappers/curl/curl_headers.cc
)

set(
    SOURCES_CONTAINERS
        src/containers/podman.cc
        src/containers/podman_run.cc
)

set(
    SOURCES
        ${SOURCES_WRAPPER}
        ${SOURCES_CONTAINERS}
)
target_sources(${PROJECT_NAME} PRIVATE ${SOURCES})

target_link_libraries(container-dockyard-sdk
    PUBLIC
        CURL::libcurl
        yyjson::yyjson
)
target_include_directories(container-dockyard-sdk
    SYSTEM PRIVATE
        $<TARGET_PROPERTY:CURL::libcurl,INTERFACE_INCLUDE_DIRECTORIES>
        $<TARGET_PROPERTY:yyjson::yyjson,INTERFACE_INCLUDE_DIRECTORIES>
)

if(CDY_SDK_IS_TOP_LEVEL)
    SERVER_OPTIMIZE(${PROJECT_NAME} PRIVATE)
endif()
# ---- Tests ----
include(CTest)

if(BUILD_TESTING AND CDY_WITH_TESTS)

    file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cc"
    )

    add_executable(cdy_tests ${TEST_SOURCES})

    target_link_libraries(cdy_tests PRIVATE
        container-dockyard-sdk
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(cdy_tests)

    SERVER_OPTIMIZE(cdy_tests PRIVATE)
    add_custom_target(check
        COMMAND ${CMAKE_CTEST_COMMAND} -C $<CONFIG> --output-on-failure
        DEPENDS cdy_tests
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
        USES_TERMINAL
    )
endif()

# ---- Examples ----
if(CDY_SDK_BUILD_EXAMPLE)
    add_executable(example-main src/main.cc)
    target_link_libraries(example-main PRIVATE ${PROJECT_NAME})
endif()