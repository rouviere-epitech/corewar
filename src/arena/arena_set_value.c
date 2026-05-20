/*
** EPITECH PROJECT, 2026
** arena_set_value.c
** File description:
** Sets a value in the arena's memory at a given address
*/
#include "arena/arena.h"

void arena_set_value(arena_t *arena, size_t address, int value, size_t size)
{
    for (size_t i = 0; i < size; i++) {
        arena->memory[(address + i) % MEM_SIZE]
        = (value >> (8 * (size - i - 1))) & 0xFF;
    }
}
