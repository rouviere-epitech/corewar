/*
** EPITECH PROJECT, 2026
** process_exec_st.c
** File description:
** Executes the st instruction for a process
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"
#include "operation.h"

static size_t wrap_address(int address)
{
    int wrapped = address % (int)MEM_SIZE;

    if (wrapped < 0)
        wrapped += (int)MEM_SIZE;
    return (size_t)wrapped;
}

status_t process_exec_st(arena_t *arena, process_t *proc, instruction_t *inst)
{
    int value = instruction_get_arg_value(arena, proc, &inst->args[0]);

    if (value == -1)
        return ERROR;
    if (inst->args[1].type == T_REG) {
        if (inst->args[1].value < 1 || inst->args[1].value > REG_NUMBER)
            return ERROR;
        proc->registers[inst->args[1].value - 1] = value;
        return SUCCESS;
    }
    arena_set_value(arena,
        wrap_address(proc->pc + inst->args[1].value % IDX_MOD),
        value,
        DIR_SIZE);
    return SUCCESS;
}
