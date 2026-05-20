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

    #define MAX_ARG_COUNT 4 /* this may not be changed 2^*IND_SIZE */
    #define REG_COUNT 16

    #define T_REG 1
    #define T_DIR 2
    #define T_IND 4
    #define T_MIXED (T_REG | T_DIR | T_IND)

typedef char args_type_t;

typedef struct op_s {
    char *name;
    instruction_type_t type;
    size_t arg_count;
    args_type_t arg_types[MAX_ARG_COUNT];
    byte_t code;
    int nbr_cycles;
    bool indexed;
} op_t;

op_t *get_op_table(void);
bool op_have_coding_byte(instruction_type_t type);

#endif /* OPERATION_H */
