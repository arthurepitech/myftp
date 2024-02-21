/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** accept_new_connections
*/

#include "../../include/myftp.h"

void accept_new_connections(server_state *server, char *path)
{
    printf("Accepting new connections\n");
    struct sockaddr_in client_addr;
    socklen_t addrlen = sizeof(client_addr);

    int new_client_fd = accept(server->server_fd, (struct sockaddr *)&client_addr, &addrlen);
    if (new_client_fd == -1) {
        perror("accept");
        return;
    }

    printf("New connection from %s on socket %d\n", inet_ntoa(client_addr.sin_addr), new_client_fd);
    bool client_added = false;

    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (server->clients[i] == NULL || server->clients[i]->control_socket_fd == 0) { // Emplacement libre trouvé
            server->clients[i] = init_ftp_client_info(new_client_fd, path);
            FD_SET(new_client_fd, &server->master_fds);
            server->server_fd = (new_client_fd > server->max_fd) ? new_client_fd : server->max_fd;
            printf("Client added to slot %d\n", i);
            client_added = true;
            server->connection_count++;
            break;
        }
    }

    if (!client_added) {
        printf("Server full: Closing new connection\n");
        close(new_client_fd);
    }
}

