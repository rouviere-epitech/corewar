##
## EPITECH PROJECT, 2026
## Corewar bonus
## File description:
## Build the graphical terminal bonus
##
NAME = corewar_bonus

CC = epiclang
CFLAGS = -W -Wall -Wextra -I../include -Iinclude -g3 -fno-stack-protector
CFLAGS += -MMD -MP
LDFLAGS = -lncurses

BASE_SRC = $(filter-out ../src/main.c, $(shell find ../src -type f -name "*.c"))
BASE_SRC := $(filter-out ../src/arena/process/exec/process_exec_live.c, $(BASE_SRC))
BONUS_SRC = $(shell find src -type f -name "*.c")
SRC = $(BASE_SRC) $(BONUS_SRC)

OBJ = $(patsubst ../%.c,build/%.o,$(BASE_SRC))
OBJ += $(patsubst %.c,build/bonus/%.o,$(BONUS_SRC))
DEP = $(OBJ:.o=.d)
LEGACY_OBJ = $(BONUS_SRC:.c=.o)

all: $(NAME)

build/src/%.o: ../src/%.c
	@mkdir -p $(@D)
	$(CC) -c $(CFLAGS) $< -o $@

build/bonus/%.o: %.c
	@mkdir -p $(@D)
	$(CC) -c $(CFLAGS) $< -o $@

$(NAME): $(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(LDFLAGS)

clean:
	$(RM) -r build
	$(RM) $(LEGACY_OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re

-include $(DEP)
