/*
** EPITECH PROJECT, 2026
** arena_set_value.c
** File description:
** Sets a value in the arena's memory at a given address
*/
#include "arena/arena.h"
#include "arena/process.h"

void arena_set_value(arena_t *arena, process_t *proc, size_t address, int value)
{
    for (size_t i = 0; i < 4; i++) {
        arena->memory[(address + i) % MEM_SIZE]
        = (value >> (8 * (4 - i - 1))) & 0xFF;
        arena->editing_ids[(address + i) % MEM_SIZE] =
            proc && proc->owner ? proc->owner->number : 0;
        arena->write_cycles[(address + i) % MEM_SIZE] = arena->cycle;
    }
}
