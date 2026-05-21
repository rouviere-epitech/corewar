/*
** EPITECH PROJECT, 2026
** process_run_instruction.c
** File description:
** Run the current instruction of a process
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"

static status_t fail_parsing(process_t *process, instruction_t *instruction)
{
    if (instruction->size == 0)
        instruction->size = 1;
    process->pc = (process->pc + instruction->size) % MEM_SIZE;
    instruction_destroy(instruction);
    return ERROR;
}

status_t process_run_instruction(arena_t *arena, process_t *process)
{
    instruction_t *instruction = NULL;

    if (!arena || !process)
        return ERROR;
    instruction = instruction_create(process->pc);
    if (!instruction)
        return ERROR;
    if (instruction_parse(arena, instruction) != SUCCESS)
        return fail_parsing(process, instruction);
    if (instruction_execute(arena, process, instruction) != SUCCESS) {
        process->pc = (process->pc + instruction->size) % MEM_SIZE;
        instruction_destroy(instruction);
        return ERROR;
    }
    process->pc = (process->pc + instruction->size) % MEM_SIZE;
    instruction_destroy(instruction);
    return SUCCESS;
}
