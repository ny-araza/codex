CFLAGS = -Wall -Wextra -Werror -pthread
CC = cc
NAME = codexion
SRC = codex/main.c codex/heap.c codex/parse.c codex/utils.c \
 codex/free.c codex/init.c codex/monitor.c codex/process.c codex/main_utils.c \
 codex/heap_utils.c  codex/monitor_utils.c codex/process_utils.c \
 codex/resource.c codex/ressource_utils.c codex/ft_atoi.c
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
