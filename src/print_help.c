/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** print_help
*/

#include "../include/myftp.h"

int print_help(int ac, char **av)
{
    if (ac != 3 || strcmp(av[1], "-help") == 0 || strcmp(av[1], "-h") == 0) {
        printf("USAGE: ./myftp port path\n");
        printf("\tport is the port number on which the server");
        printf("socket listens\n");
        printf("\tpath is the path to the home directory for");
        printf("the Anonymous user\n");
        return 84;
    }
    return 0;
}
