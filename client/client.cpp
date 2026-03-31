#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <iostream>
#include <string.h>
#include <arpa/inet.h>

int main() {
    int client_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);
    server_address.sin_port = htons(8080);
    if (connect(client_socket_fd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }
    const char* message = "Hello from Client.";
    send(client_socket_fd, message, strlen(message), 0);
    char buf[1024] = {0};
    read(client_socket_fd, buf, sizeof(buf) - 1);
    std::cout << "Server says: " << buf << std::endl;
    close(client_socket_fd);
    return 0;

}