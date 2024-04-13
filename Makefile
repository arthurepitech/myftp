##
## EPITECH PROJECT, 2024
## myftp
## File description:
## Makefile
##

NAME		=	myftp
TEST_NAME	=	unit_tests

SRC		+=	src/main.c								\
			src/check_arguments.c					\
			src/print_help.c 						\
			src/my_ftp.c							\
			src/send_response.c						\


SERVER = 	src/server/init_server_state.c			\
			src/server/update_fd_set.c				\
			src/server/accept_new_connections.c		\
			src/server/init_server_socket.c			\
			src/server/handle_existing_connections.c\
			src/server/close_server.c				\

CLIENT = 	src/client/process_client_commands.c 	\
			src/client/close_client_connection.c	\
			src/client/handle_authentication.c		\
			src/client/handle_quit_command.c		\
			src/client/handle_cwd_command.c			\
			src/client/handle_cdup_command.c		\
			src/client/handle_pwd_command.c			\
			src/client/handle_help_command.c		\
			src/client/handle_noop_command.c		\
			# src/client/handle_passive_active_mode.c

TEST_SRC	=	tests/tests_myftp.c		\
				tests/tests_server.c	\
				tests/tests_client.c	\

OBJ		+=	$(SRC:.c=.o)		\
			$(SERVER:.c=.o)		\
			$(CLIENT:.c=.o)		\

COV_DIR		=	tests/gcovr
TEST_FLAGS	=	 -Wall -Wextra --coverage -lcriterion -I./include
GCOVR_FLAGS	=	--exclude tests/ --sort-uncovered --print-summary

all: 	$(NAME)

$(NAME): $(OBJ)
	cc -o $(NAME) $(OBJ) -I./include

%.o: %.c
	cc -g3 -W -Wall -Wextra -o $@ -c $<

clean:
	rm -rf *.dSYM
	rm -f *.gcda
	rm -f *.gcno
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)
	rm -f $(TEST_NAME)
	rm -rf $(COV_DIR)

re: fclean all clean

tests_run:
	make clean
	cc -o $(TEST_NAME) $(SRC) $(TEST_SRC) $(TEST_FLAGS)
	./$(TEST_NAME)

gcovr: tests_run
	rm -rf $(COV_DIR)/coverage.*
	mkdir -p $(COV_DIR)
	gcovr $(GCOVR_FLAGS) --html --html-details -o $(COV_DIR)/coverage.html
	make clean

.PHONY: all clean fclean re
