#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>

#define PORT 6969
#define BUFFER_SIZE 4096

void send_response(int client_fd, int status_code, const char *content_type, const char *body) {
    const char *status_text;
    if (status_code == 200) {
        status_text = "200 0K";
    } else {
        status_text = "400 Not Found";
    }

    char header[512];

    snprintf(header, sizeof(header), 
            "HTTP/1.1 %s\r\n"
            "Content-Type: %s\r\n"
            "Content-Length: %zu\r\n"
            "Connection: close\r\n"
            "\r\n",
            status_text, content_type, strlen(body));

    write(client_fd, header, strlen(header));
    write(client_fd, body, strlen(body));
}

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

    // Allow reuse of the sockets
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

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

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr *)&address, &addrlen);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        int bytes_read = read(client_fd, buffer, BUFFER_SIZE - 1);
        if (bytes_read > 0 ) {
            buffer[bytes_read] = '\0';

            // Simple routing
            if (strncmp(buffer, "GET / ", 6) == 0) {
                const char *html = "<html><body>Index Page</body></html>";
                send_response(client_fd, 200, "text/html", html);
            } else {
                const char *html = "<html><body>404 Not Found</body></html>";
                send_response(client_fd, 404, "text/html", html);
            }
        }

        close(client_fd);
    }
    close(server_fd);
    return 0;
}
