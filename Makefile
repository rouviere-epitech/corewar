##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Create a makefile
##
NAME = corewar

CC = epiclang
CFLAGS = -W -Wall -Wextra -Iinclude -g3
LDLIBS = -lncurses

SRC = $(shell find src -type f -name "*.c")

OBJ = $(SRC:.c=.o)

all: $(NAME)

%.o: %.c
	$(CC) -c $(CFLAGS) $< -o $@

$(NAME): $(OBJ)
	$(CC) -o $@ $(OBJ) $(LDLIBS)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
