/*
** EPITECH PROJECT, 2026
** process_exec_lldi.c
** File description:
** Executes the lldi instruction for a process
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

status_t process_exec_lldi(arena_t *arena, process_t *proc, instruction_t *inst)
{
    int arg1 = 0;
    int arg2 = 0;
    int reg3 = inst->args[2].value;
    size_t address = 0;

    if (reg3 < 1 || reg3 > REG_NUMBER ||
        !instruction_is_arg_valid(&inst->args[0]) ||
        !instruction_is_arg_valid(&inst->args[1]))
        return ERROR;
    arg1 = instruction_get_arg_value_indexed(arena, proc, &inst->args[0],
        false);
    arg2 = instruction_get_arg_value_indexed(arena, proc, &inst->args[1],
        false);
    address = wrap_address((int)proc->pc + arg1 + arg2);
    proc->registers[reg3 - 1] = arena_get_value(arena, address, DIR_SIZE);
    proc->carry = proc->registers[reg3 - 1] == 0;
    return SUCCESS;
}
