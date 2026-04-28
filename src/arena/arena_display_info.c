/*
** EPITECH PROJECT, 2026
** arena_display_info.c
** File description:
** Displays the arena's information
*/
#include "arena/arena.h"
#include "display.h"
#include "main.h"
#include "utils/utils.h"

status_t arena_display_info(arena_t *arena)
{
    if (!arena)
        return ERROR;
    if (my_putstr("Dump cycle: ") != SUCCESS ||
        my_put_nbr(arena->dump_cycle) == -1 || my_putstr("\n") != SUCCESS)
        return ERROR;
    if (my_putstr("Number of players: ") != SUCCESS ||
        my_put_nbr(arena->players->count) == -1 || my_putstr("\n") != SUCCESS)
        return ERROR;
    if (display_player(arena) == ERROR)
        return ERROR;
    return SUCCESS;
}
