/*
** EPITECH PROJECT, 2026
** process_exec_add.c
** File description:
** Executes the add instruction for a process
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"

status_t process_exec_and(arena_t *arena, process_t *proc, instruction_t *inst)
{
    int arg1 = instruction_get_arg_value(arena, proc, &inst->args[0]);
    int arg2 = instruction_get_arg_value(arena, proc, &inst->args[1]);
    int reg = inst->args[2].value;

    (void)arena;
    if (reg < 1 || reg > REG_NUMBER || arg1 == -1 || arg2 == -1)
        return ERROR;
    proc->registers[reg - 1] = arg1 & arg2;
    proc->carry = proc->registers[reg - 1] == 0;
    return SUCCESS;
}
