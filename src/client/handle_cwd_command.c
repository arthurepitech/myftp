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

    if (path == NULL)
        return false;
    if (stat(path, &sb) == 0 && S_ISDIR(sb.st_mode))
        return true;
    return false;
}

bool handle_cwd_command(ftp_client_t *client, char *path)
{
    if (client->state != AUTHENTICATED) {
        send_response(client->control_socket_fd,
            530, "Please login with USER and PASS.");
    } else if (client->state == AUTHENTICATED && is_valid_path(path)) {
        send_response(client->control_socket_fd,
            250, "Directory successfully changed.");
        client->current_path = strdup(path);
    } else {
        send_response(client->control_socket_fd,
            550, "Failed to change directory.");
    }
    return true;
}
