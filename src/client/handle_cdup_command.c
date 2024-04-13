/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** handle_cdup
*/

#include "../../include/myftp.h"

bool handle_cdup_command(ftp_client_t *client, char *argument)
{
    (void)argument;
    client->current_path = strdup(client->root_path);
    send_response(client->control_socket_fd, 200, "CDUP command successful.");
    return true;
}
