// podman_test.cpp
//
// Integration tests for CDY::container_api::Podman (libpod endpoints).
// Needs a live rootless Podman service on kSocket. Everything, including
// setup, assertions and cleanup, goes through the wrapper (no shell-outs).
//
// Notes
//  * Tests that need an image skip unless alpine is already in the service's
//    store. The pull test is opt-in (needs network):  CDY_PODMAN_TEST_PULL=1
//  * Streaming endpoints (logs/stats/attach/events) are intentionally absent.
//  * Libpod expectations (from the libpod API, not verified against your
//    build): create 201, start/stop/kill 204 (304 if nothing to do),
//    remove 200 + [{Id,Err}] (compat returned 204), exists 204/404,
//    wait -> plain integer exit code.
//  * containers_create() takes only the spec; the container name travels in
//    spec.name (libpod ignores a ?name= query).

#include <gtest/gtest.h>

#include <unistd.h>

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <optional>
#include <string>
#include <variant>
#include <vector>

#include <cdy/containers/podman.hpp>

using namespace CDY::container_api;
namespace pt = CDY::container_api::types::podman;
using types::ApiType;

namespace {

constexpr const char *kSocket = "/run/user/1000/podman/podman.sock";
constexpr int kTimeout = 5000;
constexpr int kPullTimeout = 120000;
constexpr const char *kAlpine = "docker.io/library/alpine:latest";

template <typename T> const T *body_as(const podman_response &r) {
  return std::get_if<T>(&r.body);
}

// Error message from whichever body type has an `error` member (if any).
std::string explain(const podman_response &r) {
  return std::visit(
      [](const auto &b) -> std::string {
        if constexpr (requires { b.error; }) {
          if (b.error && b.error->message)
            return "podman says: " + *b.error->message;
        }
        return {};
      },
      r.body);
}

#define EXPECT_STATUS(resp, code)                                              \
  EXPECT_EQ((resp).status_code, code) << explain(resp)

::testing::AssertionResult queued(std::optional<const char *> err) {
  if (err)
    return ::testing::AssertionFailure() << "queue failed: " << *err;
  return ::testing::AssertionSuccess();
}

std::string unique_name(const std::string &tag) {
  return "cdy-test-" + tag + "-" + std::to_string(::getpid());
}

pt::ContainerCreateLibpod_Request make_spec(const std::string &image,
                                            std::vector<std::string> cmd) {
  pt::ContainerCreateLibpod_Request spec;
  spec.image = image;
  spec.command = std::move(cmd);
  return spec;
}

pt::RemoveContainerConfig force_remove_cfg() {
  pt::RemoveContainerConfig c;
  c.set_force().set_ignore().set_timeout(1);
  return c;
}

class PodmanTest : public ::testing::Test {
protected:
  void SetUp() override {
    if (!std::filesystem::exists(kSocket))
      GTEST_SKIP() << "Podman socket not found at " << kSocket;
  }

  void TearDown() override {
    Podman cleaner{kSocket};
    if (!created_.empty()) {
      for (const auto &name : created_) {
        (void)cleaner.containers_remove(
            name, std::optional<pt::RemoveContainerConfig>{force_remove_cfg()});
      }
      (void)cleaner.run(kTimeout);
    }
    // networks only after their containers are gone (separate run)
    if (!networks_.empty()) {
      for (const auto &name : networks_) {
        pt::NetworksRemoveConfig cfg;
        cfg.set_force().set_ignore();
        (void)cleaner.networks_remove(name, std::move(cfg));
      }
      (void)cleaner.run(kTimeout);
    }
  }

  // Runs the queue and expects exactly one response.
  std::optional<podman_response> run_one(int timeout = kTimeout) {
    auto r = podman.run(timeout);
    if (!r) {
      ADD_FAILURE() << "run() failed: " << r.error();
      return std::nullopt;
    }
    if (r->size() != 1) {
      ADD_FAILURE() << "expected 1 response, got " << r->size();
      return std::nullopt;
    }
    return std::move(r->front());
  }

  // Create with the name set inside the spec (libpod takes it from the body).
  // Tracks the container for cleanup. Returns HTTP status or -1.
  long create_named(const std::string &name, const std::string &image,
                    std::vector<std::string> cmd) {
    auto spec = make_spec(image, std::move(cmd));
    spec.name = name;
    return create_spec(name, std::move(spec));
  }

