/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** handle_existing_connections
*/

#include "../../include/myftp.h"

void handle_existing_connections(server_state *server)
{
    int fd = 0;

    for (int i = 0; i < server->connection_count; i++) {
        fd = CLIENT(i)->control_socket_fd;
        if (fd > 0 && FD_ISSET(fd, &server->master_fds))
            process_client_commands(CLIENT(i));
        if (CLIENT(i)->is_connected == false && fd > 0)
            close_client_connection(CLIENT(i), server);
    }
}
