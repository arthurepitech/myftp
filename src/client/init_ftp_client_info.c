/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** init_ftp_client_info
*/

#include "../../include/myftp.h"
#include <string.h>


ftp_client_info *init_ftp_client_info(int control_socket_fd, const char* root_path)
{
    ftp_client_info *info = malloc(sizeof(struct ftp_client_info));

    if (!info) {
        perror("Failed to allocate ftp_client_info");
        exit(84);
    }

    info->control_socket_fd = control_socket_fd;
    info->data_socket_fd = -1;
    strncpy(info->current_directory, root_path, MAX_PATH_LENGTH);
    info->is_authenticated = false;
    info->username = NULL;
    memset(&(info->data_addr), 0, sizeof(struct sockaddr_in));
    info->data_connection_active = 0;
    info->transfer_mode = -1;
    return info;
}

