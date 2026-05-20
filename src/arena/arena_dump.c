/*
** EPITECH PROJECT, 2026
** arena_dump_memory.c
** File description:
** Dumps the arena's memory in a formatted way
*/
#include <unistd.h>
#include "arena/arena.h"
#include "arena/process.h"
#include "utils/utils.h"

static const char *color_id_to_ascii(ssize_t color_id)
{
    const char *colors[] = {
        "\033[91m",
        "\033[93m",
        "\033[92m",
        "\033[96m",
        "\033[94m",
        "\033[95m",
        "\033[97m",
        "\033[33m",
    };

    if (color_id == -1)
        return "\033[0m";
    return colors[color_id % 8];
}

static void my_put_hex_byte(ssize_t color_id, byte_t byte)
{
    const char *hex_digits = "0123456789ABCDEF";
    char hex[3];

    my_putstr(color_id_to_ascii(color_id));
    hex[0] = (hex_digits[(byte >> 4) & 0x0F]);
    hex[1] = hex_digits[byte & 0x0F];
    hex[2] = '\0';
    my_putstr(hex);
}

static void my_put_hex_int(ssize_t color_id, int value)
{
    for (int i = 3; i >= 0; i--)
        my_put_hex_byte(color_id, (value >> (i * 8)) & 0xFF);
}

static bool is_line_same_as_previous(arena_t *arena, size_t line_start)
{
    bool is_last_line = line_start + 32 >= MEM_SIZE;

    if (line_start < 32 || is_last_line)
        return false;
    for (size_t i = 0; i < 32; i++) {
        if (arena->memory[line_start + i] != arena->memory[line_start - 32 + i])
            return false;
    }
    return true;
}

static status_t
dump_memory_line(arena_t *arena, size_t line_start, bool *skipping)
{
    if (is_line_same_as_previous(arena, line_start)) {
        if (!*skipping)
            my_putstr("*\n");
        *skipping = true;
        return SUCCESS;
    }
    *skipping = false;
    my_put_hex_int(-1, line_start);
    my_putstr(": ");
    for (size_t i = line_start; i < line_start + 32; i++) {
        my_put_hex_byte(arena->editing_ids[i], arena->memory[i]);
        my_putstr(" ");
    }
    my_putstr("\n");
    return SUCCESS;
}

static status_t dump_memory(arena_t *arena)
{
    bool skipping = false;

    if (!arena)
        return ERROR;
    for (size_t i = 0; i < MEM_SIZE; i += 32) {
        if (dump_memory_line(arena, i, &skipping) != SUCCESS)
            return ERROR;
    }
    return SUCCESS;
}

status_t arena_dump_memory(arena_t *arena)
{
    if (!arena)
        return ERROR;
    my_putstr("Cycle: ");
    my_put_nbr(arena->cycle);
    my_putstr("\nRegisters:\n");
    for (size_t i = 0; i < arena->processes->count; i++) {
        if (process_dump(arena->processes->data[i]) != SUCCESS)
            return ERROR;
    }
    if (dump_memory(arena) != SUCCESS)
        return ERROR;
    return SUCCESS;
}
