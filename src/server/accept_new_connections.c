/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** accept_new_connections
*/

#include "../../include/myftp.h"

void init_empty_slot(server_state_t *server, int new_socket, int i)
{
    server->clients[i] = (ftp_client_t *)malloc(sizeof(ftp_client_t));
    if (server->clients[i] == NULL) {
        perror("Failed to allocate memory for new client");
        close(new_socket);
        return;
    }
    server->clients[i]->control_socket_fd = new_socket;
    server->clients[i]->current_path = strdup(server->base_path);
    server->clients[i]->root_path = strdup(server->base_path);
    server->clients[i]->state = NOT_CONNECTED;
    server->clients[i]->is_connected = true;
    server->clients[i]->data_conn.socket_fd = -1;
    server->clients[i]->index = i;
    FD_SET(new_socket, &server->master_fds);
    if (new_socket > server->max_fd)
        server->max_fd = new_socket;
    send_response(new_socket, 220, "Service ready for new user.");
}

void accept_new_connections(server_state_t *server)
{
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int new_socket = accept(server->server_fd,
        (struct sockaddr *)&client_addr, &client_len);

    if (new_socket < 0) {
        perror("Error accepting new connection");
        return;
    }
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (server->clients[i] == NULL) {
            init_empty_slot(server, new_socket, i);
            return;
        }
    }
    printf("Max clients reached, connection refused.\n");
    send_response(new_socket, 421,
        "Service not available, closing control connection.");
    close(new_socket);
}
