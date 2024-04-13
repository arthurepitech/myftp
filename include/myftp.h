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
#define BUFFER_SIZE 1024
#define ACTIVE 0
#define PASSIVE 1

typedef enum client_state_s {
    NOT_CONNECTED,
    CONNECTED,
    AUTHENTICATED,
    DISCONNECTED
} client_state_t;

typedef struct data_connection_s {
    int socket_fd;
    struct sockaddr_in addr;
    bool is_active;
    bool is_passive;
    char *transfer_file_path;
} data_connection_t;

typedef struct ftp_client_s {
    int index;
    int control_socket_fd;
    char *current_path;
    char *root_path;
    client_state_t state;
    char *username;
    data_connection_t data_conn;
    bool is_connected;
} ftp_client_t;

typedef struct server_state_s {
    ftp_client_t *clients[MAX_CLIENTS];
    int max_fd;
    int server_fd;
    int connection_count;
    fd_set master_fds;
    char *base_path;
} server_state_t;

typedef struct command_handler_s {
    const char *name;
    bool requires_authentication;
    bool (*handler)(ftp_client_t *, char *);
} command_handler_t;

int print_help(int ac, char **av);
void my_ftp(char *port, char *path);

bool validate_path(const char *path);

bool is_number(const char *str);
void send_response(int client_fd, int code, const char *message);

// Function prototypes
server_state_t *init_server_state(char *port, char *path);
int init_server_socket(int port);
void update_fd_set(server_state_t *server, fd_set *read_fds);
void accept_new_connections(server_state_t *server);
void handle_existing_connections(server_state_t *server, fd_set *read_fds);
void close_server(server_state_t *server);
void close_client_connection(ftp_client_t *client, server_state_t *server);

bool process_client_command(ftp_client_t *client_info, char *command);

bool handle_user_command(ftp_client_t *client, char *argument);
bool handle_pass_command(ftp_client_t *client, char *argument);
bool handle_quit_command(ftp_client_t *client, char *argument);
bool handle_cwd_command(ftp_client_t *client, char *argument);
bool handle_cdup_command(ftp_client_t *client, char *argument);
bool handle_pwd_command(ftp_client_t *client, char *argument);
bool handle_help_command(ftp_client_t *client, char *argument);
bool handle_noop_command(ftp_client_t *client, char *argument);
