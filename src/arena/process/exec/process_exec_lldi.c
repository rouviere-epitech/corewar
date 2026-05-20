/*
** EPITECH PROJECT, 2026
** process_exec_lldi.c
** File description:
** Executes the lldi instruction for a process
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"

status_t process_exec_lldi(arena_t *arena, process_t *proc, instruction_t *inst)
{
    int arg1 = 0;
    int arg2 = 0;
    int reg3 = inst->args[2].value;
    size_t address = 0;

    if (instruction_get_long_arg_value(arena, proc, &inst->args[0], &arg1)
        == ERROR)
        return ERROR;
    if (instruction_get_long_arg_value(arena, proc, &inst->args[1], &arg2)
        == ERROR)
        return ERROR;
    if (reg3 < 1 || reg3 > REG_NUMBER)
        return ERROR;
    address = arena_wrap_address((int)proc->pc + arg1 + arg2);
    proc->registers[reg3 - 1] = arena_get_value(arena, address, DIR_SIZE);
    proc->carry = proc->registers[reg3 - 1] == 0;
    return SUCCESS;
}
