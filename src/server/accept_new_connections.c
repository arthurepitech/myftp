/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** accept_new_connections
*/

#include "../../include/myftp.h"

bool add_client(server_state *server, int new_client_fd, char *path)
{
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (CLIENT(i) == NULL || CLIENT(i)->control_socket_fd == 0) {
            CLIENT(i) = init_ftp_client_info(new_client_fd, path, i);
            FD_SET(CLIENT(i)->control_socket_fd, &server->master_fds);
            server->max_fd = (CLIENT(i)->control_socket_fd > server->max_fd)
                ? CLIENT(i)->control_socket_fd : server->max_fd;
            server->connection_count++;
            return true;
        }
    }
    return false;
}

void accept_new_connections(server_state *server, char *path)
{
    struct sockaddr_in client_addr;
    socklen_t addrlen = sizeof(client_addr);
    int new_client_fd =
        accept(server->max_fd, (struct sockaddr *)&client_addr, &addrlen);

    if (new_client_fd == -1) {
        perror("accept");
        return;
    }
    if (add_client(server, new_client_fd, path)) {
        dprintf(new_client_fd, "220 Service ready for new user.\r\n");
    } else {
        printf("Server full: Closing new connection\n");
        close(new_client_fd);
    }
}
