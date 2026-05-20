/*
** EPITECH PROJECT, 2026
** process_exec_sti.c
** File description:
** Executes the sti instruction for a process
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"

static size_t wrap_address(int address)
{
    int wrapped = address % (int)MEM_SIZE;

    if (wrapped < 0)
        wrapped += (int)MEM_SIZE;
    return (size_t)wrapped;
}

status_t process_exec_sti(arena_t *arena, process_t *proc, instruction_t *inst)
{
    int reg1 = inst->args[0].value;
    int arg2 = instruction_get_arg_value(arena, proc, &inst->args[1]);
    int arg3 = instruction_get_arg_value(arena, proc, &inst->args[2]);
    size_t address = 0;

    if (reg1 < 1 || reg1 > REG_NUMBER || arg2 == -1 || arg3 == -1)
        return ERROR;
    address = wrap_address(proc->pc + ((arg2 + arg3) % IDX_MOD));
    arena_set_value(arena, address, proc->registers[reg1 - 1], DIR_SIZE);
    return SUCCESS;
}
