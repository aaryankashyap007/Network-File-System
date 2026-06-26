#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>   // inet_ntoa, htons
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    // 1. Create socket
    // AF_INET  = IPv4
    // SOCK_STREAM = TCP (reliable, ordered)
    // 0 = let OS pick protocol (TCP for SOCK_STREAM)
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) { perror("socket"); exit(1); }

    // 2. Bind to address
    // This is what lets us choose which IP/port to listen on.
    // INADDR_ANY means "accept on all network interfaces"
    server_addr.sin_family      = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port        = htons(PORT); // htons: host-to-network byte order

    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind"); exit(1);
    }

    // 3. Listen (max 5 pending connections in the queue)
    listen(server_fd, 5);
    printf("Listening on port %d...\n", PORT);

    // 4. Accept one client
    client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
    printf("Client connected from %s\n", inet_ntoa(client_addr.sin_addr));

    // 5. Echo loop
    int bytes;
    while ((bytes = recv(client_fd, buffer, BUFFER_SIZE - 1, 0)) > 0) {
        buffer[bytes] = '\0';
        printf("Received: %s", buffer);
        send(client_fd, buffer, bytes, 0); // echo back
    }

    close(client_fd);
    close(server_fd);
    return 0;
}