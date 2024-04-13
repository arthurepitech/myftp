/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** send_response
*/

#include "../include/myftp.h"

void send_response(int client_fd, int code, const char *message)
{
    char response[1024];

    snprintf(response, sizeof(response), "%d %s\r\n", code, message);
    send(client_fd, response, strlen(response), 0);
}
