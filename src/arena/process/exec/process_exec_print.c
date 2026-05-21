/*
** EPITECH PROJECT, 2026
** process_exec_print.c
** File description:
** Executes the print instruction for a process
*/
#include <unistd.h>
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"

status_t
process_exec_aff(arena_t *arena, process_t *proc, instruction_t *inst)
{
    int value = 0;
    unsigned char output = 0;

    if (!instruction_is_arg_valid(&inst->args[0]))
        return ERROR;
    value = instruction_get_arg_value(arena, proc, &inst->args[0]);
    output = (unsigned char)(value % 256);
    if (write(1, &output, 1) < 0)
        return ERROR;
    return SUCCESS;
}
