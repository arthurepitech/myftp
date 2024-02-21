/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** close_client_connection
*/

#include "../../include/myftp.h"

void close_client_connection(ftp_client_info *client_info, server_state *server)
{
    printf("Closing connection on socket %d\n", client_info->control_socket_fd);
    FD_CLR(client_info->control_socket_fd, &server->master_fds);
    close(client_info->control_socket_fd);

    if (client_info->data_socket_fd > 0) {
        FD_CLR(client_info->data_socket_fd, &server->master_fds);
        close(client_info->data_socket_fd);
        client_info->data_socket_fd = -1;
    }
    
    if (client_info->username != NULL) {
        free(client_info->username);
        client_info->username = NULL;
    }
    server->connection_count--;
    free(client_info);
}
