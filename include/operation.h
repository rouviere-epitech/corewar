/*
** EPITECH PROJECT, 2025
** operation.h
** File description:
** Header for the operations
*/
#ifndef OPERATION_H
    #define OPERATION_H
    #include <stdbool.h>
    #include <stddef.h>
    #include "arena/instruction.h"
    #include "main.h"
    #include "op.h"

    #define T_MIXED (T_REG | T_DIR | T_IND)

typedef struct operation_s {
    char *name;
    instruction_type_t type;
    size_t arg_count;
    args_type_t arg_types[MAX_ARGS_NUMBER];
    byte_t code;
    int nbr_cycles;
    bool indexed;
} operation_t;

operation_t *get_op_table(void);
bool op_have_coding_byte(instruction_type_t type);

#endif /* OPERATION_H */
