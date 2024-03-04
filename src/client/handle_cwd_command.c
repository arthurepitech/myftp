/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** handle_cwd_command
*/

#include "../../include/myftp.h"

bool is_valid_path(char *path)
{
    struct stat sb;

    if (stat(path, &sb) == 0 && S_ISDIR(sb.st_mode))
        return true;
    return false;
}

bool handle_cwd_command(ftp_client_info *client_info, char *command)
{
    char *new_path = command;

    if (command == NULL) {
        dprintf(CLIENT_FD, "550 Failed to change directory.\n");
        return false;
    }
    if (!client_info->is_authenticated) {
        dprintf(CLIENT_FD, "530 Please login with USER and PASS.\r\n");
        return false;
    }
    if (is_valid_path(new_path)) {
        client_info->current_directory = strdup(new_path);
        dprintf(CLIENT_FD, "250 Directory successfully changed.\n");
        return true;
    }
    dprintf(CLIENT_FD, "550 Failed to change directory.\n");
    return false;
}
