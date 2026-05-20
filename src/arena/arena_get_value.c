/*
** EPITECH PROJECT, 2026
** arena_get_value.c
** File description:
** Gets a value from the arena's memory at a given address and size
*/
#include <stddef.h>
#include <stdint.h>
#include "arena/arena.h"

static int sign_extend(unsigned int value, size_t size)
{
    if (size == 2 && (value & 0x8000))
        return (int)(value | 0xFFFF0000);
    if (size == 4)
        return (int)(int32_t)value;
    return (int)value;
}

int arena_get_value(arena_t *arena, size_t address, size_t size)
{
    unsigned int value = 0;

    for (size_t i = 0; i < size; i++) {
        value <<= 8;
        value |= arena->memory[(address + i) % MEM_SIZE];
    }
    return sign_extend(value, size);
}
