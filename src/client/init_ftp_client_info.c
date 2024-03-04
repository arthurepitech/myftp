/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** init_ftp_client_info
*/

#include "../../include/myftp.h"
#include <string.h>

ftp_client_info *init_ftp_client_info(int control_socket_fd, char *path, int i)
{
    ftp_client_info *client_info = malloc(sizeof(struct ftp_client_info));

    if (!client_info) {
        perror("Failed to allocate ftp_client_info");
        exit(84);
    }
    client_info->client_index = i;
    client_info->control_socket_fd = control_socket_fd;
    client_info->data_socket_fd = -1;
    client_info->current_directory = path;
    client_info->have_username = false;
    client_info->is_authenticated = false;
    client_info->is_connected = true;
    client_info->username = NULL;
    memset(&(client_info->data_addr), 0, sizeof(struct sockaddr_in));
    client_info->data_connection_active = 0;
    client_info->transfer_mode = -1;
    client_info->server_fd = 3;
    return client_info;
}
