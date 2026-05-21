/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** main
*/
#include "main.h"
#include "arena/arena.h"
#include "parser/parser.h"
#include "utils/utils.h"

static status_t init_game(int ac, char **av)
{
    arena_t *arena = NULL;

    arena = arena_create();
    if (arena == NULL || parse_data(ac, av, arena) != SUCCESS) {
        my_putstr_fd("Invalid arguments or champion.\n", 2);
        arena_destroy(arena);
        return ERROR;
    }
    if (arena->players->count < 2) {
        my_putstr_fd("Not enough players to start the game.\n", 2);
        arena_destroy(arena);
        return ERROR;
    }
    if (arena_init_memory(arena) != SUCCESS || arena_run(arena) != SUCCESS) {
        my_putstr_fd("Corewar execution failed.\n", 2);
        arena_destroy(arena);
        return ERROR;
    }
    arena_destroy(arena);
    return SUCCESS;
}

status_t main(int ac, char **av)
{
    if (ac < 2) {
        if (display_too_few_arguments() != SUCCESS)
            return ERROR;
        return ERROR;
    }
    if (my_strcmp(av[1], "-h") == 0) {
        if (display_usage() != SUCCESS)
            return ERROR;
        return SUCCESS;
    }
    if (init_game(ac, av) != SUCCESS)
        return ERROR;
    return SUCCESS;
}
