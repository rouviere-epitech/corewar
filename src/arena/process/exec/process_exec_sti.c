/*
** EPITECH PROJECT, 2026
** process_exec_sti.c
** File description:
** Executes the sti instruction for a process
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"

status_t process_exec_sti(arena_t *arena, process_t *proc, instruction_t *inst)
{
    int reg1 = inst->args[0].value;
    int arg2 = 0;
    int arg3 = 0;
    size_t address = 0;

    if (instruction_get_arg_value(arena, proc, &inst->args[1], &arg2) == ERROR)
        return ERROR;
    if (instruction_get_arg_value(arena, proc, &inst->args[2], &arg3) == ERROR)
        return ERROR;
    if (reg1 < 1 || reg1 > REG_NUMBER)
        return ERROR;
    address = arena_wrap_address((int)proc->pc + ((arg2 + arg3) % IDX_MOD));
    arena_set_value(arena, proc, address, proc->registers[reg1 - 1]);
    return SUCCESS;
}
