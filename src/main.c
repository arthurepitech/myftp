/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** main
*/

#include "../include/myftp.h"

int main(int ac, char **av)
{
    if (print_help(ac, av) == 84 || !is_number(av[1]) || !validate_path(av[2]))
        return 84;
    my_ftp(av[1], av[2]);
    return 0;
}
