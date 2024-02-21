/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** active_client_loop
*/

#include "../include/myftp.h"

void active_client_loop(ftp_client_info *client_info)
{
    bool client_active = true;
    while (client_active) {
        write(1, "Waiting for client commands...\n", 32);
        write(1, "client connected :", 16);
        write(1, client_info->username, strlen(client_info->username));
        write(1, "\n", 1);
        fd_set read_fds;
        FD_ZERO(&read_fds);
        FD_SET(client_info->control_socket_fd, &read_fds);
        int max_fd = client_info->control_socket_fd;

        if (client_info->data_socket_fd > 0) {
            FD_SET(client_info->data_socket_fd, &read_fds);
            max_fd = (client_info->data_socket_fd > max_fd) ? client_info->data_socket_fd : max_fd;
        }
        int activity = select(max_fd + 1, &read_fds, NULL, NULL, NULL);

        if (activity < 0) {
            perror("Failed to select activity");
            break;
        }
        if (FD_ISSET(client_info->control_socket_fd, &read_fds))
            client_active = process_client_commands(client_info);
        if (client_info->data_socket_fd > 0 && FD_ISSET(client_info->data_socket_fd, &read_fds))
            client_active = handle_data_transfer(client_info);
    }
}
