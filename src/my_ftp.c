/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** my_ftp
*/

#include "../include/myftp.h"

#include "../include/myftp.h"

void my_ftp(char *port, char *path)
{
    server_state *server = init_server_state(port);
    fd_set read_fds;

    while (true) {
        read_fds = server->master_fds;
        if (select(server->max_fd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            perror("select");
            exit(84);
        }
        printf("Max fd: %d\n", server->max_fd);
        printf("Server fd: %d\n", server->server_fd);
        if (FD_ISSET(server->server_fd, &read_fds))
            accept_new_connections(server, path);
        handle_existing_connections(server);
    }
    close_server(server);
}
