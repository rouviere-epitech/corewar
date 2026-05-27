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

static status_t update_status(arena_t *arena, bool *checked_lives)
{
    if (!arena || !arena->processes)
        return ERROR;
    *checked_lives = false;
    if (!should_check_lives(arena))
        return SUCCESS;
    if (remove_dead_processes(arena) == ERROR)
        return ERROR;
    update_cycle_to_die(arena);
    arena->live_count = 0;
    arena->last_check_cycle = arena->cycle;
    *checked_lives = true;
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
    my_putstr(")has won.\n");
}

static player_t *get_winner(arena_t *arena)
{
    if (arena->last_live_player)
        return arena->last_live_player;
    if (!arena->players || arena->players->count == 0)
        return NULL;
    return arena->players->data[0];
}

bool arena_check_winner(arena_t *arena)
{
    bool checked_lives = false;

    if (!arena || !arena->processes ||
        update_status(arena, &checked_lives) == ERROR)
        return false;
    if (!checked_lives || arena->processes->count != 0)
        return false;
    if (!arena->visual_enabled)
        display_winner(get_winner(arena));
    return true;
}
