/*
** EPITECH PROJECT, 2026
** process_create.c
** File description:
** Creates a process structure with default values
*/
#include <stdlib.h>
#include "arena/process.h"

process_t *process_create(player_t *player)
{
    process_t *process = malloc(sizeof(process_t));

    if (process == NULL)
        return NULL;
    process->owner = player;
    process->pc = 0;
    process->carry = 0;
    for (int i = 0; i < REG_NUMBER; i++)
        process->registers[i] = 0;
    return process;
}
