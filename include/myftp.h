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

#define MAX_PATH_LENGTH 4096

typedef struct ftp_client_info {
    int control_socket_fd;
    int data_socket_fd;
    bool is_authenticated;
    char current_directory[MAX_PATH_LENGTH];
    char *username;
    struct sockaddr_in data_addr;
    int data_connection_active;
    int transfer_mode;
} ftp_client_info;

ftp_client_info* init_ftp_client_info(int control_socket_fd, const char* root_path);

int main(int ac, char **av);
int print_help(int ac, char **av);
void my_ftp(char *port, char *path);

bool validate_path(const char *path);
bool isNumber(const char *str);

int init_server_socket(int port);
void listen_on_socket(int server_fd);
int accept_connections(int server_fd);
void bind_server_socket(int server_fd, int port);

void active_client_loop(ftp_client_info *client_info);

bool process_client_commands(ftp_client_info* client_info);

bool handle_data_transfer(ftp_client_info* client_info);

bool handle_user_command(ftp_client_info* client_info, char *command);
bool handle_pass_command(ftp_client_info* client_info, char *command);

bool handle_cwd_command(ftp_client_info* client_info, char *command);
bool handle_cdup_command(ftp_client_info* client_info, char *command);
bool handle_quit_command(ftp_client_info* client_info, char *command);
bool handle_dele_command(ftp_client_info* client_info, char *command);
bool handle_pwd_command(ftp_client_info* client_info, char *command);
bool handle_pasv_command(ftp_client_info* client_info, char *command);
bool handle_port_command(ftp_client_info* client_info, char *command);
bool handle_help_command(ftp_client_info* client_info, char *command);
bool handle_list_command(ftp_client_info* client_info, char *command);

bool handle_retr_command(ftp_client_info* client_info, char *command);
bool handle_stor_command(ftp_client_info* client_info, char *command);


