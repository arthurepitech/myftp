/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** my_ftp
*/

#include "../include/myftp.h"

void my_ftp(char *port, char *path)
{
    server_state_t *server = init_server_state(port, path);
    fd_set read_fds;

    while (true) {
        update_fd_set(server, &read_fds);
        if (select(server->max_fd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            perror("select");
            exit(84);
        }
        if (FD_ISSET(server->server_fd, &read_fds))
            accept_new_connections(server);
        handle_existing_connections(server, &read_fds);
    }
    close_server(server);
}
