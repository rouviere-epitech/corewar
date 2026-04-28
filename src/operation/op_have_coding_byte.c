/*
** EPITECH PROJECT, 2026
** op_have_coding_byte.c
** File description:
** Checks if an operation has a coding byte
*/
#include <stdbool.h>
#include "operation.h"

bool op_have_coding_byte(instruction_type_t type)
{
    if (type == INST_LIVE || type == INST_ZJMP)
        return false;
    if (type == INST_FORK || type == INST_LFORK)
        return false;
    return true;
}
