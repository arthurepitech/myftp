/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** handle_pwd_command
*/

#include "../../include/myftp.h"

bool handle_pwd_command(ftp_client_t *client, char *argument)
{
    (void)argument;
    send_response(client->control_socket_fd, 257, client->current_path);
    return true;
}
