/*
** EPITECH PROJECT, 2026
** arena_create.c
** File description:
** Creates an arena
*/
#include <stdlib.h>
#include "arena/arena.h"
#include "arena/process.h"
#include "utils/array.h"

static void init_arena_values(arena_t *arena)
{
    arena->cycle = 0;
    arena->dump_cycle = -1;
    arena->cycle_to_die = CYCLE_TO_DIE;
    arena->live_count = 0;
    arena->checks_since_decrease = 0;
    arena->visual_enabled = false;
    arena->last_live_player = NULL;
    arena->last_check_cycle = 0;
}

static void init_arena_memory(arena_t *arena)
{
    for (size_t i = 0; i < MEM_SIZE; ++i) {
        arena->memory[i] = 0;
        arena->editing_ids[i] = -1;
        arena->write_cycles[i] = 0;
    }
}

static status_t init_arena_arrays(arena_t *arena)
{
    arena->players = array_create((array_element_destroy_t)player_destroy);
    arena->processes = array_create((array_element_destroy_t)process_destroy);
    if (!arena->players || !arena->processes)
        return ERROR;
    return SUCCESS;
}

arena_t *arena_create(void)
{
    arena_t *arena = malloc(sizeof(arena_t));

    if (arena == NULL)
        return NULL;
    init_arena_values(arena);
    if (init_arena_arrays(arena) == ERROR) {
        arena_destroy(arena);
        return NULL;
    }
    init_arena_memory(arena);
    return arena;
}
