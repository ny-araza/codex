CFLAGS = -Wall -Wextra -Werror -pthread -g
CC = cc
NAME = codexion
SRC = main.c parse.c process.c utils.c heap.c
OBJ = $(SRC:.c=.o)


all: $(NAME) clean

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all
