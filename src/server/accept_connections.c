/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** accept_connections
*/

#include "../../include/myftp.h"

int accept_connections(int server_fd) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);

    if (client_fd < 0) {
        perror("Failed to accept connection");
        return -1;
    }

    printf("Connexion établie avec %s\n", inet_ntoa(client_addr.sin_addr));

    return client_fd;
}
