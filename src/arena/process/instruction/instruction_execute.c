/*
** EPITECH PROJECT, 2026
** instruction_execute.c
** File description:
** Executes the current instruction of a process
*/
#include "arena/arena.h"
#include "arena/instruction.h"
#include "arena/process.h"
#include "main.h"

static const op_exec_t op_exec_table[] = {{INST_LIVE, process_exec_live},
    {INST_LD, process_exec_ld},
    {INST_ST, process_exec_st},
    {INST_ADD, process_exec_add},
    {INST_SUB, process_exec_sub},
    {INST_AND, process_exec_and},
    {INST_OR, process_exec_or},
    {INST_XOR, process_exec_xor},
    {INST_ZJMP, process_exec_zjmp},
    {INST_LDI, process_exec_ldi},
    {INST_STI, process_exec_sti},
    {INST_FORK, process_exec_fork},
    {INST_LLD, process_exec_lld},
    {INST_LLDI, process_exec_lldi},
    {INST_LFORK, process_exec_lfork},
    {INST_PRINT, process_exec_print}};

status_t instruction_execute(arena_t *arena,
    process_t *process,
    instruction_t *instruction)
{
    for (size_t i = 0; i < sizeof(op_exec_table) / sizeof(op_exec_t); i++) {
        if (op_exec_table[i].type == instruction->type)
            return op_exec_table[i].exec(arena, process, instruction);
    }
    return ERROR;
}
