/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** check_arguments
*/

#include "../include/myftp.h"

bool isNumber(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] < '0' || str[i] > '9') {
            write(2, "Error: Invalid port\n", 20);
            return false;
        }
    }
    return true;
}

bool validate_path(const char *path) {
    struct stat statbuf;
    if (stat(path, &statbuf) == 0 && S_ISDIR(statbuf.st_mode))
        return true;
    write(2, "Error: Invalid path\n", 20);
    return false;
}
