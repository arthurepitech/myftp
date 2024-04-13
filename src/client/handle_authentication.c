/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** handle_authentication
*/

#include "../../include/myftp.h"

bool handle_user_command(ftp_client_t *client, char *username)
{
    if (username != NULL && strcmp(username, "Anonymous") == 0) {
        client->state = CONNECTED;
        send_response(client->control_socket_fd,
            331, "User name okay, need password.");
        client->username = strdup(username);
    } else {
        send_response(client->control_socket_fd,
            332, "Need account for login.");
    }
    return true;
}

bool handle_pass_command(ftp_client_t *client, char *password)
{
    if (client->username == NULL) {
        send_response(client->control_socket_fd,
            530, "Not logged in.");
        return false;
    }
    if (strcmp(client->username, "Anonymous") == 0
        && password == NULL) {
        client->state = AUTHENTICATED;
        send_response(client->control_socket_fd,
            230, "User logged in, proceed.");
    } else if (strcmp(client->username, "Anonymous") == 0) {
        send_response(client->control_socket_fd,
            430, "Invalid username or password.");
    } else {
        send_response(client->control_socket_fd,
            530, "Please login with USER and PASS.");
    }
    return true;
}
