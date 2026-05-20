/*
** EPITECH PROJECT, 2026
** arena_run_cycle.c
** File description:
** Runs a single cycle of the arena, executing all processes
*/
#include "arena/arena.h"
#include "arena/process.h"

status_t arena_run_cycle(arena_t *arena)
{
    if (!arena || !arena->processes)
        return ERROR;
    for (size_t i = 0; i < arena->processes->count; i++)
        if (process_run_cycle(arena, arena->processes->data[i]) == ERROR)
            return ERROR;
    arena->cycle++;
    return SUCCESS;
}
