#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <iostream>
#include <string.h>

int main()
{   
    // socket creation
    int server_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    if (setsockopt(server_socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_address{};
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080);

    // bind
    if (bind(server_socket_fd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // listen
    if (listen(server_socket_fd, SOMAXCONN) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // accept
    socklen_t addrlen = sizeof(server_address);
    int new_socket = accept(server_socket_fd, (struct sockaddr*)&server_address, &addrlen);
    if (new_socket < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // read and write
    const char* message = "Hello from Server.";
    char buf[1024] = {0};
    read(new_socket, buf, sizeof(buf) - 1);
    std::cout << "Client says: " << buf << std::endl;
    send(new_socket, message, strlen(message), 0);
    std::cout << "Greeted client." << std::endl;
    close(new_socket);
    close(server_socket_fd);
    return 0;
}