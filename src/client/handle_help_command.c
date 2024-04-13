/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** handle_help_command
*/

#include "../../include/myftp.h"

bool handle_help_command(ftp_client_t *client, char *argument)
{
    (void)argument;
    send_response(client->control_socket_fd, 214, "Help message.");
    return true;
}
