/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** close_server
*/

#include "../../include/myftp.h"

void close_server(server_state *state)
{
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (state->clients[i] != NULL)
            close_client_connection(state->clients[i], state);
    }
    close(state->max_fd);
    free(state);
}
