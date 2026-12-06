#define WIN32_LEAN_AND_MEAN
// clang-format off
#include <iostream>
#include <windows.h>
#include <winsock2.h>
#include <winuser.h>

#pragma comment(lib, "ws2_32.lib")

// clang-format on
#include <print>

int main() {
    std::println("Http Server Started!");

    // 1. Initialize Winsock v2.2
    WSADATA wsa_data{};
    int wsa_err = WSAStartup(MAKEWORD(2, 2), &wsa_data);
    if (wsa_err != 0) {
        std::println("[wsa] WSAStartup failed ({}): {}", wsa_err,
                     std::system_category().message(wsa_err));
        return 1;
    }

    // 2. Now socket() will succeed
    SOCKET fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == INVALID_SOCKET) {
        int err = WSAGetLastError();
        std::println("[socket] failed to initialize socket ({}): {}", err,
                     std::system_category().message(err));
        WSACleanup();
        return 1;
    }

    std::println("[socket] initialized successfully!");

    sockaddr_in server_addr{};

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (::bind(fd, reinterpret_cast<sockaddr*>(&server_addr),
               sizeof(server_addr))) {
        std::println("[socket] bind failed");
        return 1;
    }

    while (true) {
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
            std::cout << "ESC pressed. Stopping socket...\n";
            break;
        }
    }

    ::closesocket(fd);
    WSACleanup();
    return 0;
}
