##
## EPITECH PROJECT, 2024
## myftp
## File description:
## Makefile
##

NAME	=	myftp
TEST_NAME	=	unit_tests

SRC		+=	src/main.c								\
			src/print_help.c 						\
			src/my_ftp.c							\
			src/check_arguments.c					\
			src/init_ftp_client_info.c 				\
			src/active_client_loop.c 				\

SERVER = 	src/server/accept_connections.c			\
			src/server/bind_server_socket.c			\
			src/server/filesystem_operations.c		\
			src/server/handle_authentication.c		\
			src/server/handle_data_transfer.c		\
			src/server/handle_passive_active_mode.c	\
			src/server/init_server_socket.c			\
			src/server/listen_on_socket.c			\

CLIENT = 	src/client/process_client_commands.c 	\

TEST_SRC	=	tests/tests_myftp.c		\
				tests/tests_server.c	\
				tests/tests_client.c	\

OBJ		+=	$(SRC:.c=.o)		\
			$(SERVER:.c=.o)		\
			$(CLIENT:.c=.o)		\

COV_DIR		=	tests/gcovr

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
	cc -o $(TEST_NAME) $(SRC) $(TEST_SRC) -Wall -Wextra --coverage -lcriterion -I./include
	./$(TEST_NAME)

gcovr: tests_run
	rm -rf $(COV_DIR)/coverage.*
	mkdir -p $(COV_DIR)
	gcovr --exclude tests/ --sort-uncovered --print-summary --html --html-details -o $(COV_DIR)/coverage.html
	make clean

.PHONY: all clean fclean re
