/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** init_server_state
*/

#include "../../include/myftp.h"

server_state *init_server_state(char *port)
{
    server_state *state = malloc(sizeof(server_state));

    if (!state) {
        perror("Failed to allocate server_state");
        exit(EXIT_FAILURE);
    }
    state->server_fd = init_server_socket(atoi(port));
    if (listen(state->server_fd, MAX_CLIENTS) < 0) {
        perror("Failed to listen on socket");
        exit(84);
    }
    FD_ZERO(&state->master_fds);
    FD_SET(state->server_fd, &state->master_fds);
    state->max_fd = state->server_fd;
    for (int i = 0; i < MAX_CLIENTS; i++)
        state->clients[i] = NULL;
    state->connection_count = 0;
    return state;
}
