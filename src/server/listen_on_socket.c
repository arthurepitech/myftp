/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** listen_on_socket
*/

#include "../../include/myftp.h"

void listen_on_socket(int server_fd)
{
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(84);
    }
}
