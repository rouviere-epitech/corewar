/*
** EPITECH PROJECT, 2026
** arena_get_value.c
** File description:
** Gets a value from the arena's memory at a given address and size
*/
#include <stddef.h>
#include <stdint.h>
#include "arena/arena.h"

static int sign_extend(uint32_t value, size_t size)
{
    switch (size) {
        case 1:
            return (int8_t)value;
        case 2:
            return (int16_t)value;
        case 4:
            return (int32_t)value;
        default:
            return (int)value;
    }
}

int arena_get_value(arena_t *arena, size_t address, size_t size)
{
    uint32_t value = 0;

    for (size_t i = 0; i < size; i++) {
        value <<= 8;
        value |= (unsigned char)arena->memory[(address + i) % MEM_SIZE];
    }
    return sign_extend(value, size);
}
