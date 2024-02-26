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

struct sockaddr_in get_sockaddr_in(int port)
{
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(port);
    return serv_addr;
}

int init_server_socket(int port)
{
    int sockfd;
    struct sockaddr_in serv_addr = get_sockaddr_in(port);
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Failed to create socket");
        exit(84);
    }
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int)) < 0) {
        perror("Failed to set socket options");
        exit(84);
    }
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Failed to bind socket to address & port");
        exit(84);
    }
    printf("Server listening on port %d\n", port);
    return sockfd;
}
