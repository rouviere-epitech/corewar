/*
** EPITECH PROJECT, 2026
** instruction_get_arg_value.c
** File description:
** Get an instruction argument value
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"
#include "operation.h"

static status_t get_register_value(process_t *process, arg_t *arg, int *value)
{
    if (arg->value < 1 || arg->value > REG_NUMBER)
        return ERROR;
    *value = process->registers[arg->value - 1];
    return SUCCESS;
}

static status_t get_arg_value(arena_t *arena,
    process_t *process, arg_t *arg, int *value)
{
    size_t address = 0;

    if (!arena || !process || !arg || !value)
        return ERROR;
    if (arg->type == T_REG)
        return get_register_value(process, arg, value);
    if (arg->type == T_DIR) {
        *value = arg->value;
        return SUCCESS;
    }
    address = arena_wrap_address((int)process->pc + arg->value % IDX_MOD);
    *value = arena_get_value(arena, address, DIR_SIZE);
    return SUCCESS;
}

status_t instruction_get_arg_value(arena_t *arena,
    process_t *process, arg_t *arg, int *value)
{
    return get_arg_value(arena, process, arg, value);
}

status_t instruction_get_long_arg_value(arena_t *arena,
    process_t *process, arg_t *arg, int *value)
{
    size_t address = 0;

    if (!arena || !process || !arg || !value)
        return ERROR;
    if (arg->type != T_IND)
        return get_arg_value(arena, process, arg, value);
    address = arena_wrap_address((int)process->pc + arg->value);
    *value = arena_get_value(arena, address, DIR_SIZE);
    return SUCCESS;
}
