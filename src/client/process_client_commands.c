/*
** EPITECH PROJECT, 2024
** myftp
** File description:
** process_client_commands
*/

#include "../../include/myftp.h"

bool (*command_handlers[])(ftp_client_info*, char *) = {
    handle_user_command,
    handle_pass_command
    // handle_cwd_command,
    // handle_cdup_command,
    // handle_quit_command,
    // handle_dele_command,
    // handle_pwd_command,
    // handle_pasv_command,
    // handle_port_command,
    // handle_help_command,
    // handle_retr_command,
    // handle_stor_command,
    // handle_list_command
};

const char *command_names[] = {
    "USER",
    "PASS",
    "CWD",
    "CDUP",
    "QUIT",
    "DELE",
    "PWD",
    "PASV",
    "PORT",
    "HELP",
    "RETR",
    "STOR",
    "LIST"
};

bool process_client_commands(ftp_client_info* client_info)
{
    printf("Process client commands\n");
    char buffer[1024] = {0};
    int valread = read(client_info->control_socket_fd, buffer, 1024);
    if (valread == 0) {
        printf("Client disconnected\n");
        return false;
    }
    if (valread < 0) {
        perror("Failed to read from client");
        return false;
    }
    printf("Received: %s", buffer);
    char* command = strtok(buffer, " \r\n");
    if (command == NULL) {
        printf("Invalid command\n");
        return true;
    }
    for (size_t i = 0; i < sizeof(command_names) / sizeof(char*); i++) {
        printf("Check command: %s\n", command_names[i]);
        if (strcmp(command, command_names[i]) == 0) {
            printf("Command found\n");
            return command_handlers[i](client_info, strtok(NULL, "\r\n"));
        }
    }
    printf("Invalid command\n");
    return true;
}
