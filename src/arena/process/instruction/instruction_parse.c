/*
** EPITECH PROJECT, 2026
** instruction_parse.c
** File description:
** Parses an instruction structure
*/
#include <stdbool.h>
#include <stdlib.h>
#include "arena/arena.h"
#include "arena/instruction.h"
#include "operation.h"

static void parse_coding_byte(arena_t *arena, instruction_t *instruction)
{
    size_t address = (instruction->address + 1) % MEM_SIZE;
    byte_t coding_byte = arena->memory[address];
    byte_t arg_type = 0;

    for (int i = 0; i < MAX_ARGS_COUNT; i++) {
        arg_type = (coding_byte >> (6 - i * 2)) & 0b11;
        if (arg_type == REG_CODE)
            instruction->args[i].type = T_REG;
        if (arg_type == DIR_CODE)
            instruction->args[i].type = T_DIR;
        if (arg_type == IND_CODE)
            instruction->args[i].type = T_IND;
    }
}

static status_t parse_instruction_arg_types(arena_t *arena,
    instruction_t *instruction)
{
    if (arena == NULL || instruction == NULL)
        return ERROR;
    if (op_have_coding_byte(instruction->type)) {
        parse_coding_byte(arena, instruction);
        instruction->size++;
    } else {
        instruction->args[0].type = T_DIR;
    }
    return SUCCESS;
}

instruction_type_t get_instruction_type(byte_t inst_code)
{
    op_t *op_table = get_op_table();

    for (size_t i = 0; op_table[i].name; i++) {
        if (op_table[i].code == inst_code)
            return op_table[i].type;
    }
    return INST_NONE;
}

status_t instruction_parse(arena_t *arena, instruction_t *instruction)
{
    byte_t inst_code = arena->memory[instruction->address % MEM_SIZE];

    if (!arena || !instruction)
        return ERROR;
    instruction->type = get_instruction_type(inst_code);
    if (instruction->type == INST_NONE)
        return ERROR;
    instruction->size++;
    if (parse_instruction_arg_types(arena, instruction) != SUCCESS)
        return ERROR;
    return instruction_parse_arg_values(arena, instruction);
}
