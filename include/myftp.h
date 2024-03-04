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

    #define MAX_CLIENTS 1000
    #define MAX_PATH_LENGTH 4096

    #define ACTIVE 0
    #define PASSIVE 1

    #define CLIENT(i) (server->clients[i])
    #define CLIENT_FD (client_info->control_socket_fd)
    #define CLIENT_SFD (client_info->server_fd)
    #define SERVER_FD (server->server_fd)

typedef struct ftp_client_info {
    int client_index;
    int control_socket_fd;
    int data_socket_fd;
    bool have_username;
    bool is_authenticated;
    bool is_connected;
    char *current_directory;
    char *username;
    struct sockaddr_in data_addr;
    int data_connection_active;
    int transfer_mode;
    bool is_passive;
    int server_fd;
} ftp_client_info;

typedef struct server_state {
    ftp_client_info *clients[MAX_CLIENTS];
    int max_fd;
    int server_fd;
    int connection_count;
    fd_set master_fds;
} server_state;

int main(int ac, char **av);
int print_help(int ac, char **av);
void my_ftp(char *port, char *path);

bool validate_path(const char *path);
bool is_number(const char *str);

// SOCKET CLIENT FUNCTIONS
ftp_client_info *init_ftp_client_info(int control_socket_fd, char *path, int i);
bool process_client_commands(ftp_client_info *client_info);

bool handle_user_command(ftp_client_info *client_info, char *command);
bool handle_pass_command(ftp_client_info *client_info, char *command);
bool handle_cwd_command(ftp_client_info *client_info, char *command);
// bool handle_cdup_command(ftp_client_info* client_info, char *command);
bool handle_quit_command(ftp_client_info *client_info, char *command);
// bool handle_dele_command(ftp_client_info* client_info, char *command);
// bool handle_pwd_command(ftp_client_info* client_info, char *command);
// bool handle_pasv_command(ftp_client_info* client_info, char *command);
// bool handle_port_command(ftp_client_info* client_info, char *command);
// bool handle_help_command(ftp_client_info* client_info, char *command);
// bool handle_list_command(ftp_client_info* client_info, char *command);
// bool handle_retr_command(ftp_client_info* client_info, char *command);
// bool handle_stor_command(ftp_client_info* client_info, char *command);
void close_client_connection(ftp_client_info *client_info
    , server_state *state);

// SOCKET SERVER FUNCTIONS
int init_server_socket(int port);
server_state *init_server_state(char *port);

void accept_new_connections(server_state *state, char *path);
void handle_existing_connections(server_state *server);

void close_server(server_state *state);
