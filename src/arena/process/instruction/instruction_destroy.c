/*
** EPITECH PROJECT, 2026
** instruction_destroy.c
** File description:
** Destroys an instruction structure and frees its memory
*/
#include <stdlib.h>
#include "arena/instruction.h"

void instruction_destroy(instruction_t *instruction)
{
    if (instruction == NULL)
        return;
    free(instruction);
}
