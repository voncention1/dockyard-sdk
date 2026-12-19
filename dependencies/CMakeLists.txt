# Dependencies.cmake
#
# Finds libcurl and yyjson on the system; if any is missing,
# downloads and builds it with FetchContent.

cmake_minimum_required(VERSION 3.24) # FIND_PACKAGE_ARGS needs 3.24+

include(FetchContent)

option(DEPENDENCIES_FORCE_FETCH "Always fetch dependencies, ignore system ones" OFF)
option(DEPENDENCIES_NO_FETCH    "Never fetch; require system packages"          OFF)

if(DEPENDENCIES_FORCE_FETCH AND DEPENDENCIES_NO_FETCH)
  message(FATAL_ERROR "DEPENDENCIES_FORCE_FETCH and DEPENDENCIES_NO_FETCH are mutually exclusive")
endif()

if(DEPENDENCIES_FORCE_FETCH)
  set(FETCHCONTENT_TRY_FIND_PACKAGE_MODE NEVER)
elseif(DEPENDENCIES_NO_FETCH)
  # Turns every find_package fallback into a hard requirement.
  set(FETCHCONTENT_TRY_FIND_PACKAGE_MODE ALWAYS)
  set(_dependencies_required REQUIRED)
else()
  set(FETCHCONTENT_TRY_FIND_PACKAGE_MODE OPT_IN) # system first, then fetch
endif()

# Fetched deps are built static and kept out of `install`.
set(_dependencies_saved_shared "${BUILD_SHARED_LIBS}")
set(BUILD_SHARED_LIBS OFF)

# -- libcurl --
set(BUILD_CURL_EXE      OFF CACHE BOOL "" FORCE)
set(_dependencies_saved_build_testing "${BUILD_TESTING}")
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
set(CURL_USE_LIBPSL     OFF CACHE BOOL "" FORCE)
set(CURL_USE_OPENSSL    ON  CACHE BOOL "" FORCE)
set(CURL_DISABLE_LDAP   ON  CACHE BOOL "" FORCE)

FetchContent_Declare(
  curl
  GIT_REPOSITORY https://github.com/curl/curl.git
  GIT_TAG        curl-8_11_1
  GIT_SHALLOW    TRUE
  FIND_PACKAGE_ARGS NAMES CURL ${_dependencies_required}
)

# -- yyjson --
set(YYJSON_BUILD_TESTS     OFF CACHE BOOL "" FORCE)
set(YYJSON_BUILD_MISC      OFF CACHE BOOL "" FORCE)
set(YYJSON_BUILD_DOC       OFF CACHE BOOL "" FORCE)
set(YYJSON_INSTALL         OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  yyjson
  GIT_REPOSITORY https://github.com/ibireme/yyjson.git
  GIT_TAG        0.10.0
  GIT_SHALLOW    TRUE
  FIND_PACKAGE_ARGS NAMES yyjson CONFIG ${_dependencies_required}
)

# -- GoogleTest --

if(CDY_WITH_TESTS)
  set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
  set(BUILD_GMOCK    OFF CACHE BOOL "" FORCE)

  FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.15.2
    GIT_SHALLOW    TRUE
    FIND_PACKAGE_ARGS NAMES GTest CONFIG ${_dependencies_required}
  )

endif()

# -- go! ---
if(CDY_WITH_TESTS)
  FetchContent_MakeAvailable(curl yyjson googletest)
else()
  FetchContent_MakeAvailable(curl yyjson)
endif()

set(BUILD_SHARED_LIBS "${_dependencies_saved_shared}")

if(DEFINED _dependencies_saved_build_testing)
  set(BUILD_TESTING "${_dependencies_saved_build_testing}" CACHE BOOL "" FORCE)
endif()

# -- normalise target names & report --
if(NOT TARGET CURL::libcurl)
  if(TARGET libcurl)
    add_library(CURL::libcurl ALIAS libcurl)
  endif()
endif()

if(NOT TARGET yyjson::yyjson)
  if(TARGET yyjson)
    add_library(yyjson::yyjson ALIAS yyjson)
  endif()
endif()

set(_required_targets
  CURL::libcurl
  yyjson::yyjson
)

if(CDY_WITH_TESTS)
  list(APPEND _required_targets
    GTest::gtest
    GTest::gtest_main
  )
endif()

foreach(_t IN LISTS _required_targets)
  if(NOT TARGET ${_t})
    message(FATAL_ERROR "Dependencies.cmake: target ${_t} is still missing")
  endif()
endforeach()

if(CDY_WITH_TESTS)
  foreach(_dep curl yyjson googletest)
    string(TOLOWER "${_dep}" _lower)
    if(${_lower}_POPULATED)
      message(STATUS "Dependencies: ${_dep} -> fetched from source")
    else()
      message(STATUS "Dependencies: ${_dep} -> found on system")
    endif()
  endforeach()
else()
  foreach(_dep curl yyjson)
    string(TOLOWER "${_dep}" _lower)
    if(${_lower}_POPULATED)
      message(STATUS "Dependencies: ${_dep} -> fetched from source")
    else()
      message(STATUS "Dependencies: ${_dep} -> found on system")
    endif()
  endforeach()
endif()