  long create_spec(const std::string &name, pt::ContainerCreateLibpod_Request spec) {
    created_.push_back(name);
    spec.name = name;
    if (!queued(podman.containers_create(std::move(spec))))
      return -1;
    auto r = run_one();
    return r ? r->status_code : -1;
  }

  long start(const std::string &name) {
    if (!queued(podman.containers_start(name)))
      return -1;
    auto r = run_one();
    return r ? r->status_code : -1;
  }

  long stop_fast(const std::string &name) {
    pt::StopContainerConfig cfg;
    cfg.timeout = 1; // `sleep` as PID 1 ignores SIGTERM; don't wait 10s
    if (!queued(podman.containers_stop(
            name, std::optional<pt::StopContainerConfig>{cfg})))
      return -1;
    auto r = run_one();
    return r ? r->status_code : -1;
  }

  long exists(const std::string &name) {
    if (!queued(podman.containers_exists(name)))
      return -1;
    auto r = run_one();
    return r ? r->status_code : -1;
  }

  bool alpine_present() {
    if (!queued(podman.images_exists(kAlpine)))
      return false;
    auto r = run_one();
    return r && r->status_code == 204;
  }

  std::optional<podman_response> inspect(const std::string &name) {
    if (!queued(podman.containers_inspect(name, false)))
      return std::nullopt;
    return run_one();
  }

  // Creates a uniquely named network and tracks it for cleanup.
  long create_network(const std::string &name) {
    networks_.push_back(name);
    pt::NetworkCreateLibpod_Request req;
    req.name = name;
    req.driver = "bridge";
    if (!queued(podman.networks_create(std::move(req), false)))
      return -1;
    auto r = run_one();
    return r ? r->status_code : -1;
  }

  Podman podman{kSocket};
  std::vector<std::string> created_;
  std::vector<std::string> networks_;
};

#define REQUIRE_ALPINE()                                                       \
  do {                                                                         \
    if (!alpine_present())                                                     \
      GTEST_SKIP() << "alpine not in the service's store: " << kAlpine;        \
  } while (0)

} // namespace

// ============================================================== system ====

TEST_F(PodmanTest, VersionReturns200WithPopulatedBody) {
  ASSERT_TRUE(queued(podman.version()));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 200);
  EXPECT_EQ(resp->request_type, ApiType::Version);

  const auto *v = body_as<pt::LibpodVersion>(*resp);
  ASSERT_NE(v, nullptr);
  ASSERT_TRUE(v->Version);
  EXPECT_FALSE(v->Version->empty());
  ASSERT_TRUE(v->Os);
  EXPECT_EQ(*v->Os, "linux");
}

TEST_F(PodmanTest, PingReturns200AndVersionHeaders) {
  ASSERT_TRUE(queued(podman._ping()));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 200);
  EXPECT_EQ(resp->request_type, ApiType::Ping);

  const auto *p = body_as<pt::SystemPing_Headers>(*resp);
  ASSERT_NE(p, nullptr);
  EXPECT_FALSE(p->Libpod_API_Version.empty());
  EXPECT_FALSE(p->APIVersion.empty());
}

TEST_F(PodmanTest, InfoReturnsHostStoreAndVersion) {
  ASSERT_TRUE(queued(podman.info()));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 200);

  const auto *i = body_as<pt::SystemInfoLibpod_Response>(*resp);
  ASSERT_NE(i, nullptr);
  ASSERT_TRUE(i->host);
  ASSERT_TRUE(i->host->os);
  EXPECT_EQ(*i->host->os, "linux");
  ASSERT_TRUE(i->host->arch);
  EXPECT_FALSE(i->host->arch->empty());
  // the test socket lives under /run/user/<uid>, i.e. a rootless service
  ASSERT_TRUE(i->host->security);
  ASSERT_TRUE(i->host->security->rootless);
  EXPECT_TRUE(*i->host->security->rootless);

  ASSERT_TRUE(i->store);
  ASSERT_TRUE(i->store->graphRoot);
  EXPECT_FALSE(i->store->graphRoot->empty());

  ASSERT_TRUE(i->version);
  ASSERT_TRUE(i->version->Version);
  EXPECT_FALSE(i->version->Version->empty());
}

