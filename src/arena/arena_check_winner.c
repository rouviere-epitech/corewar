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

static bool should_check_lives(arena_t *arena)
{
    if (arena->cycle_to_die <= 0)
        return true;
    return arena->cycle >= arena->last_check_cycle
        + (size_t)arena->cycle_to_die;
}

static status_t remove_dead_processes(arena_t *arena)
{
    process_t *process = NULL;
    size_t i = 0;

    while (i < arena->processes->count) {
        process = arena->processes->data[i];
        if (process->alive
            && process->last_live_cycle > arena->last_check_cycle) {
            i++;
            continue;
        }
        if (array_remove(arena->processes, (int)i, true) == ERROR)
            return ERROR;
    }
    return SUCCESS;
}

static void update_cycle_to_die(arena_t *arena)
{
    if (arena->live_count >= NBR_LIVE
        || arena->checks_since_decrease + 1 >= MAX_CHECKS) {
        arena->cycle_to_die -= CYCLE_DELTA;
        arena->checks_since_decrease = 0;
        return;
    }
    arena->checks_since_decrease++;
}

static status_t update_status(arena_t *arena)
{
    if (!arena || !arena->processes)
        return ERROR;
    if (!should_check_lives(arena))
        return SUCCESS;
    if (remove_dead_processes(arena) == ERROR)
        return ERROR;
    update_cycle_to_die(arena);
    arena->live_count = 0;
    arena->last_check_cycle = arena->cycle;
    return SUCCESS;
}

static void display_winner(player_t *player)
{
    if (!player)
        return;
    my_putstr("The player ");
    my_put_nbr(player->number);
    my_putstr("(");
    my_putstr(player->header.prog_name);
    my_putstr(") has won.\n");
}

static player_t *get_remaining_player(arena_t *arena)
{
    player_t *player = NULL;
    process_t *process = NULL;

    for (size_t i = 0; i < arena->processes->count; i++) {
        process = arena->processes->data[i];
        if (player && process->owner != player)
            return NULL;
        player = process->owner;
    }
    return player;
}

bool arena_check_winner(arena_t *arena)
{
    player_t *player = NULL;

    if (!arena || !arena->processes || update_status(arena) == ERROR)
        return false;
    if (arena->processes->count == 0) {
        display_winner(arena->last_live_player);
        return true;
    }
    player = get_remaining_player(arena);
    if (!player)
        return false;
    if (arena->last_live_player)
        player = arena->last_live_player;
    display_winner(player);
    return true;
}
