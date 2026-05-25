#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>

#define PORT 6969
#define BUFFER_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = { 0 };

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0 ) {
        perror("socket failed");
        exit(1);
    }

    // Binding address
    address.sin_family = AF_INET;    // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // (0.0.0.0) all interfaces
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, addrlen) < 0) {
        perror("bind failed");
        close(server_fd);
        exit(1);
    }

    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        close(server_fd);
        exit(1);
    }

    printf("Server listening on PORT:%d...\n", PORT);

    client_fd = accept(server_fd, (struct sockaddr *)&address, &addrlen);
    if (client_fd < 0) {
        perror("accept failed");
        close(server_fd);
        exit(1);
    }
    
    int bytes_read = read(client_fd, buffer, BUFFER_SIZE - 1);
    printf("Received: %s\n", buffer);

    write(client_fd, buffer, bytes_read);

    close(client_fd);
    close(server_fd);

    return 0;

}
