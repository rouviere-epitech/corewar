/*
** EPITECH PROJECT, 2026
** arena_run_cycle.c
** File description:
** Runs one arena cycle
*/
#include "arena/arena.h"
#include "arena/process.h"

static int get_max_player_number(arena_t *arena)
{
    player_t *player = NULL;
    int max = 0;

    for (size_t i = 0; i < arena->players->count; i++) {
        player = arena->players->data[i];
        if (player->number > max)
            max = player->number;
    }
    return max;
}

static status_t run_player_processes(arena_t *arena, int number, size_t limit)
{
    process_t *process = NULL;

    for (size_t i = 0; i < limit; i++) {
        process = arena->processes->data[i];
        if (process->owner->number != number)
            continue;
        if (process_run_cycle(arena, process) == ERROR)
            return ERROR;
    }
    return SUCCESS;
}

static status_t run_processes(arena_t *arena)
{
    size_t limit = arena->processes->count;
    int max = get_max_player_number(arena);

    for (int number = 1; number <= max; number++)
        if (run_player_processes(arena, number, limit) == ERROR)
            return ERROR;
    return SUCCESS;
}

static void kill_dead_processes(arena_t *arena)
{
    process_t *process = NULL;

    for (size_t i = 0; i < arena->processes->count; i++) {
        process = arena->processes->data[i];
        if (!process->alive)
            continue;
        process->alive = process->has_lived;
        process->has_lived = false;
    }
}

static void update_cycle_to_die(arena_t *arena)
{
    if (arena->live_count >= NBR_LIVE)
        arena->cycle_to_die -= CYCLE_DELTA;
    arena->live_count = 0;
}

status_t arena_run_cycle(arena_t *arena)
{
    if (!arena || !arena->processes)
        return ERROR;
    if (run_processes(arena) == ERROR)
        return ERROR;
    arena->cycle++;
    arena->cycles_since_check++;
    if (arena->cycle_to_die > 0
        && arena->cycles_since_check < (size_t)arena->cycle_to_die)
        return SUCCESS;
    kill_dead_processes(arena);
    update_cycle_to_die(arena);
    arena->cycles_since_check = 0;
    return SUCCESS;
}
