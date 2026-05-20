/*
** EPITECH PROJECT, 2026
** corewar bonus
** File description:
** Bonus arena state helpers
*/
#include "arena/process.h"
#include "bonus.h"

bool bonus_has_alive_process(arena_t *arena)
{
    process_t *process = NULL;

    if (!arena || !arena->processes)
        return false;
    for (size_t i = 0; i < arena->processes->count; i++) {
        process = arena->processes->data[i];
        if (process->alive)
            return true;
    }
    return false;
}

bool bonus_has_single_player_alive(arena_t *arena)
{
    process_t *process = NULL;
    player_t *player = NULL;

    if (!arena || !arena->processes)
        return false;
    for (size_t i = 0; i < arena->processes->count; i++) {
        process = arena->processes->data[i];
        if (!process->alive)
            continue;
        if (player && player != process->owner)
            return false;
        player = process->owner;
    }
    return player != NULL;
}
