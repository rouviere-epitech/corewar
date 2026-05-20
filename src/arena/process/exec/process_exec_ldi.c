/*
** EPITECH PROJECT, 2026
** process_exec_ldi.c
** File description:
** Executes the ldi instruction for a process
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

status_t process_exec_ldi(arena_t *arena, process_t *proc, instruction_t *inst)
{
    int arg1 = instruction_get_arg_value(arena, proc, &inst->args[0]);
    int arg2 = instruction_get_arg_value(arena, proc, &inst->args[1]);
    int reg = inst->args[2].value;
    size_t address = wrap_address(proc->pc + ((arg1 + arg2) % IDX_MOD));

    if (reg < 1 || reg > REG_NUMBER || arg1 == -1 || arg2 == -1)
        return ERROR;
    proc->registers[reg - 1] = arena_get_value(arena, address, DIR_SIZE);
    return SUCCESS;
}
