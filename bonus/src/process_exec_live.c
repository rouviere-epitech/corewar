/*
** EPITECH PROJECT, 2026
** corewar bonus
** File description:
** Silent live instruction for the graphical bonus
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"

static player_t *get_player_by_number(arena_t *arena, int number)
{
    player_t *player = NULL;

    for (size_t i = 0; i < arena->players->count; i++) {
        player = arena->players->data[i];
        if (player->number == number)
            return player;
    }
    return NULL;
}

status_t process_exec_live(arena_t *arena, process_t *proc, instruction_t *inst)
{
    player_t *player = get_player_by_number(arena, inst->args[0].value);

    proc->has_lived = true;
    arena->live_count++;
    if (!player)
        return SUCCESS;
    player->last_live_cycle = arena->cycle;
    player->has_lived = true;
    arena->last_live_player = player;
    return SUCCESS;
}
