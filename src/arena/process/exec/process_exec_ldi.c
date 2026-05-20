/*
** EPITECH PROJECT, 2026
** process_exec_ldi.c
** File description:
** Executes the ldi instruction for a process
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"

status_t process_exec_ldi(arena_t *arena, process_t *proc, instruction_t *inst)
{
    int arg1 = 0;
    int arg2 = 0;
    int reg = inst->args[2].value;
    size_t address = 0;

    if (instruction_get_arg_value(arena, proc, &inst->args[0], &arg1) == ERROR)
        return ERROR;
    if (instruction_get_arg_value(arena, proc, &inst->args[1], &arg2) == ERROR)
        return ERROR;
    if (reg < 1 || reg > REG_NUMBER)
        return ERROR;
    address = arena_wrap_address((int)proc->pc + ((arg1 + arg2) % IDX_MOD));
    proc->registers[reg - 1] = arena_get_value(arena, address, DIR_SIZE);
    return SUCCESS;
}
