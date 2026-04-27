/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** arena_player_display
*/

#include "arena.h"
#include "player.h"
#include "main.h"
#include "display.h"

status_t display_player(arena_t *arena)
{
    if (!arena || arena->nb_players <= 0)
        return ERROR;
    for (int i = 0; i < arena->nb_players; i++) {
        if (display_player_info(arena->player[i]) != SUCCESS)
            return ERROR;
    }
    return SUCCESS;
}
