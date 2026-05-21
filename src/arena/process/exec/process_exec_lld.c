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
    int value = instruction_get_arg_value_indexed(arena, proc,
        &inst->args[0], false);
    int reg = inst->args[1].value;

    if (reg < 1 || reg > REG_NUMBER ||
        !instruction_is_arg_valid(&inst->args[0]))
        return ERROR;
    proc->registers[reg - 1] = value;
    proc->carry = proc->registers[reg - 1] == 0;
    return SUCCESS;
}
