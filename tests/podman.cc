// podman_test.cpp
//
// Integration tests for CDY::container_api::Podman. Needs a live Podman
// service on kSocket. Everything (setup, assertions, cleanup) goes through
// the wrapper itself, no shell-outs.
//
// Tests that need an image skip when alpine isn't local (use
// `podman pull docker.io/library/alpine:latest` once).
//
// Field names I rely on (taken from details::decode in Podman.cpp):
//   ApiStartContainerResponse     .field_bit, .container_started_value
//   ApiContainerStoppedResponse   .stopped
//   ApiContainerRemovedResponse   .removed
//   ApiContainerExistsResponse    .exist
//   ApiImagesExist                .exist
// ApiStopContainerConfig{.timeout,.ignore},
// ApiRemoveContainerConfig{.timeout,.force,...}

#include <gtest/gtest.h>

#include <unistd.h>

#include <filesystem>
#include <optional>
#include <string>
#include <variant>
#include <vector>

#include <cdy/containers/podman.hpp>

using namespace CDY::container_api;

namespace {

constexpr const char *kSocket = "/run/user/1000/podman/podman.sock";
// constexpr const char *kSocket = "/tmp/spy.sock"; // socat debugging
constexpr int kTimeout = 5000;
constexpr const char *kAlpine = "docker.io/library/alpine:latest";

template <typename T> const T *body_as(const podman_response &r) {
  return std::get_if<T>(&r.body);
}

::testing::AssertionResult queued(std::optional<const char *> err) {
  if (err)
    return ::testing::AssertionFailure() << "queue failed: " << *err;
  return ::testing::AssertionSuccess();
}

std::string unique_name(const std::string &tag) {
  return "cdy-test-" + tag + "-" + std::to_string(::getpid());
}

types::ApiCreateContainerConfig make_config(const std::string &image,
                                            std::vector<std::string> cmd) {
  types::ApiCreateContainerConfig conf;
  conf.Image = image;
  conf.Cmd = std::move(cmd);
  return conf;
}

class PodmanTest : public ::testing::Test {
protected:
  void SetUp() override {
    if (!std::filesystem::exists(kSocket))
      GTEST_SKIP() << "Podman socket not found at " << kSocket;
  }

  // Force-remove everything the test created, through the wrapper.
  void TearDown() override {
    if (created_.empty())
      return;
    Podman cleaner{kSocket};
    for (const auto &name : created_) {
      types::ApiRemoveContainerConfig cfg;
      cfg.force = true;
      (void)cleaner.containers_remove(
          name, std::optional<types::ApiRemoveContainerConfig>{cfg});
    }
    (void)cleaner.run(kTimeout);
  }

  // Runs the queue and expects exactly one response.
  std::optional<podman_response> run_one() {
    auto r = podman.run(kTimeout);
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

  // Create + track for cleanup. Returns the HTTP status (or -1 on failure).
  long create(const std::string &name, const std::string &image,
              std::vector<std::string> cmd) {
    created_.push_back(name);
    if (!queued(podman.containers_create(name, make_config(image, std::move(cmd)))))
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

  Podman podman{kSocket};
  std::vector<std::string> created_;
};

} // namespace

// ---------------------------------------------------------------- version ---

TEST_F(PodmanTest, VersionReturns200WithPopulatedBody) {
  ASSERT_TRUE(queued(podman.version()));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_EQ(resp->status_code, 200);
  EXPECT_EQ(resp->request_type, types::ApiType::Version);

  const auto *v = body_as<types::ApiVersionResponse>(*resp);
  ASSERT_NE(v, nullptr);
  EXPECT_FALSE(v->Version.empty());
  EXPECT_FALSE(v->ApiVersion.empty());
  EXPECT_EQ(v->Os, "linux");
}

TEST_F(PodmanTest, TwoRequestsInOneRunBothReturn) {
  ASSERT_TRUE(queued(podman.version()));
  ASSERT_TRUE(queued(podman.version()));
  auto r = podman.run(kTimeout);
  ASSERT_TRUE(r) << r.error();
  ASSERT_EQ(r->size(), 2u);
  for (const auto &resp : *r) {
    EXPECT_EQ(resp.status_code, 200);
    EXPECT_EQ(resp.request_type, types::ApiType::Version);
  }
  // same type, but each response must carry its own request id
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
    case types::ApiType::Version:
      EXPECT_FALSE(saw_version);
      saw_version = true;
      EXPECT_EQ(resp.status_code, 200);
      EXPECT_NE(body_as<types::ApiVersionResponse>(resp), nullptr);
      break;
    case types::ApiType::ExistContainer:
      EXPECT_FALSE(saw_container);
      saw_container = true;
      EXPECT_EQ(resp.status_code, 404);
      EXPECT_NE(body_as<types::ApiContainerExistsResponse>(resp), nullptr);
      break;
    case types::ApiType::ImagesExist:
      EXPECT_FALSE(saw_image);
      saw_image = true;
      EXPECT_EQ(resp.status_code, 404);
      EXPECT_NE(body_as<types::ApiImagesExist>(resp), nullptr);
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
    if (resp.request_type == types::ApiType::Version)
      EXPECT_EQ(resp.status_code, 200);
    else
      EXPECT_EQ(resp.status_code, 404);
  }
}

// ------------------------------------------------------------- run() misc ---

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
    EXPECT_EQ(resp->status_code, 200);
  }
}