TEST_F(PodmanTest, DfReturns200) {
  ASSERT_TRUE(queued(podman.df()));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 200);
  const auto *d = body_as<pt::SystemDataUsage_Response>(*resp);
  ASSERT_NE(d, nullptr);
  EXPECT_FALSE(d->error.has_value());
}

// ============================================================ run() misc ====

TEST_F(PodmanTest, RunWithNothingQueuedIsEmptySuccess) {
  auto r = podman.run(kTimeout);
  ASSERT_TRUE(r) << r.error();
  EXPECT_TRUE(r->empty());
}

TEST_F(PodmanTest, ClientIsReusableAcrossRuns) {
  for (int i = 0; i < 3; ++i) {
    ASSERT_TRUE(queued(podman.version()));
    auto resp = run_one();
    ASSERT_TRUE(resp) << "iteration " << i;
    EXPECT_STATUS(*resp, 200);
  }
}

TEST_F(PodmanTest, SecondRunAfterSuccessIsEmpty) {
  ASSERT_TRUE(queued(podman.version()));
  ASSERT_TRUE(run_one());
  auto again = podman.run(kTimeout);
  ASSERT_TRUE(again) << again.error();
  EXPECT_TRUE(again->empty());
}

TEST_F(PodmanTest, TwoRequestsInOneRunBothReturn) {
  ASSERT_TRUE(queued(podman.version()));
  ASSERT_TRUE(queued(podman.version()));
  auto r = podman.run(kTimeout);
  ASSERT_TRUE(r) << r.error();
  ASSERT_EQ(r->size(), 2u);
  for (const auto &resp : *r) {
    EXPECT_STATUS(resp, 200);
    EXPECT_EQ(resp.request_type, ApiType::Version);
  }
  EXPECT_FALSE((*r)[0].id == (*r)[1].id);
}

// Responses are matched by request_type/id, never by position.
TEST_F(PodmanTest, MixedBatchIsCorrelatedByTypeNotPosition) {
  ASSERT_TRUE(queued(podman.version()));
  ASSERT_TRUE(queued(podman.containers_exists(unique_name("ghost"))));
  ASSERT_TRUE(
      queued(podman.images_exists("localhost/cdy-does-not-exist:never")));

  auto r = podman.run(kTimeout);
  ASSERT_TRUE(r) << r.error();
  ASSERT_EQ(r->size(), 3u);

  bool saw_version = false, saw_container = false, saw_image = false;
  for (const auto &resp : *r) {
    switch (resp.request_type) {
    case ApiType::Version:
      EXPECT_FALSE(saw_version);
      saw_version = true;
      EXPECT_STATUS(resp, 200);
      EXPECT_NE(body_as<pt::LibpodVersion>(resp), nullptr);
      break;
    case ApiType::ExistContainer:
      EXPECT_FALSE(saw_container);
      saw_container = true;
      EXPECT_STATUS(resp, 404);
      EXPECT_NE(body_as<pt::ContainerExistsLibpod_Response>(resp), nullptr);
      break;
    case ApiType::ImagesExist:
      EXPECT_FALSE(saw_image);
      saw_image = true;
      EXPECT_STATUS(resp, 404);
      EXPECT_NE(body_as<pt::ImageExistLibpod_Response>(resp), nullptr);
      break;
    default:
      ADD_FAILURE() << "unexpected request_type";
    }
  }
  EXPECT_TRUE(saw_version && saw_container && saw_image);
}

// An error status (404) in one request must not disturb the others.
TEST_F(PodmanTest, ErrorStatusInOneRequestKeepsTheRest) {
  ASSERT_TRUE(queued(podman.containers_stop(unique_name("ghost"))));
  ASSERT_TRUE(queued(podman.version()));

  auto r = podman.run(kTimeout);
  ASSERT_TRUE(r) << r.error();
  ASSERT_EQ(r->size(), 2u);
  for (const auto &resp : *r) {
    if (resp.request_type == ApiType::Version)
      EXPECT_STATUS(resp, 200);
    else
      EXPECT_STATUS(resp, 404);
  }
}

TEST(PodmanNoSocket, BadSocketPathFailsAtQueueOrRun) {
  Podman p{"/nonexistent/podman.sock"};
  if (p.version().has_value()) {
    SUCCEED() << "rejected while queuing";
    return;
  }
  EXPECT_FALSE(p.run(kTimeout)) << "expected an error for a missing socket";
}

