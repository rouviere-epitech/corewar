/*
** EPITECH PROJECT, 2026
** arena_check_winner.c
** File description:
** Checks if the arena has a winner
*/
#include "arena/arena.h"
#include "arena/process.h"
#include "utils/utils.h"

static player_t *get_remaining_player(arena_t *arena)
{
    process_t *process = NULL;
    player_t *player = NULL;

    for (size_t i = 0; i < arena->processes->count; i++) {
        process = arena->processes->data[i];
        if (!process->alive)
            continue;
        if (player && player != process->owner)
            return NULL;
        player = process->owner;
    }
    return player;
}

static bool has_alive_process(arena_t *arena)
{
    process_t *process = NULL;

    for (size_t i = 0; i < arena->processes->count; i++) {
        process = arena->processes->data[i];
        if (process->alive)
            return true;
    }
    return false;
}

static void display_winner(player_t *player)
{
    my_putstr("The player ");
    my_put_nbr(player->number);
    my_putstr("(");
    my_putstr(player->header.prog_name);
    my_putstr(")has won.\n");
}

static player_t *select_winner(arena_t *arena, player_t *remaining)
{
    if (arena->last_live_player)
        return arena->last_live_player;
    return remaining;
}

bool arena_check_winner(arena_t *arena)
{
    player_t *player = NULL;
    player_t *winner = NULL;
    bool alive = false;

    if (!arena || !arena->processes)
        return false;
    player = get_remaining_player(arena);
    alive = has_alive_process(arena);
    if (player && alive) {
        winner = select_winner(arena, player);
        display_winner(winner);
        return true;
    }
    if (!alive && arena->last_live_player) {
        display_winner(select_winner(arena, player));
        return true;
    }
    if (!alive)
        return true;
    return false;
}
