/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** update_fd_set
*/

#include "../../include/myftp.h"

void add_client_to_fd_set(server_state_t *server, fd_set *read_fds, int i)
{
    int client_fd = server->clients[i]->control_socket_fd;

    FD_SET(client_fd, read_fds);
    if (client_fd > server->max_fd) {
        server->max_fd = client_fd;
    }
}

void update_fd_set(server_state_t *server, fd_set *read_fds)
{
    server->max_fd = server->server_fd;
    FD_ZERO(read_fds);
    FD_SET(server->server_fd, read_fds);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (server->clients[i] != NULL) {
            add_client_to_fd_set(server, read_fds, i);
        }
    }
}
