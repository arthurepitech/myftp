/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** process_client_commands
*/

#include "../../include/myftp.h"

command_handler_t cmd[] = {
    {"USER", false, handle_user_command},
    {"PASS", false, handle_pass_command},
    {"QUIT", false, handle_quit_command},
    {"CWD", true, handle_cwd_command},
    {"CDUP", true, handle_cdup_command},
    {"PWD", true, handle_pwd_command},
    {"HELP", false, handle_help_command},
    {"NOOP", false, handle_noop_command},
    {NULL, false, NULL}
};

bool check_auth(command_handler_t *handler,
    ftp_client_t *client, char *argument)
{
    if (handler->requires_authentication && client->state != AUTHENTICATED) {
        send_response(client->control_socket_fd, 530,
            "Please login with USER and PASS.");
        return false;
    } else {
        return handler->handler(client, argument);
    }
}

bool process_client_command(ftp_client_t *client, char *input)
{
    char *command = strtok(input, " \r\n");
    char *argument = strtok(NULL, " \r\n");

    if (command == NULL) {
        send_response(client->control_socket_fd, 500,
            "Syntax error, command unrecognized.");
        return true;
    }
    for (command_handler_t *handler = cmd; handler->name != NULL; handler++) {
        if (strcasecmp(command, handler->name) == 0)
            return check_auth(handler, client, argument);
    }
    send_response(client->control_socket_fd, 502,
        "Command not implemented.");
    return true;
}
