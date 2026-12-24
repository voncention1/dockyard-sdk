
#include <gtest/gtest.h>

#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#include <thread>
#include <string>
#include <cstring>
#include <vector>

#include <cdy/wrappers/curl/curl_http_usocket.hpp>

using namespace CDY::wrapper;

TEST(curl_usocket_test, performs_get_request) {
    constexpr const char* socket_path = "/tmp/curl_usocket_test.sock";

    unlink(socket_path);

    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    ASSERT_GE(server_fd, 0);

    sockaddr_un addr{};
    addr.sun_family = AF_UNIX;

    std::strncpy(
        addr.sun_path,
        socket_path,
        sizeof(addr.sun_path) - 1
    );

    ASSERT_EQ(
        bind(
            server_fd,
            reinterpret_cast<sockaddr*>(&addr),
            sizeof(addr)
        ),
        0
    );

    ASSERT_EQ(listen(server_fd, 1), 0);

    std::thread server([server_fd]() {
        int client_fd = accept(server_fd, nullptr, nullptr);

        if (client_fd < 0) {
            close(server_fd);
            return;
        }

        char buffer[4096]{};
        recv(client_fd, buffer, sizeof(buffer), 0);

        constexpr char response[] =
            "HTTP/1.1 200 OK\r\n"
            "Content-Length: 5\r\n"
            "Connection: close\r\n"
            "\r\n"
            "hello";

        send(client_fd, response, sizeof(response) - 1, 0);

        close(client_fd);
        close(server_fd);
    });

    curl_usocket client;

    http_request req{
        .headers = {},
        .body = std::nullopt,
        .method = HttpMethod::GET,
    };

    auto request = client.add_request(
        socket_path,
        "http://localhost/",
        std::move(req)
    );

    ASSERT_TRUE(request.has_value());

    auto result = client.run(5000);

    server.join();
    unlink(socket_path);

    ASSERT_TRUE(result.has_value());
    
    ASSERT_EQ(result->size(), 1);
    
    const auto& [request_id, response] = *result->begin();
    
    EXPECT_EQ(response.status_code, 200);
    EXPECT_EQ(response.id, *request);
    EXPECT_EQ(response.error, nullptr);
    
    std::string body(
        reinterpret_cast<const char*>(response.raw_body.data()),
        response.raw_body.size()
    );
    
    EXPECT_EQ(body, "hello");
}



TEST(curl_usocket_test, performs_post_request) {
    constexpr const char* socket_path = "/tmp/curl_usocket_post_test.sock";

    unlink(socket_path);

    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    ASSERT_GE(server_fd, 0);

    sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    std::strncpy(addr.sun_path, socket_path, sizeof(addr.sun_path) - 1);

    ASSERT_EQ(
        bind(server_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)),
        0
    );

    ASSERT_EQ(listen(server_fd, 1), 0);

    std::thread server([server_fd]() {
        int client_fd = accept(server_fd, nullptr, nullptr);

        if (client_fd < 0) {
            close(server_fd);
            return;
        }

        char buffer[4096]{};
        recv(client_fd, buffer, sizeof(buffer), 0);

        constexpr char response[] =
            "HTTP/1.1 200 OK\r\n"
            "Content-Length: 2\r\n"
            "Connection: close\r\n"
            "\r\n"
            "OK";

        send(client_fd, response, sizeof(response) - 1, 0);

        close(client_fd);
        close(server_fd);
    });

    curl_usocket client;

    const std::string payload = "hello";

    std::vector<std::byte> body;
    body.reserve(payload.size());

    for (char c : payload) {
        body.push_back(static_cast<std::byte>(c));
    }

    http_request req{
        .headers = {},
        .body = std::move(body),
        .method = HttpMethod::POST,
    };

    auto request = client.add_request(
        socket_path,
        "http://localhost/",
        std::move(req)
    );

    ASSERT_TRUE(request.has_value());

    auto result = client.run(5000);

    server.join();
    unlink(socket_path);

    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result->size(), 1);

    const auto& [request_id, response] = *result->begin();

    EXPECT_EQ(response.status_code, 200);

    std::string response_body(
        reinterpret_cast<const char*>(response.raw_body.data()),
        response.raw_body.size()
    );

    EXPECT_EQ(response_body, "OK");
}
