/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** handle_data_transfer
*/

#include "../../include/myftp.h"

bool handle_retr_command(ftp_client_info *client_info, char *command)
{
    FILE *file = fopen(client_info->current_directory, "r");
    if (file == NULL) {
        dprintf(client_info->control_socket_fd, "550 Failed to open file\r\n");
        return false;
    }

    dprintf(client_info->control_socket_fd, "150 File status okay; about to open data connection.\r\n");

    char buffer[1024];
    ssize_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        if (send(client_info->data_socket_fd, buffer, bytes_read, 0) < 0) {
            perror("Failed to send file");
            fclose(file);
            return false;
        }
    }

    fclose(file);
    close(client_info->data_socket_fd);
    client_info->data_socket_fd = -1;
    dprintf(client_info->control_socket_fd, "226 Closing data connection.\r\n");
    return true;
}

bool handle_stor_command(ftp_client_info *client_info, char *command)
{
    FILE *file = fopen(client_info->current_directory, "w");
    if (file == NULL) {
        dprintf(client_info->control_socket_fd, "550 Failed to open file\r\n");
        return false;
    }

    dprintf(client_info->control_socket_fd, "150 File status okay; about to open data connection.\r\n");

    char buffer[1024];
    ssize_t bytes_read;
    while ((bytes_read = read(client_info->data_socket_fd, buffer, sizeof(buffer))) > 0) {
        if (write(fileno(file), buffer, bytes_read) < 0) {
            perror("Failed to write to file");
            fclose(file);
            return false;
        }
    }

    fclose(file);
    close(client_info->data_socket_fd);
    client_info->data_socket_fd = -1;
    dprintf(client_info->control_socket_fd, "226 Closing data connection.\r\n");
    return true;
}

bool handle_data_transfer(ftp_client_info *client_info)
{
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    client_info->data_socket_fd = accept(client_info->data_socket_fd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_info->data_socket_fd < 0) {
        perror("Failed to accept data connection");
        return false;
    }

    if (client_info->transfer_mode == 1) {
        return handle_retr_command(client_info, "RETR");
    } else if (client_info->transfer_mode == 2) {
        return handle_stor_command(client_info , "STOR");
    }

    return true;
}