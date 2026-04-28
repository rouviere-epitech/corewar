/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** arena_player_display
*/

#include "arena/arena.h"
#include "arena/player.h"
#include "main.h"
#include "display.h"

status_t display_player(arena_t *arena)
{
    if (!arena || arena->players->count <= 0)
        return ERROR;
    for (int i = 0; i < arena->players->count; i++) {
        if (display_player_info(arena->players->data[i]) != SUCCESS)
            return ERROR;
    }
    return SUCCESS;
}
