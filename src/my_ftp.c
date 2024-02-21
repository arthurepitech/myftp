/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** my_ftp
*/

#include "../include/myftp.h"
void my_ftp(char *port, char *path) {
    int server_fd = init_server_socket(atoi(port));
    listen_on_socket(server_fd);

    while (1) {
        write(1, "Waiting for connections...\n", 28);
        int client_fd = accept_connections(server_fd);
        if (client_fd < 0)
            continue;
        
        ftp_client_info* client_info = init_ftp_client_info(client_fd, path);
        if (client_info == NULL) {
            close(client_fd);
            continue;
        }

        active_client_loop(client_info);

        close(client_info->control_socket_fd);
        if (client_info->data_socket_fd > 0)
            close(client_info->data_socket_fd);
        free(client_info);
    }
    close(server_fd);
}
