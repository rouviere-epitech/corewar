/*
** EPITECH PROJECT, 2026
** process_run_instruction.c
** File description:
** Run the current instruction of a process
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"

static status_t skip_invalid_instruction(process_t *process,
    instruction_t *instruction, size_t offset)
{
    process->pc = (process->pc + offset) % MEM_SIZE;
    process->cycles_to_wait = -1;
    instruction_destroy(instruction);
    return SUCCESS;
}

status_t process_run_instruction(arena_t *arena, process_t *process)
{
    instruction_t *instruction = NULL;

    if (!arena || !process)
        return ERROR;
    instruction = instruction_create(process->pc);
    if (!instruction)
        return ERROR;
    if (instruction_parse(arena, instruction) != SUCCESS) {
        return skip_invalid_instruction(process, instruction, 1);
    }
    if (instruction_execute(arena, process, instruction) != SUCCESS) {
        return skip_invalid_instruction(process, instruction,
            instruction->size);
    }
    process->pc = (process->pc + instruction->size) % MEM_SIZE;
    instruction_destroy(instruction);
    return SUCCESS;
}
