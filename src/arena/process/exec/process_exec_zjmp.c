/*
** EPITECH PROJECT, 2026
** process_exec_zjmp.c
** File description:
** Executes the zjmp instruction for a process
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"

status_t process_exec_zjmp(arena_t *arena, process_t *proc, instruction_t *inst)
{
    (void)arena;
    if (proc->carry)
        proc->pc = arena_wrap_address((int)proc->pc
            + inst->args[0].value % IDX_MOD - inst->size);
    return SUCCESS;
}
