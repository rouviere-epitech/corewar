/*
** EPITECH PROJECT, 2026
** process_exec_lld.c
** File description:
** Executes the lld instruction for a process
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"

status_t process_exec_lld(arena_t *arena, process_t *proc, instruction_t *inst)
{
    int value = 0;
    int reg = inst->args[1].value;

    if (instruction_get_long_arg_value(arena, proc, &inst->args[0], &value)
        == ERROR)
        return ERROR;
    if (reg < 1 || reg > REG_NUMBER)
        return ERROR;
    proc->registers[reg - 1] = value;
    proc->carry = proc->registers[reg - 1] == 0;
    return SUCCESS;
}
