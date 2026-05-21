/*
** EPITECH PROJECT, 2026
** instruction_parse_arg_values.c
** File description:
** Parses an instruction structure
*/
#include <stddef.h>
#include <stdlib.h>
#include "arena/arena.h"
#include "arena/instruction.h"
#include "main.h"
#include "operation.h"

static bool use_indexes(instruction_type_t type)
{
    operation_t *op_table = get_op_table();

    for (size_t i = 0; op_table[i].name; i++) {
        if (op_table[i].type == type)
            return op_table[i].indexed;
    }
    return false;
}

static size_t get_arg_size(instruction_t *instruction, size_t arg_index)
{
    switch (instruction->args[arg_index].type) {
        case T_REG:
            return REG_ID_SIZE;
        case T_DIR:
            return use_indexes(instruction->type) ? IND_SIZE : DIR_SIZE;
        case T_IND:
            return IND_SIZE;
    }
    return 0;
}

status_t instruction_parse_arg_values(arena_t *arena,
    instruction_t *instruction)
{
    size_t address = (instruction->address + instruction->size) % MEM_SIZE;
    size_t arg_size = 0;

    for (int i = 0; i < MAX_ARGS_COUNT; i++) {
        if (instruction->args[i].type == 0)
            continue;
        arg_size = get_arg_size(instruction, i);
        instruction->args[i].value = arena_get_value(arena, address, arg_size);
        address = (address + arg_size) % MEM_SIZE;
        instruction->size += arg_size;
    }
    return SUCCESS;
}
