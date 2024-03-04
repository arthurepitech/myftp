/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** handle_quit_command
*/

#include "../../include/myftp.h"

bool handle_quit_command(ftp_client_info *client_info, char *command)
{
    (void)command;
    dprintf(CLIENT_FD, "221 Goodbye.\r\n");
    dprintf(CLIENT_SFD, "221 Service closing control connection.\r\n");
    client_info->is_connected = false;
    return true;
}