TEST_F(PodmanTest, SecondRunAfterSuccessIsEmpty) {
  ASSERT_TRUE(queued(podman.version()));
  ASSERT_TRUE(run_one());
  auto again = podman.run(kTimeout);
  ASSERT_TRUE(again) << again.error();
  EXPECT_TRUE(again->empty());
}

TEST(PodmanNoSocket, BadSocketPathFailsAtQueueOrRun) {
  Podman p{"/nonexistent/podman.sock"};
  if (p.version().has_value()) {
    SUCCEED() << "rejected while queuing";
    return;
  }
  EXPECT_FALSE(p.run(kTimeout)) << "expected an error for a missing socket";
}

// A failed run() must not leave its requests behind for the next run().
TEST(PodmanNoSocket, FailedRunLeavesNoStaleRequests) {
  Podman p{"/nonexistent/podman.sock"};
  if (p.version().has_value())
    GTEST_SKIP() << "rejected while queuing";

  ASSERT_FALSE(p.run(kTimeout));

  auto again = p.run(kTimeout);
  ASSERT_TRUE(again) << again.error();
  EXPECT_TRUE(again->empty());
}

// ...and the client must be usable again after a failure.
TEST(PodmanNoSocket, ClientRecoversAfterFailedRun) {
  Podman p{"/nonexistent/podman.sock"};
  if (p.version().has_value())
    GTEST_SKIP() << "rejected while queuing";
  ASSERT_FALSE(p.run(kTimeout));

  // queue again: must produce exactly one failure, not two (no replay)
  ASSERT_FALSE(p.version().has_value());
  EXPECT_FALSE(p.run(kTimeout));
  auto empty = p.run(kTimeout);
  ASSERT_TRUE(empty);
  EXPECT_TRUE(empty->empty());
}

// ----------------------------------------------------------------- images ---

TEST_F(PodmanTest, ImagesExistsFalseForUnknownImage) {
  ASSERT_TRUE(queued(podman.images_exists("localhost/cdy-does-not-exist:never")));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_EQ(resp->status_code, 404);
  const auto *b = body_as<types::ApiImagesExist>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_FALSE(b->exist);
}

TEST_F(PodmanTest, ImagesExistsTrueWhenPresent) {
  if (!alpine_present())
    GTEST_SKIP() << "pull " << kAlpine << " first";
  ASSERT_TRUE(queued(podman.images_exists(kAlpine)));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_EQ(resp->status_code, 204);
  const auto *b = body_as<types::ApiImagesExist>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_TRUE(b->exist);
}

// -------------------------------------------------------- containers: create ---

