/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** handle_quit_command
*/

#include "../../include/myftp.h"

bool handle_quit_command(ftp_client_t *client, char *argument)
{
    (void)argument;
    send_response(client->control_socket_fd, 221, "Goodbye.");
    client->state = DISCONNECTED;
    return false;
}
