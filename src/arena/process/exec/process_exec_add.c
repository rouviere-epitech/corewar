/*
** EPITECH PROJECT, 2026
** process_exec_add.c
** File description:
** Executes the add instruction for a process
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"

status_t process_exec_add(arena_t *arena, process_t *proc, instruction_t *inst)
{
    int reg1 = inst->args[0].value - 1;
    int reg2 = inst->args[1].value - 1;
    int reg3 = inst->args[2].value - 1;

    (void)arena;
    if (reg1 < 0 || reg1 >= REG_NUMBER || reg2 < 0 || reg2 >= REG_NUMBER
        || reg3 < 0 || reg3 >= REG_NUMBER)
        return ERROR;
    proc->registers[reg3] = proc->registers[reg1] + proc->registers[reg2];
    proc->carry = proc->registers[reg3] == 0;
    return SUCCESS;
}
