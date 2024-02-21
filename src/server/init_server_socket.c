/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** init_server_socket
*/

#include "../../include/myftp.h"

#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>

int init_server_socket(int port)
{
    int sockfd;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Failed to create socket");
        exit(84);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Failed to bind socket to address & port");
        exit(84);
    }

    if (listen(sockfd, MAX_CLIENTS) < 0) {
        perror("Failed to listen on socket");
        exit(84);
    }
    printf("Server listening on port %d\n", port);
    return sockfd;
}
