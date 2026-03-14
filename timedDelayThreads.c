/* Author: Xia Wang*/
/* Student ID: n01721277*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#define sleep(x) Sleep(1000 * (x))
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

typedef int SOCKET;
#define INVALID_SOCKET -1
#define SOCKET_ERROR   -1
#endif

#define PORT 8080

void* handle_client(void* arg) {
    SOCKET client_socket = *(SOCKET*)arg;
    free(arg);

    char *message =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: 13\r\n"
        "Connection: close\r\n\r\n"
        "Hello Client!";

    printf("[Server] Handling client in separate thread...\n");
    printf("[Server] Processing request for 5 seconds...\n");
    sleep(5);

    send(client_socket, message, (int)strlen(message), 0);
    printf("[Server] Response sent. Closing connection.\n");

#ifdef _WIN32
    closesocket(client_socket);
#else
    close(client_socket);
#endif

    return NULL;
}

int main() {
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif

    SOCKET server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, 5);

    printf("Server listening on port %d...\n", PORT);
    printf("NOTE: This server is MULTITHREADED.\n\n");

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);

        if (client_socket != INVALID_SOCKET) {
            pthread_t tid;
            SOCKET* client_ptr = malloc(sizeof(SOCKET));
            *client_ptr = client_socket;

            pthread_create(&tid, NULL, handle_client, client_ptr);
            pthread_detach(tid);
        }
    }

#ifdef _WIN32
    closesocket(server_socket);
    WSACleanup();
#else
    close(server_socket);
#endif

    return 0;
}