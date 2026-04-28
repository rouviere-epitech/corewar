/*
** EPITECH PROJECT, 2026
** arena_destroy.c
** File description:
** Destroys the arena and all its processes
*/
#include <stdlib.h>
#include "arena/arena.h"

void arena_destroy(arena_t *arena)
{
    if (arena == NULL)
        return;
    array_destroy(arena->processes, true);
    array_destroy(arena->players, true);
    free(arena);
}
