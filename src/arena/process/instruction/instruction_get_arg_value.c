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

int instruction_get_arg_value(arena_t *arena, process_t *process, arg_t *arg)
{
    size_t address = 0;

    if (!arena || !process || !arg)
        return 0;
    switch (arg->type) {
        case T_REG:
            if (arg->value < 1 || arg->value > REG_NUMBER)
                return -1;
            return process->registers[arg->value - 1];
        case T_DIR:
            return arg->value;
        case T_IND:
            address = (process->pc + arg->value) % MEM_SIZE;
            return arena_get_value(arena, address, DIR_SIZE);
        default:
            return 0;
    }
}
