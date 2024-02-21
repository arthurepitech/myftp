/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** bind_server_socket
*/

#include "../../include/myftp.h"

void bind_server_socket(int server_fd, int port) {
    struct sockaddr_in address;

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind socket to address & port failed");
        exit(84);
    }
}