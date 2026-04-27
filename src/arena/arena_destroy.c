/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** arena_destroy
*/

#include "arena.h"
#include "player.h"
#include <stdlib.h>

void arena_destroy(arena_t *arena)
{
    if (arena == NULL)
        return;
    for (int i = 0; i < arena->nb_players; i++) {
        if (arena->player[i] != NULL) {
            player_destroy(arena->player[i]);
        }
    }
    free(arena->player);
    free(arena);
}
