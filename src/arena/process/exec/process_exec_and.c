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
    int arg1 = 0;
    int arg2 = 0;
    int reg = inst->args[2].value;

    if (reg < 1 || reg > REG_NUMBER ||
        !instruction_is_arg_valid(&inst->args[0]) ||
        !instruction_is_arg_valid(&inst->args[1]))
        return ERROR;
    arg1 = instruction_get_arg_value(arena, proc, &inst->args[0]);
    arg2 = instruction_get_arg_value(arena, proc, &inst->args[1]);
    proc->registers[reg - 1] = arg1 & arg2;
    proc->carry = proc->registers[reg - 1] == 0;
    return SUCCESS;
}
