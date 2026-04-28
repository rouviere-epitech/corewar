/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** display_arena_info
*/

#include "main.h"
#include "utils/utils.h"
#include "display.h"
#include "arena/arena.h"

status_t display_arena_info(arena_t *arena)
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
