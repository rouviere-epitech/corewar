/*
** EPITECH PROJECT, 2026
** arena_get_value.c
** File description:
** Gets a value from the arena's memory at a given address and size
*/
#include <stddef.h>
#include "arena/arena.h"

int arena_get_value(arena_t *arena, size_t address, size_t size)
{
    int value = 0;

    for (size_t i = 0; i < size; i++) {
        value <<= 8;
        value |= arena->memory[(address + i) % MEM_SIZE];
    }
    return value;
}
