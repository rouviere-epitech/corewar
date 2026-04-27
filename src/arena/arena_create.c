/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** arena_create
*/

#include <stdlib.h>
#include "arena.h"

arena_t *arena_create(void)
{
    arena_t *arena = malloc(sizeof(arena_t));

    if (arena == NULL)
        return NULL;
    arena->dump_cycle = -1;
    arena->nb_players = 0;
    arena->player = NULL;
    return arena;
}
