/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** player_add
*/

#include "player.h"
#include "arena.h"
#include "main.h"
#include <stdlib.h>

player_t *arena_add_player(arena_t *arena, player_t *player)
{
    player_t **tmp = realloc(arena->player,
        sizeof(player_t *) * (arena->nb_players + 1));

    if (tmp == NULL)
        return NULL;
    arena->player = tmp;
    arena->player[arena->nb_players] = player;
    arena->nb_players++;
    return player;
}
