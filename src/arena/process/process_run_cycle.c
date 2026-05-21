/*
** EPITECH PROJECT, 2026
** process_run_cycle.c
** File description:
** Runs a single cycle of the arena, executing all processes
*/
#include "arena/arena.h"
#include "arena/process.h"
#include "main.h"
#include "operation.h"

static status_t wait_for_next_instruction(arena_t *arena, process_t *process)
{
    unsigned char inst_code = arena->memory[process->pc % MEM_SIZE];
    operation_t *op_table = get_op_table();

    for (size_t i = 0; op_table[i].name; i++) {
        if (op_table[i].code == inst_code) {
            process->cycles_to_wait = op_table[i].nbr_cycles;
            process->pc = process->pc % MEM_SIZE;
            return SUCCESS;
        }
    }
    process->pc = (process->pc + 1) % MEM_SIZE;
    return ERROR;
}

status_t process_run_cycle(arena_t *arena, process_t *process)
{
    if (!arena || !process)
        return ERROR;
    if (!process->alive)
        return SUCCESS;
    if (process->cycles_to_wait == -1) {
        if (wait_for_next_instruction(arena, process) != SUCCESS)
            return SUCCESS;
        if (process->cycles_to_wait <= 0) {
            return ERROR;
        }
    }
    if (process->cycles_to_wait > 0)
        process->cycles_to_wait--;
    if (process->cycles_to_wait > 0)
        return SUCCESS;
    if (process_run_instruction(arena, process) != SUCCESS)
        return SUCCESS;
    wait_for_next_instruction(arena, process);
    return SUCCESS;
}
