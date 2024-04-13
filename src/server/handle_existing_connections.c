/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** handle_existing_connections
*/

#include "../../include/myftp.h"

void process_open_client(server_state_t *server, fd_set *read_fds, int i)
{
    char buffer[BUFFER_SIZE];
    ssize_t nbytes;
    int client_fd = server->clients[i]->control_socket_fd;

    if (FD_ISSET(client_fd, read_fds)) {
        memset(buffer, 0, BUFFER_SIZE);
        nbytes = read(client_fd, buffer, BUFFER_SIZE - 1);
        if (nbytes <= 0) {
            close_client_connection(server->clients[i], server);
        } else {
            process_client_command(server->clients[i], buffer);
        }
    }
}

void handle_existing_connections(server_state_t *server, fd_set *read_fds)
{
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (server->clients[i] == NULL)
            continue;
        process_open_client(server, read_fds, i);
        if (server->clients[i]->state == DISCONNECTED) {
            close_client_connection(server->clients[i], server);
        }
    }
}
