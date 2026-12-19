#include <gtest/gtest.h>

#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#include <thread>
#include <string>
#include <cstring>

#include <cdy/wrappers/curl/curl_http_usocket.hpp>

using namespace CDY::wrapper;

TEST(curl_usocket_test, performs_get_request) {
    constexpr const char* socket_path = "/tmp/curl_usocket_test.sock";

    unlink(socket_path);

    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    ASSERT_GE(server_fd, 0);

    sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    std::strncpy(addr.sun_path, socket_path, sizeof(addr.sun_path) - 1);

    ASSERT_EQ(bind(
        server_fd,
        reinterpret_cast<sockaddr*>(&addr),
        sizeof(addr)
    ), 0);

    ASSERT_EQ(listen(server_fd, 1), 0);

    std::thread server([server_fd]() {
        int client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd < 0) return;

        char buffer[4096];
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

    [[maybe_unused]] auto request = client.add_request(
        socket_path,
        "http://localhost/",
        http_request{
            .headers = {},
            .method = HttpMethod::GET,
        }
    );

    auto result = client.run(5000);

    server.join();
    unlink(socket_path);

    ASSERT_TRUE(result.has_value());

    ASSERT_EQ(result->size(), 1);
    EXPECT_EQ((*result)[0].status_code, 200);

    std::string body(
        reinterpret_cast<const char*>((*result)[0].raw_body.data()),
        (*result)[0].raw_body.size()
    );

    EXPECT_EQ(body, "hello");
}