CFLAGS = -Wall -Wextra -Werror -pthread -g
CC = cc
NAME = codexion
SRC = main.c heap.c parse.c utils.c free.c init.c monitor.c process.c main_utils.c heap_utils.c  monitor_utils.c process_utils.c resource.c ressource_utils.c ft_atoi.c
OBJ = $(SRC:.c=.o)

.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all