TEST_F(PodmanTest, CreateWithMissingImageReturns404) {
  const auto name = unique_name("noimage");
  EXPECT_EQ(create(name, "localhost/cdy-does-not-exist:never", {"true"}), 404);
  // nothing should have been created
  EXPECT_EQ(exists(name), 404);
}

TEST_F(PodmanTest, CreateReturns201AndContainerExists) {
  if (!alpine_present())
    GTEST_SKIP() << "pull " << kAlpine << " first";
  const auto name = unique_name("ok");
  ASSERT_EQ(create(name, kAlpine, {"sleep", "30"}), 201);

  // Also proves `?name=` is actually sent.
  EXPECT_EQ(exists(name), 204);
}

TEST_F(PodmanTest, CreateDuplicateNameReturns409) {
  if (!alpine_present())
    GTEST_SKIP() << "pull " << kAlpine << " first";
  const auto name = unique_name("dup");
  ASSERT_EQ(create(name, kAlpine, {"sleep", "30"}), 201);
  EXPECT_EQ(create(name, kAlpine, {"sleep", "30"}), 409);
}

TEST_F(PodmanTest, CreateWithHostConfigIsAccepted) {
  if (!alpine_present())
    GTEST_SKIP() << "pull " << kAlpine << " first";

  auto conf = make_config(kAlpine, {"sleep", "30"});
  conf.Env = {"FOO=bar"};
  conf.Labels = {{"cdy.test", "1"}};
  conf.HostConfig.Memory = 64 * 1024 * 1024;
  conf.HostConfig.PortBindings["8080/tcp"] = {{"127.0.0.1", "18080"}};
  conf.ExposedPorts["8080/tcp"] = {};

  const auto name = unique_name("hostcfg");
  created_.push_back(name);
  ASSERT_TRUE(queued(podman.containers_create(name, std::move(conf))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_EQ(resp->status_code, 201);
}

// ------------------------------------------------------- containers: exists ---

// NOTE: containers_exists() builds ".../libpod/containers/<name>" without the
// trailing "/exists", so this is expected to FAIL until that's fixed.
TEST_F(PodmanTest, ContainersExistsFalseForUnknown) {
  ASSERT_TRUE(queued(podman.containers_exists(unique_name("ghost"))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_EQ(resp->status_code, 404);
  const auto *b = body_as<types::ApiContainerExistsResponse>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_FALSE(b->exist);
}

// ----------------------------------------------------------- start / stop ---

TEST_F(PodmanTest, StartUnknownContainerReturns404) {
  EXPECT_EQ(start(unique_name("ghost")), 404);
}

TEST_F(PodmanTest, StartReturns204AndSetsStartedBit) {
  if (!alpine_present())
    GTEST_SKIP() << "pull " << kAlpine << " first";
  const auto name = unique_name("start");
  ASSERT_EQ(create(name, kAlpine, {"sleep", "30"}), 201);

  ASSERT_TRUE(queued(podman.containers_start(name)));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_EQ(resp->status_code, 204);

  const auto *b = body_as<types::ApiStartContainerResponse>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_TRUE(b->field_bit & b->container_started_value);
}

TEST_F(PodmanTest, StartAlreadyRunningReturns304WithoutStartedBit) {
  if (!alpine_present())
    GTEST_SKIP() << "pull " << kAlpine << " first";
  const auto name = unique_name("start2");
  ASSERT_EQ(create(name, kAlpine, {"sleep", "30"}), 201);
  ASSERT_EQ(start(name), 204);

  ASSERT_TRUE(queued(podman.containers_start(name)));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_EQ(resp->status_code, 304);
  const auto *b = body_as<types::ApiStartContainerResponse>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_FALSE(b->field_bit & b->container_started_value);
}

TEST_F(PodmanTest, StopRunningContainerReturns204) {
  if (!alpine_present())
    GTEST_SKIP() << "pull " << kAlpine << " first";
  const auto name = unique_name("stop");
  ASSERT_EQ(create(name, kAlpine, {"sleep", "30"}), 201);
  ASSERT_EQ(start(name), 204);

  types::ApiStopContainerConfig cfg;
  cfg.timeout = 1; // sleep as PID 1 ignores SIGTERM; don't wait the default 10s
  ASSERT_TRUE(queued(podman.containers_stop(
      name, std::optional<types::ApiStopContainerConfig>{cfg})));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_EQ(resp->status_code, 204);
  const auto *b = body_as<types::ApiContainerStoppedResponse>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_TRUE(b->stopped);
}

TEST_F(PodmanTest, StopUnknownContainerReturns404) {
  ASSERT_TRUE(queued(podman.containers_stop(unique_name("ghost"))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_EQ(resp->status_code, 404);
  const auto *b = body_as<types::ApiContainerStoppedResponse>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_FALSE(b->stopped);
}

// ----------------------------------------------------------------- remove ---

TEST_F(PodmanTest, RemoveStoppedContainerReturns204ThenGone) {
  if (!alpine_present())
    GTEST_SKIP() << "pull " << kAlpine << " first";
  const auto name = unique_name("rm");
  ASSERT_EQ(create(name, kAlpine, {"true"}), 201);

  ASSERT_TRUE(queued(podman.containers_remove(name)));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_EQ(resp->status_code, 204);
  EXPECT_EQ(resp->request_type, types::ApiType::RemoveContainer);
  const auto *b = body_as<types::ApiContainerRemovedResponse>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_TRUE(b->removed);

  EXPECT_EQ(exists(name), 404);
}

TEST_F(PodmanTest, RemoveRunningContainerWithoutForceFails) {
  if (!alpine_present())
    GTEST_SKIP() << "pull " << kAlpine << " first";
  const auto name = unique_name("rm-run");
  ASSERT_EQ(create(name, kAlpine, {"sleep", "30"}), 201);
  ASSERT_EQ(start(name), 204);

  ASSERT_TRUE(queued(podman.containers_remove(name)));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_GE(resp->status_code, 400); // 409: container is running
  const auto *b = body_as<types::ApiContainerRemovedResponse>(*resp);
  ASSERT_NE(b, nullptr);
  EXPECT_FALSE(b->removed);
}

TEST_F(PodmanTest, RemoveRunningContainerWithForceSucceeds) {
  if (!alpine_present())
    GTEST_SKIP() << "pull " << kAlpine << " first";
  const auto name = unique_name("rm-force");
  ASSERT_EQ(create(name, kAlpine, {"sleep", "30"}), 201);
  ASSERT_EQ(start(name), 204);

  types::ApiRemoveContainerConfig cfg;
  cfg.force = true;
  ASSERT_TRUE(queued(podman.containers_remove(
      name, std::optional<types::ApiRemoveContainerConfig>{cfg})));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_EQ(resp->status_code, 204);
  EXPECT_EQ(exists(name), 404);
}

TEST_F(PodmanTest, RemoveUnknownContainerReturns404) {
  ASSERT_TRUE(queued(podman.containers_remove(unique_name("ghost"))));
  auto resp = run_one();
  ASSERT_TRUE(resp);
  EXPECT_EQ(resp->status_code, 404);
}

// -------------------------------------------------------------- lifecycle ---

TEST_F(PodmanTest, FullLifecycleCreateStartStopRemove) {
  if (!alpine_present())
    GTEST_SKIP() << "pull " << kAlpine << " first";
  const auto name = unique_name("life");

  ASSERT_EQ(create(name, kAlpine, {"sleep", "30"}), 201);
  ASSERT_EQ(exists(name), 204);
  ASSERT_EQ(start(name), 204);

  types::ApiStopContainerConfig stop_cfg;
  stop_cfg.timeout = 1;
  ASSERT_TRUE(queued(podman.containers_stop(
      name, std::optional<types::ApiStopContainerConfig>{stop_cfg})));
  auto stopped = run_one();
  ASSERT_TRUE(stopped);
  ASSERT_EQ(stopped->status_code, 204);

  ASSERT_TRUE(queued(podman.containers_remove(name)));
  auto removed = run_one();
  ASSERT_TRUE(removed);
  ASSERT_EQ(removed->status_code, 204);

  EXPECT_EQ(exists(name), 404);
}