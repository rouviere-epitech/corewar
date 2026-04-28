/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** arena_player_display
*/
#include "arena/arena.h"
#include "arena/player.h"
#include "main.h"

status_t arena_display_players(arena_t *arena)
{
    if (!arena || arena->players->count <= 0)
        return ERROR;
    for (size_t i = 0; i < arena->players->count; i++) {
        if (player_display(arena->players->data[i]) != SUCCESS)
            return ERROR;
    }
    return SUCCESS;
}
