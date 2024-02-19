/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** myftp
*/

#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <stdbool.h>
#include <sys/stat.h>

#define PORT int
#define MAX_CLIENTS 1000

#include "server.h"
#include "client.h"

int main(int ac, char **av);
int print_help(int ac, char **av);
void my_ftp(char *port, char *path);

bool validate_path(const char *path);
bool isNumber(const char *str);
