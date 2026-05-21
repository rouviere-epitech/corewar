/*
** EPITECH PROJECT, 2026
** process_create.c
** File description:
** Creates a process structure with default values
*/
#include <stdlib.h>
#include "arena/process.h"

process_t *process_create(player_t *player, size_t id)
{
    process_t *process = malloc(sizeof(process_t));

    if (process == NULL)
        return NULL;
    process->id = id;
    process->owner = player;
    process->pc = 0;
    process->last_live_cycle = 0;
    process->carry = 0;
    process->cycles_to_wait = -1;
    process->alive = true;
    process->registers[0] = player->number;
    for (int i = 1; i < REG_NUMBER; i++)
        process->registers[i] = 0;
    return process;
}
