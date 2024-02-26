/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** handle_authentication
*/

#include "../../include/myftp.h"

bool handle_user_command(ftp_client_info *client_info, char *command)
{
    if (command == NULL) {
        write(CLIENT_FD, "530 Login incorrect.\r\n", 22);
        return false;
    }
    if (client_info->is_authenticated) {
        write(CLIENT_FD, "530 Please login with USER and PASS.\r\n", 37);
        return false;
    }
    if (strcmp(command, "Anonymous") == 0) {
        client_info->username = strdup(command);
        client_info->is_authenticated = true;
        write(CLIENT_FD, "331 Please specify the password.\r\n", 34);
        return true;
    }
    write(CLIENT_FD, "530 Login incorrect.\r\n", 22);
    return false;
}

bool handle_pass_command(ftp_client_info *client_info, char *command)
{
    if (!client_info->is_authenticated) {
        write(CLIENT_FD, "503 Login with USER first.\r\n", 28);
        return false;
    }
    if (command == NULL || strcmp(command, "") == 0) {
        write(CLIENT_FD, "230 Login successful.\r\n", 23);
        return true;
    }
    write(CLIENT_FD, "530 Login incorrect.\r\n", 22);
    return false;
}
