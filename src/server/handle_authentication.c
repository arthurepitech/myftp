/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** handle_authentication
*/

#include "../../include/myftp.h"

bool handle_user_command(ftp_client_info *client_info, char *command)
{
    printf("Trying to login with username: %s\n", command);
    if (client_info->is_authenticated) {
        write(client_info->control_socket_fd, "530 Please login with USER and PASS.\r\n", 37);
        return false;
    }
    if (strcmp(command, "Anonymous") == 0 || strcmp(command, "anonymous") == 0) {
        client_info->username = strdup(command);
        client_info->is_authenticated = true;
        printf("User %s logged in\n", client_info->username);
        write(client_info->control_socket_fd, "331 Please specify the password.\r\n", 34);
        return true;
    }
    write(client_info->control_socket_fd, "530 Login incorrect.\r\n", 22);
    return false;
}

bool handle_pass_command(ftp_client_info *client_info, char *command)
{
    printf("Trying to login with password: %s\n", command);
    if (!client_info->is_authenticated) {
        write(client_info->control_socket_fd, "503 Login with USER first.\r\n", 28);
        return false;
    }
    if (strcmp(command, "") == 0) {
        write(client_info->control_socket_fd, "230 Login successful.\r\n", 23);
        return true;
    }
    write(client_info->control_socket_fd, "530 Login incorrect.\r\n", 22);
    return false;
}