TEST(PodmanNoSocket, FailedRunLeavesNoStaleRequests) {
  Podman p{"/nonexistent/podman.sock"};
  if (p.version().has_value())
    GTEST_SKIP() << "rejected while queuing";
  ASSERT_FALSE(p.run(kTimeout));

  auto again = p.run(kTimeout);
  ASSERT_TRUE(again) << again.error();
  EXPECT_TRUE(again->empty());
}

// ================================================================ images ====

TEST_F(PodmanTest, ImagesExistsFalseForUnknownImage) {
  ASSERT_TRUE(queued(podman.images_exists("localhost/cdy-does-not-exist:never")));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 404);
  const auto *b = body_as<pt::ImageExistLibpod_Response>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_FALSE(b->exists);
}

TEST_F(PodmanTest, ImagesExistsTrueWhenPresent) {
  REQUIRE_ALPINE();
  ASSERT_TRUE(queued(podman.images_exists(kAlpine)));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 204);
  const auto *b = body_as<pt::ImageExistLibpod_Response>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_TRUE(b->exists);
}

static bool lists_alpine(const pt::ImageListLibpod_Response &images) {
  auto has = [](const std::optional<std::vector<std::string>> &v) {
    return v && std::any_of(v->begin(), v->end(), [](const std::string &s) {
             return s.find("library/alpine") != std::string::npos;
           });
  };
  return std::any_of(images.begin(), images.end(), [&](const auto &img) {
    return has(img.Names) || has(img.RepoTags);
  });
}

TEST_F(PodmanTest, ImagesListContainsAlpine) {
  REQUIRE_ALPINE();
  ASSERT_TRUE(queued(podman.images_list()));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 200);
  EXPECT_EQ(resp->request_type, ApiType::ImagesList);
  const auto *b = body_as<pt::ImageListLibpod_Response>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_TRUE(lists_alpine(*b));
}

TEST_F(PodmanTest, ImagesListWithReferenceFilter) {
  REQUIRE_ALPINE();
  pt::ImagesListConfig cfg;
  cfg.filters = R"({"reference":["docker.io/library/alpine"]})";
  cfg.all = false;
  ASSERT_TRUE(queued(podman.images_list(std::optional<pt::ImagesListConfig>{cfg})));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 200);
  const auto *b = body_as<pt::ImageListLibpod_Response>(*resp);
  ASSERT_NE(b, nullptr);
  ASSERT_FALSE(b->empty());
  EXPECT_TRUE(lists_alpine(*b));
}

