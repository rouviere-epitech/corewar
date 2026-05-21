##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Create a makefile
##
NAME = corewar

CC = epiclang
CFLAGS = -W -Wall -Wextra -Iinclude -g3 -fno-stack-protector -MMD -MP

SRC = $(shell find src -type f -name "*.c")

OBJ = $(SRC:.c=.o)
DEP = $(OBJ:.o=.d)

all: $(NAME)

%.o: %.c
	$(CC) -c $(CFLAGS) $< -o $@

$(NAME): $(OBJ)
	$(CC) -o $@ $(OBJ)

clean:
	$(RM) $(OBJ)
	$(RM) $(DEP)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re

-include $(DEP)
