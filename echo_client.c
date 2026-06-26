#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) { printf("Usage: %s <ip> <port>\n", argv[0]); exit(1); }

    int sock_fd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port   = htons(atoi(argv[2]));
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr); // string IP → binary

    connect(sock_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    printf("Connected! Type messages:\n");

    while (fgets(buffer, BUFFER_SIZE, stdin)) {
        send(sock_fd, buffer, strlen(buffer), 0);
        int bytes = recv(sock_fd, buffer, BUFFER_SIZE - 1, 0);
        buffer[bytes] = '\0';
        printf("Echo: %s", buffer);
    }

    close(sock_fd);
    return 0;
}