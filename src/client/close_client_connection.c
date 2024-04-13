/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** close_client_connection
*/

#include "../../include/myftp.h"

void close_client_info(ftp_client_t *client, server_state_t *server)
{
    if (client->control_socket_fd >= 0) {
        close(client->control_socket_fd);
        FD_CLR(client->control_socket_fd, &server->master_fds);
        client->control_socket_fd = -1;
    }
    if (client->data_conn.is_active && client->data_conn.socket_fd >= 0) {
        close(client->data_conn.socket_fd);
        client->data_conn.is_active = false;
        client->data_conn.socket_fd = -1;
    }
    if (client->username != NULL) {
        free(client->username);
        client->username = NULL;
    }
    if (client->current_path != NULL) {
        free(client->current_path);
        client->current_path = NULL;
    }
}

void close_client_connection(ftp_client_t *client, server_state_t *server)
{
    int clientIndex = client->index;
    int new_max_fd = server->server_fd;

    if (client == NULL)
        return;
    close_client_info(client, server);
    free(client);
    server->clients[clientIndex] = NULL;
    server->connection_count--;
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (server->clients[i] != NULL
            && server->clients[i]->control_socket_fd > new_max_fd) {
            new_max_fd = server->clients[i]->control_socket_fd;
        }
    }
    server->max_fd = new_max_fd;
}
