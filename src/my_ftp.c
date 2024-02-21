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
    printf("Server started on port %s\n", port);

    while (true) {
        printf("Waiting for connections...\n");
        fd_set read_fds = server->master_fds; // Préparez une copie de master_fds pour select()

        printf("Waiting for activity\n");
        // Attendre les activités sur les sockets
        printf("Max fd: %d\n", server->max_fd);
        printf("Server fd: %d\n", server->server_fd);
        if (select(server->max_fd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            perror("select");
            exit(84);
        }

        printf("Max fd: %d\n", server->max_fd);
        printf("Server fd: %d\n", server->server_fd);
        printf("Activity detected\n");
        // Vérifier les nouvelles connexions sur le socket serveur
        if (FD_ISSET(server->server_fd, &read_fds)) {
            accept_new_connections(server, path);
        }

        // Gérer les activités sur les sockets des clients existants
        handle_existing_connections(server, &read_fds);
    }
    close_server(server);
}
