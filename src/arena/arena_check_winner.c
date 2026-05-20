/*
** EPITECH PROJECT, 2026
** arena_run.c
** File description:
** Runs the arena by executing cycles until a winner is determined
*/
#include "arena/arena.h"
#include "arena/process.h"
#include "main.h"
#include "utils/utils.h"

static status_t update_status(arena_t *arena)
{
    process_t *process = NULL;

    if (!arena || !arena->processes)
        return ERROR;
    for (size_t i = 0; i < arena->processes->count; i++) {
        process = arena->processes->data[i];
        if (process->owner->last_live_cycle + CYCLE_TO_DIE <= arena->cycle)
            process->alive = false;
    }
    return SUCCESS;
}

bool arena_check_winner(arena_t *arena)
{
    player_t *player = NULL;
    process_t *process = NULL;

    if (!arena || !arena->processes || update_status(arena) == ERROR)
        return false;
    for (size_t i = 0; i < arena->processes->count; i++) {
        process = arena->processes->data[i];
        if (process->alive && player && process->owner != player)
            return false;
        if (process->alive)
            player = process->owner;
    }
    if (player) {
        my_putstr("The player ");
        my_put_nbr(player->number);
        my_putstr("(");
        my_putstr(player->header.prog_name);
        my_putstr(") has won.\n");
    }
    return player != NULL;
}
