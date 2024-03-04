/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** close_server
*/

#include "../../include/myftp.h"

void close_server(server_state *server)
{
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (server->clients[i] != NULL)
            close_client_connection(server->clients[i], server);
    }
    close(server->max_fd);
    free(server);
}
