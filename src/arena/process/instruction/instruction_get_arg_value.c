/*
** EPITECH PROJECT, 2026
** instruction_get_arg_value.c
** File description:
** Get the value of an instruction's arguments from the arena's memory
*/
#include <stddef.h>
#include <stdlib.h>
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"
#include "operation.h"

static size_t wrap_address(int address)
{
    int wrapped = address % (int)MEM_SIZE;

    if (wrapped < 0)
        wrapped += (int)MEM_SIZE;
    return (size_t)wrapped;
}

bool instruction_is_arg_valid(arg_t *arg)
{
    if (!arg)
        return false;
    return arg->type != T_REG || (arg->value >= 1 && arg->value <= REG_NUMBER);
}

int instruction_get_arg_value_indexed(arena_t *arena, process_t *process,
    arg_t *arg, bool indexed)
{
    size_t address = 0;
    int offset = 0;

    if (!arena || !process || !arg)
        return 0;
    switch (arg->type) {
        case T_REG:
            if (!instruction_is_arg_valid(arg))
                return 0;
            return process->registers[arg->value - 1];
        case T_DIR:
            return arg->value;
        case T_IND:
            offset = indexed ? arg->value % IDX_MOD : arg->value;
            address = wrap_address((int)process->pc + offset);
            return arena_get_value(arena, address, DIR_SIZE);
        default:
            return 0;
    }
}

int instruction_get_arg_value(arena_t *arena, process_t *process, arg_t *arg)
{
    return instruction_get_arg_value_indexed(arena, process, arg, true);
}
