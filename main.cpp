#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 10);

    std::cout << "Listening on 8080\n";

    int client = accept(server_fd, nullptr, nullptr);

    char buffer[4096] = {0};
    read(client, buffer, sizeof(buffer));
    std::cout << buffer << "\n";

    const char* response =
        "HTTP/1.1 200 OK\r\n\r\nHello";

    write(client, response, strlen(response));
    close(client);
}
