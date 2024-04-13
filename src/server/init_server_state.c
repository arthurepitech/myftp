/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** init_server_state
*/

#include "../../include/myftp.h"

server_state_t *init_server_state(char *port, char *path)
{
    server_state_t *server = malloc(sizeof(server_state_t));

    if (!server) {
        perror("Failed to allocate server_state");
        exit(EXIT_FAILURE);
    }
    server->server_fd = init_server_socket(atoi(port));
    if (listen(server->server_fd, MAX_CLIENTS) < 0) {
        perror("Failed to listen on socket");
        exit(84);
    }
    FD_ZERO(&server->master_fds);
    FD_SET(server->server_fd, &server->master_fds);
    server->max_fd = server->server_fd;
    for (int i = 0; i < MAX_CLIENTS; i++)
        server->clients[i] = NULL;
    server->connection_count = 0;
    server->base_path = path;
    return server;
}
