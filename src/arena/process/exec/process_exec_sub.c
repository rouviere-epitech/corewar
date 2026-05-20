/*
** EPITECH PROJECT, 2026
** process_exec_sub.c
** File description:
** Executes the sub instruction for a process
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"

status_t process_exec_sub(arena_t *arena, process_t *proc, instruction_t *inst)
{
    int val1 = 0;
    int val2 = 0;
    int reg = inst->args[2].value;

    if (instruction_get_arg_value(arena, proc, &inst->args[0], &val1) == ERROR)
        return ERROR;
    if (instruction_get_arg_value(arena, proc, &inst->args[1], &val2) == ERROR)
        return ERROR;
    if (reg < 1 || reg > REG_NUMBER)
        return ERROR;
    proc->registers[reg - 1] = val1 - val2;
    proc->carry = proc->registers[reg - 1] == 0;
    return SUCCESS;
}
