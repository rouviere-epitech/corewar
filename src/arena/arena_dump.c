/*
** EPITECH PROJECT, 2026
** arena_dump_memory.c
** File description:
** Dumps the arena's memory in the expected format
*/
#include "arena/arena.h"
#include "arena/process.h"
#include "utils/utils.h"

static void my_put_hex_byte(byte_t byte)
{
    char *digits = "0123456789ABCDEF";
    char output[3];

    output[0] = digits[(byte >> 4) & 0x0F];
    output[1] = digits[byte & 0x0F];
    output[2] = '\0';
    my_putstr(output);
}

static void my_put_hex_int(int value)
{
    unsigned int raw = (unsigned int)value;

    for (int i = 3; i >= 0; i--)
        my_put_hex_byte((raw >> (i * 8)) & 0xFF);
}

static void dump_memory_header(void)
{
    my_putstr("Memory:");
    for (int i = 0; i < 32; i++) {
        my_put_hex_byte(i);
        my_putstr(i == 31 ? "\n" : " ");
    }
}

static void dump_memory_line(arena_t *arena, size_t line_start)
{
    my_put_hex_int((int)line_start);
    my_putstr(": ");
    for (size_t i = 0; i < 32; i++) {
        my_put_hex_byte(arena->memory[line_start + i]);
        my_putstr(i == 31 ? "\n" : " ");
    }
}

static void dump_memory(arena_t *arena)
{
    dump_memory_header();
    for (size_t i = 0; i < MEM_SIZE; i += 32)
        dump_memory_line(arena, i);
}

status_t arena_dump_memory(arena_t *arena)
{
    if (!arena)
        return ERROR;
    my_putstr("Cycle: ");
    my_put_nbr(arena->cycle);
    my_putstr("\nRegisters:\n");
    for (size_t i = 0; i < arena->processes->count; i++)
        if (process_dump(arena->processes->data[i]) != SUCCESS)
            return ERROR;
    dump_memory(arena);
    return SUCCESS;
}
