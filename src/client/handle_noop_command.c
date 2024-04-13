/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** handle_noop_command
*/

#include "../../include/myftp.h"

bool handle_noop_command(ftp_client_t *client, char *argument)
{
    (void)argument;
    send_response(client->control_socket_fd, 200, "NOOP command successful.");
    return true;
}
