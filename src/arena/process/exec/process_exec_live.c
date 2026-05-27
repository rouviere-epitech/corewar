/*
** EPITECH PROJECT, 2026
** process_exec_live.c
** File description:
** Executes the live instruction for a process
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"
#include "utils/utils.h"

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
    int player_number = instruction_get_arg_value(arena, proc, &inst->args[0]);
    player_t *player = get_player_by_number(arena, player_number);

    arena->live_count++;
    if (!player)
        return SUCCESS;
    proc->last_live_cycle = arena->cycle;
    player->last_live_cycle = arena->cycle;
    arena->last_live_player = player;
    if (arena->visual_enabled)
        return SUCCESS;
    my_putstr("The player ");
    my_put_nbr(player->number);
    my_putstr("(");
    my_putstr(player->header.prog_name);
    my_putstr(")is alive.\n");
    return SUCCESS;
}