// Invalid reference: rejected by Podman without touching the network.
TEST_F(PodmanTest, ImagesPullInvalidReferenceIsAnError) {
  pt::ImagesPullConfig cfg;
  cfg.reference = "Invalid/UPPER:tag";
  cfg.set_quiet(true).set_tlsVerify(true);
  ASSERT_TRUE(queued(podman.images_pull(std::move(cfg))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_GE(resp->status_code, 400);
  EXPECT_FALSE(explain(*resp).empty());
}

// Opt-in: needs network access to docker.io.   CDY_PODMAN_TEST_PULL=1
TEST_F(PodmanTest, ImagesPullAlpineQuiet) {
  if (!std::getenv("CDY_PODMAN_TEST_PULL"))
    GTEST_SKIP() << "set CDY_PODMAN_TEST_PULL=1 to run (needs network)";

  pt::ImagesPullConfig cfg;
  cfg.reference = kAlpine;
  cfg.set_quiet(true).set_tlsVerify(true);
  ASSERT_TRUE(queued(podman.images_pull(std::move(cfg))));
  auto resp = run_one(kPullTimeout);
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 200);

  const auto *b = body_as<pt::ImagePullLibpod_Response>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_FALSE(b->error_rep.has_value()) << b->error_rep.value_or("");
  ASSERT_TRUE(b->images);
  EXPECT_FALSE(b->images->empty());
  EXPECT_TRUE(alpine_present());
}

// =============================================================== create ====

TEST_F(PodmanTest, CreateWithMissingImageReturns404) {
  const auto name = unique_name("noimage");
  EXPECT_EQ(create_named(name, "localhost/cdy-does-not-exist:never", {"true"}), 404);
  EXPECT_EQ(exists(name), 404); // nothing should have been created
}

TEST_F(PodmanTest, CreateReturns201WithId) {
  REQUIRE_ALPINE();
  const auto name = unique_name("ok");

  auto spec = make_spec(kAlpine, {"sleep", "30"});
  spec.name = name;
  created_.push_back(name);
  ASSERT_TRUE(queued(podman.containers_create(std::move(spec))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 201);

  const auto *b = body_as<pt::ContainerCreateLibpod_Response>(*resp);
  ASSERT_NE(b, nullptr);
  ASSERT_TRUE(b->Id);
  EXPECT_FALSE(b->Id->empty());
  EXPECT_EQ(exists(name), 204);
}

// No name in the spec: Podman generates one; track it by the returned Id.
TEST_F(PodmanTest, CreateWithoutNameStillSucceeds) {
  REQUIRE_ALPINE();
  ASSERT_TRUE(queued(
      podman.containers_create(make_spec(kAlpine, {"sleep", "30"}))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  ASSERT_EQ(resp->status_code, 201) << explain(*resp);
  const auto *b = body_as<pt::ContainerCreateLibpod_Response>(*resp);
  ASSERT_NE(b, nullptr);
  ASSERT_TRUE(b->Id);
  created_.push_back(*b->Id); // remove works by id too
  EXPECT_EQ(exists(*b->Id), 204);
}

// Libpod reports a name clash as a 5xx ("name ... is already in use"), compat
// as 409, so only require an error status and a message.
TEST_F(PodmanTest, CreateDuplicateNameIsRejected) {
  REQUIRE_ALPINE();
  const auto name = unique_name("dup");
  ASSERT_EQ(create_named(name, kAlpine, {"sleep", "30"}), 201);

  auto spec = make_spec(kAlpine, {"sleep", "30"});
  spec.name = name;
  ASSERT_TRUE(queued(podman.containers_create(std::move(spec))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_GE(resp->status_code, 400);
  EXPECT_NE(explain(*resp).find("already in use"), std::string::npos)
      << explain(*resp);
}

TEST_F(PodmanTest, CreateWithEnvLabelsAndLimitsIsAccepted) {
  REQUIRE_ALPINE();
  const auto name = unique_name("spec");
  auto spec = make_spec(kAlpine, {"sleep", "30"});
  spec.name = name;
  spec.env = std::map<std::string, std::string>{{"FOO", "bar"}};
  spec.labels = std::map<std::string, std::string>{{"cdy.test", "1"}};
  spec.hostname = "cdy-host";
  spec.remove = false;
  EXPECT_EQ(create_spec(name, std::move(spec)), 201);
}

// =============================================================== exists ====

TEST_F(PodmanTest, ContainersExistsFalseForUnknown) {
  ASSERT_TRUE(queued(podman.containers_exists(unique_name("ghost"))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 404);
  const auto *b = body_as<pt::ContainerExistsLibpod_Response>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_FALSE(b->exists);
}

// ========================================================== start / stop ====

TEST_F(PodmanTest, StartUnknownContainerReturns404) {
  EXPECT_EQ(start(unique_name("ghost")), 404);
}

TEST_F(PodmanTest, StartReturns204AndSetsStartedBit) {
  REQUIRE_ALPINE();
  const auto name = unique_name("start");
  ASSERT_EQ(create_named(name, kAlpine, {"sleep", "30"}), 201);

  ASSERT_TRUE(queued(podman.containers_start(name)));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 204);

  const auto *b = body_as<pt::ContainerStart_Response>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_TRUE(b->flags_bitmask & pt::StartContainerResponse::container_started_mask);
  EXPECT_TRUE(b->running());
}

TEST_F(PodmanTest, StartAlreadyRunningReturns304WithoutStartedBit) {
  REQUIRE_ALPINE();
  const auto name = unique_name("start2");
  ASSERT_EQ(create_named(name, kAlpine, {"sleep", "30"}), 201);
  ASSERT_EQ(start(name), 204);

  ASSERT_TRUE(queued(podman.containers_start(name)));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 304);
  const auto *b = body_as<pt::ContainerStart_Response>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_FALSE(b->flags_bitmask & pt::StartContainerResponse::container_started_mask);
}

TEST_F(PodmanTest, StopRunningContainerReturns204) {
  REQUIRE_ALPINE();
  const auto name = unique_name("stop");
  ASSERT_EQ(create_named(name, kAlpine, {"sleep", "30"}), 201);
  ASSERT_EQ(start(name), 204);

  pt::StopContainerConfig cfg;
  cfg.timeout = 1;
  ASSERT_TRUE(queued(podman.containers_stop(name, std::optional<pt::StopContainerConfig>{cfg})));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 204);
  const auto *b = body_as<pt::ContainerStop_Response>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_TRUE(b->stopped());
  EXPECT_FALSE(b->already_stopped());
}

TEST_F(PodmanTest, StopAlreadyStoppedReturns304) {
  REQUIRE_ALPINE();
  const auto name = unique_name("stop2");
  ASSERT_EQ(create_named(name, kAlpine, {"sleep", "30"}), 201);
  ASSERT_EQ(start(name), 204);
  ASSERT_EQ(stop_fast(name), 204);

  ASSERT_TRUE(queued(podman.containers_stop(name)));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 304);
  const auto *b = body_as<pt::ContainerStop_Response>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_TRUE(b->already_stopped());
}

TEST_F(PodmanTest, StopUnknownContainerReturns404) {
  ASSERT_TRUE(queued(podman.containers_stop(unique_name("ghost"))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 404);
  const auto *b = body_as<pt::ContainerStop_Response>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_FALSE(b->stopped());
  EXPECT_TRUE(b->error.has_value());
}

TEST_F(PodmanTest, KillRunningContainerReturns204) {
  REQUIRE_ALPINE();
  const auto name = unique_name("kill");
  ASSERT_EQ(create_named(name, kAlpine, {"sleep", "30"}), 201);
  ASSERT_EQ(start(name), 204);

  ASSERT_TRUE(queued(podman.containers_kill(name)));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 204);
  EXPECT_EQ(resp->request_type, ApiType::KillContainer);
  const auto *b = body_as<pt::ContainerKillLibpod_Response>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_TRUE(b->success);
}

TEST_F(PodmanTest, KillUnknownContainerReturns404) {
  ASSERT_TRUE(queued(podman.containers_kill(unique_name("ghost"))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 404);
  const auto *b = body_as<pt::ContainerKillLibpod_Response>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_FALSE(b->success);
  EXPECT_TRUE(b->error.has_value());
}

// ================================================================ remove ====

TEST_F(PodmanTest, RemoveStoppedContainerReturnsReportThenGone) {
  REQUIRE_ALPINE();
  const auto name = unique_name("rm");
  ASSERT_EQ(create_named(name, kAlpine, {"true"}), 201);

  ASSERT_TRUE(queued(podman.containers_remove(name)));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 200); // libpod: 200 + [{Id,Err}] (compat was 204)
  EXPECT_EQ(resp->request_type, ApiType::RemoveContainer);

  const auto *b = body_as<pt::ContainerDeleteLibpod_Response>(*resp);
  ASSERT_NE(b, nullptr);
  ASSERT_EQ(b->size(), 1u);
  ASSERT_TRUE((*b)[0].Id);
  EXPECT_FALSE((*b)[0].Id->empty());
  EXPECT_FALSE((*b)[0].Err && !(*b)[0].Err->empty());

  EXPECT_EQ(exists(name), 404);
}

TEST_F(PodmanTest, RemoveRunningContainerWithoutForceFails) {
  REQUIRE_ALPINE();
  const auto name = unique_name("rm-run");
  ASSERT_EQ(create_named(name, kAlpine, {"sleep", "30"}), 201);
  ASSERT_EQ(start(name), 204);

  ASSERT_TRUE(queued(podman.containers_remove(name)));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_GE(resp->status_code, 400); // 409: container is running
  EXPECT_EQ(exists(name), 204);
}

TEST_F(PodmanTest, RemoveRunningContainerWithForceSucceeds) {
  REQUIRE_ALPINE();
  const auto name = unique_name("rm-force");
  ASSERT_EQ(create_named(name, kAlpine, {"sleep", "30"}), 201);
  ASSERT_EQ(start(name), 204);

  pt::RemoveContainerConfig cfg;
  cfg.set_force().set_timeout(1);
  ASSERT_TRUE(queued(podman.containers_remove(name, std::optional<pt::RemoveContainerConfig>{cfg})));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 200);
  EXPECT_EQ(exists(name), 404);
}

TEST_F(PodmanTest, RemoveUnknownContainerReturns404WithError) {
  ASSERT_TRUE(queued(podman.containers_remove(unique_name("ghost"))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 404);
  const auto *b = body_as<pt::ContainerDeleteLibpod_Response>(*resp);
  ASSERT_NE(b, nullptr);
  ASSERT_EQ(b->size(), 1u);
  EXPECT_TRUE((*b)[0].error.has_value());
}

// =============================================================== inspect ====

TEST_F(PodmanTest, InspectCreatedContainer) {
  REQUIRE_ALPINE();
  const auto name = unique_name("insp");
  auto spec = make_spec(kAlpine, {"sleep", "30"});
  spec.name = name;
  spec.labels = std::map<std::string, std::string>{{"cdy.test", "1"}};
  ASSERT_EQ(create_spec(name, std::move(spec)), 201);

  auto resp = inspect(name);
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 200);
  EXPECT_EQ(resp->request_type, ApiType::InspectContainer);

  const auto *d = body_as<pt::ContainerInspectLibpod_Response>(*resp);
  ASSERT_NE(d, nullptr);
  ASSERT_TRUE(d->Id);
  EXPECT_FALSE(d->Id->empty());
  ASSERT_TRUE(d->Name);
  EXPECT_EQ(*d->Name, name);
  ASSERT_TRUE(d->State);
  ASSERT_TRUE(d->State->Status);
  EXPECT_EQ(*d->State->Status, "created");
  ASSERT_TRUE(d->Config);
  ASSERT_TRUE(d->Config->Labels);
  EXPECT_EQ(d->Config->Labels->at("cdy.test"), "1");
}

TEST_F(PodmanTest, InspectReflectsRunningState) {
  REQUIRE_ALPINE();
  const auto name = unique_name("insp-run");
  ASSERT_EQ(create_named(name, kAlpine, {"sleep", "30"}), 201);
  ASSERT_EQ(start(name), 204);

  auto resp = inspect(name);
  ASSERT_TRUE(resp);
  ASSERT_EQ(resp->status_code, 200) << explain(*resp);
  const auto *d = body_as<pt::ContainerInspectLibpod_Response>(*resp);
  ASSERT_NE(d, nullptr);
  ASSERT_TRUE(d->State && d->State->Running);
  EXPECT_TRUE(*d->State->Running);
}

TEST_F(PodmanTest, InspectUnknownContainerReturns404) {
  auto resp = inspect(unique_name("ghost"));
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 404);
}

// ================================================================== wait ====

// libpod wait answers with a bare integer, decoded into
// ContainerWaitLibpod_Response{StatusCode, error_parse}.
TEST_F(PodmanTest, WaitReturnsExitCode) {
  REQUIRE_ALPINE();
  const auto name = unique_name("wait");
  ASSERT_EQ(create_named(name, kAlpine, {"sh", "-c", "exit 3"}), 201);
  ASSERT_EQ(start(name), 204);

  pt::WaitContainerConfig cfg;
  cfg.set_exited();
  ASSERT_TRUE(queued(podman.containers_wait(name, std::move(cfg))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 200);
  EXPECT_EQ(resp->request_type, ApiType::WaitContainer);

  const auto *b = body_as<pt::ContainerWaitLibpod_Response>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_EQ(b->StatusCode, 3);
}

TEST_F(PodmanTest, WaitUnknownContainerReturns404) {
  pt::WaitContainerConfig cfg;
  cfg.set_exited();
  ASSERT_TRUE(queued(podman.containers_wait(unique_name("ghost"), std::move(cfg))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 404);
}

// ================================================================ update ====

TEST_F(PodmanTest, UpdateMemoryLimitOfRunningContainer) {
  REQUIRE_ALPINE();
  const auto name = unique_name("upd");
  ASSERT_EQ(create_named(name, kAlpine, {"sleep", "30"}), 201);
  ASSERT_EQ(start(name), 204);

  constexpr std::int64_t kLimit = 128 * 1024 * 1024;
  pt::ContainerUpdateLibpod_Request req;
  pt::LinuxMemory mem;
  mem.limit = kLimit;
  req.memory = mem;

  ASSERT_TRUE(queued(podman.containers_update(
      name, pt::ContainerUpdateLibpod_Config{}, std::move(req))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_LT(resp->status_code, 300) << explain(*resp);
  EXPECT_EQ(resp->request_type, ApiType::UpdateContainer);

  auto after = inspect(name);
  ASSERT_TRUE(after);
  const auto *d = body_as<pt::ContainerInspectLibpod_Response>(*after);
  ASSERT_NE(d, nullptr);
  ASSERT_TRUE(d->HostConfig && d->HostConfig->Memory);
  EXPECT_EQ(*d->HostConfig->Memory, kLimit);
}

// =============================================================== networks ====

TEST_F(PodmanTest, NetworkCreateIsIdempotentWithIgnoreIfExists) {
  const std::string net = unique_name("net-idem");
  networks_.push_back(net);
  for (int i = 0; i < 2; ++i) {
    pt::NetworkCreateLibpod_Request req;
    req.name = net;
    req.driver = "bridge";
    ASSERT_TRUE(queued(podman.networks_create(std::move(req), true)));
    auto resp = run_one();
    ASSERT_TRUE(resp) << "iteration " << i;
    EXPECT_LT(resp->status_code, 300) << explain(*resp);
    const auto *n = body_as<pt::NetworkCreateLibpod_Response>(*resp);
    ASSERT_NE(n, nullptr);
    ASSERT_TRUE(n->name);
    EXPECT_EQ(*n->name, net);
  }
}

TEST_F(PodmanTest, NetworkCreateDuplicateWithoutIgnoreFails) {
  const std::string net = unique_name("net-dup");
  ASSERT_EQ(create_network(net), 200);
  EXPECT_GE(create_network(net), 400); // 409: already exists
}

TEST_F(PodmanTest, NetworkInspectReturnsCreatedNetwork) {
  const std::string net = unique_name("net-insp");
  ASSERT_LT(create_network(net), 300);
  ASSERT_TRUE(queued(podman.networks_inspect(net)));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 200);
  const auto *n = body_as<pt::NetworkInspectLibpod_Response>(*resp);
  ASSERT_NE(n, nullptr);
  ASSERT_TRUE(n->name);
  EXPECT_EQ(*n->name, net);
  ASSERT_TRUE(n->driver);
  EXPECT_EQ(*n->driver, "bridge");
}

TEST_F(PodmanTest, NetworkRemoveReturnsReportThenGone) {
  const std::string net = unique_name("net-rm");
  ASSERT_LT(create_network(net), 300);

  pt::NetworksRemoveConfig cfg;
  ASSERT_TRUE(queued(podman.networks_remove(net, std::move(cfg))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 200);
  EXPECT_EQ(resp->request_type, ApiType::NetworksRemove);
  const auto *b = body_as<pt::NetworkDeleteLibpod_Response>(*resp);
  ASSERT_NE(b, nullptr);
  ASSERT_EQ(b->size(), 1u);
  ASSERT_TRUE((*b)[0].Name);
  EXPECT_EQ(*(*b)[0].Name, net);

  ASSERT_TRUE(queued(podman.networks_inspect(net)));
  auto gone = run_one();
  ASSERT_TRUE(gone);
  EXPECT_STATUS(*gone, 404);
}

TEST_F(PodmanTest, NetworkRemoveUnknownReturns404) {
  pt::NetworksRemoveConfig cfg;
  ASSERT_TRUE(queued(podman.networks_remove(unique_name("ghost-net"), std::move(cfg))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 404);
}

TEST_F(PodmanTest, NetworkInspectUnknownReturns404) {
  ASSERT_TRUE(queued(podman.networks_inspect(unique_name("ghost-net"))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_STATUS(*resp, 404);
}

// ============================================================== lifecycle ====

TEST_F(PodmanTest, FullLifecycleCreateStartStopRemove) {
  REQUIRE_ALPINE();
  const auto name = unique_name("life");

  ASSERT_EQ(create_named(name, kAlpine, {"sleep", "30"}), 201);
  ASSERT_EQ(exists(name), 204);
  ASSERT_EQ(start(name), 204);
  ASSERT_EQ(stop_fast(name), 204);

  ASSERT_TRUE(queued(podman.containers_remove(name)));
  auto removed = run_one();
  ASSERT_TRUE(removed);
  ASSERT_EQ(removed->status_code, 200) << explain(*removed);

  EXPECT_EQ(exists(name), 404);
}