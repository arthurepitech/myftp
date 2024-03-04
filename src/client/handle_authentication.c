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
        dprintf(CLIENT_FD, "530 Login incorrect.\r\n");
        return false;
    }
    if (!client_info->is_authenticated) {
        dprintf(CLIENT_FD, "530 Please login with USER and PASS.\r\n");
        return false;
    }
    client_info->username = strdup(command);
    dprintf(CLIENT_FD, "331 User name okay, need password.\r\n");
    return true;
}

bool handle_pass_command(ftp_client_info *client_info, char *command)
{
    if (!client_info->is_authenticated) {
        dprintf(CLIENT_FD, "503 Login with USER first.\r\n");
        return false;
    }
    if ((command == NULL || strcmp(command, "") == 0)
        && strcmp(client_info->username, "Anonymous") == 0) {
        dprintf(CLIENT_FD, "230 User logged in, proceed.\r\n");
        return true;
    }
    dprintf(CLIENT_FD, "530 Login incorrect.\r\n");
    return false;
}
