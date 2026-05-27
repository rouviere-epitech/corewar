/*
** EPITECH PROJECT, 2026
** process_init_memory.c
** File description:
** Init a process's memory with default values
*/
#include <stdlib.h>
#include "arena/arena.h"
#include "arena/process.h"
#include "main.h"

status_t process_init_memory(arena_t *arena, process_t *process, size_t address)
{
    player_t *player = process->owner;

    process->pc = address;
    for (int i = 0; i < player->header.prog_size; i++) {
        arena->memory[address] = player->content[i];
        arena->editing_ids[address] = player->number;
        arena->write_cycles[address] = 0;
        address++;
        address %= MEM_SIZE;
    }
    return SUCCESS;
}
