/*
** EPITECH PROJECT, 2026
** process_exec_lfork.c
** File description:
** Executes the lfork instruction for a process
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"

static int wrap_address(int address)
{
    int wrapped = address % (int)MEM_SIZE;

    if (wrapped < 0)
        wrapped += (int)MEM_SIZE;
    return wrapped;
}

status_t process_exec_lfork(arena_t *a, process_t *proc, instruction_t *inst)
{
    process_t *child = process_create(proc->owner, a->processes->count);

    if (!child)
        return ERROR;
    child->pc = wrap_address((int)proc->pc + inst->args[0].value);
    child->last_live_cycle = proc->last_live_cycle;
    child->carry = proc->carry;
    for (size_t i = 0; i < REG_NUMBER; i++)
        child->registers[i] = proc->registers[i];
    if (array_push(a->processes, child) == ERROR) {
        process_destroy(child);
        return ERROR;
    }
    return SUCCESS;
}
