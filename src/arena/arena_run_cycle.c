/*
** EPITECH PROJECT, 2026
** arena_run_cycle.c
** File description:
** Runs a single cycle of the arena, executing all processes
*/
#include <stdlib.h>
#include "arena/arena.h"
#include "arena/process.h"

static bool process_is_before(process_t *left, process_t *right)
{
    if (left->owner->number != right->owner->number)
        return left->owner->number < right->owner->number;
    return left->id < right->id;
}

static void swap_if_needed(process_t **left, process_t **right)
{
    process_t *tmp = NULL;

    if (!process_is_before(*right, *left))
        return;
    tmp = *left;
    *left = *right;
    *right = tmp;
}

static void sort_processes(process_t **processes, size_t count)
{
    for (size_t i = 0; i < count; i++) {
        for (size_t j = i + 1; j < count; j++)
            swap_if_needed(&processes[i], &processes[j]);
    }
}

static status_t run_sorted_processes(arena_t *arena, process_t **processes,
    size_t count)
{
    for (size_t i = 0; i < count; i++) {
        if (process_run_cycle(arena, processes[i]) == ERROR)
            return ERROR;
    }
    return SUCCESS;
}

static process_t **copy_processes(arena_t *arena, size_t count)
{
    process_t **processes = malloc(sizeof(process_t *) * (count ? count : 1));

    if (!processes)
        return NULL;
    for (size_t i = 0; i < count; i++)
        processes[i] = arena->processes->data[i];
    sort_processes(processes, count);
    return processes;
}

status_t arena_run_cycle(arena_t *arena)
{
    size_t count = 0;
    process_t **processes = NULL;
    status_t status = SUCCESS;

    if (!arena || !arena->processes)
        return ERROR;
    count = arena->processes->count;
    processes = copy_processes(arena, count);
    if (!processes)
        return ERROR;
    status = run_sorted_processes(arena, processes, count);
    free(processes);
    if (status == ERROR)
        return ERROR;
    arena->cycle++;
    return SUCCESS;
}
