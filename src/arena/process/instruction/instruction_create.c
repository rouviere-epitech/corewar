/*
** EPITECH PROJECT, 2026
** instruction_create.c
** File description:
** Creates an instruction structure with default values
*/
#include <stdlib.h>
#include "arena/instruction.h"

instruction_t *instruction_create(size_t address)
{
    instruction_t *instruction = malloc(sizeof(instruction_t));

    if (instruction == NULL)
        return NULL;
    instruction->address = address;
    instruction->type = 0;
    instruction->size = 0;
    for (size_t i = 0; i < MAX_ARGS_COUNT; i++) {
        instruction->args[i].type = 0;
        instruction->args[i].value = 0;
    }
    return instruction;
}
