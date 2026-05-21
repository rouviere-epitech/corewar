/*
** EPITECH PROJECT, 2026
** arena_dump_memory.c
** File description:
** Dumps the arena's memory in a formatted way
*/
#include "arena/arena.h"
#include "arena/process.h"
#include "utils/utils.h"

static status_t my_put_hex_byte(byte_t byte)
{
    const char *hex_digits = "0123456789ABCDEF";
    unsigned char value = (unsigned char)byte;
    char hex[3];

    hex[0] = hex_digits[(value >> 4) & 0x0F];
    hex[1] = hex_digits[value & 0x0F];
    hex[2] = '\0';
    return my_putstr(hex);
}

static status_t my_put_hex_int(unsigned int value)
{
    for (int i = 3; i >= 0; i--) {
        if (my_put_hex_byte((byte_t)((value >> (i * 8)) & 0xFF)) != SUCCESS)
            return ERROR;
    }
    return SUCCESS;
}

static status_t dump_memory_header(void)
{
    if (my_putstr("Memory:") != SUCCESS)
        return ERROR;
    for (size_t i = 0; i < 32; i++) {
        if (my_put_hex_byte((byte_t)i) != SUCCESS)
            return ERROR;
        if (i < 31 && my_putstr(" ") != SUCCESS)
            return ERROR;
    }
    if (my_putstr("\n") != SUCCESS)
        return ERROR;
    for (size_t i = 0; i < 32; i++) {
        if (my_putstr("--") != SUCCESS)
            return ERROR;
        if (i < 31 && my_putstr(" ") != SUCCESS)
            return ERROR;
    }
    if (my_putstr("\n") != SUCCESS)
        return ERROR;
    return SUCCESS;
}

static status_t dump_memory_line(arena_t *arena, size_t line_start)
{
    if (my_put_hex_int((unsigned int)line_start) != SUCCESS ||
        my_putstr(": ") != SUCCESS)
        return ERROR;
    for (size_t i = line_start; i < line_start + 32; i++) {
        if (my_put_hex_byte(arena->memory[i]) != SUCCESS)
            return ERROR;
        if (i < line_start + 31 && my_putstr(" ") != SUCCESS)
            return ERROR;
    }
    if (my_putstr("\n") != SUCCESS)
        return ERROR;
    return SUCCESS;
}

static status_t dump_memory(arena_t *arena)
{
    if (!arena)
        return ERROR;
    if (dump_memory_header() != SUCCESS)
        return ERROR;
    for (size_t i = 0; i < MEM_SIZE; i += 32) {
        if (dump_memory_line(arena, i) != SUCCESS)
            return ERROR;
    }
    return SUCCESS;
}

status_t arena_dump_memory(arena_t *arena)
{
    if (!arena)
        return ERROR;
    if (my_putstr("Cycle: ") != SUCCESS ||
        my_put_nbr(arena->cycle) == -1 ||
        my_putstr("\nRegisters:\n") != SUCCESS)
        return ERROR;
    for (size_t i = 0; i < arena->processes->count; i++) {
        if (process_dump(arena->processes->data[i]) != SUCCESS)
            return ERROR;
    }
    if (dump_memory(arena) != SUCCESS)
        return ERROR;
    return SUCCESS;
}
