/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** handle_existing_connections
*/

#include "../../include/myftp.h"

void handle_existing_connections(server_state *server, fd_set *read_fds)
{
    printf("Handling existing connections\n");
    for (int i = 0; i < server->connection_count; i++) {
        printf("Handling client %d\n", i);
        int fd = server->clients[i]->control_socket_fd;
        printf("fd = %d\n", fd);
        if (fd > 0 && FD_ISSET(fd, read_fds)) {
            printf("Checking client %d\n", i);
            if (process_client_commands(server->clients[i]) == false) {
                close_client_connection(server->clients[i], server);
                server->connection_count--;
            }
        }

        // fd = server->clients[i]->data_socket_fd;
        // if (fd > 0 && FD_ISSET(fd, read_fds)) {
        //     if (!handle_data_transfer(server->clients[i])) {
        //         close_client_connection(server->clients[i], server);
        //         server->connection_count--;
        //     }
        // }
    }
}
