/*
** EPITECH PROJECT, 2026
** arena_run.c
** File description:
** Runs the arena by executing cycles until a winner is determined
*/
#include "arena/arena.h"

status_t arena_run(arena_t *arena)
{
    if (!arena)
        return ERROR;
    if (arena->visual_enabled)
        return arena_run_visual(arena);
    while (true) {
        if (arena->dump_cycle != -1
            && arena->cycle == (size_t)arena->dump_cycle) {
            arena_dump_memory(arena);
            break;
        }
        if (arena_run_cycle(arena) == ERROR)
            return ERROR;
        if (arena_check_winner(arena))
            break;
    }
    return SUCCESS;
}
