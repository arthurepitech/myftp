/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** close_server
*/

#include "../../include/myftp.h"

void close_server(server_state_t *server)
{
    if (server == NULL)
        return;
    if (server->server_fd >= 0)
        close(server->server_fd);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (server->clients[i] != NULL) {
            close_client_connection(server->clients[i], server);
            server->clients[i] = NULL;
        }
    }
    if (server->base_path != NULL)
        free(server->base_path);
    free(server);
}
