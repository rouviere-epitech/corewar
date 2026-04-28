/*
** EPITECH PROJECT, 2026
** parser/instruction.h
** File description:
** Header file for the instruction parser
*/
#ifndef INSTRUCTION_H_
    #define INSTRUCTION_H_
    #include "utils/array.h"
    #include "arena/player.h"
    #define MAX_ARGS_NUMBER 4

typedef enum instruction_type_e {
    INST_LIVE,
    INST_LD,
    INST_ST,
    INST_ADD,
    INST_SUB,
    INST_AND,
    INST_OR,
    INST_XOR,
    INST_ZJMP,
    INST_LDI,
    INST_STI,
    INST_FORK,
    INST_LLD,
    INST_LLDI,
    INST_LFORK,
    INST_PRINT,
    INST_NONE
} instruction_type_t;

typedef enum arg_type_e {
    ARG_REG,
    ARG_DIR,
    ARG_IND
} arg_type_t;

typedef struct arg_s {
    arg_type_t type;
    char *value;
} arg_t;

typedef struct instruction_s {
    instruction_type_t instruction_type;
    array_t *args;
} instruction_t;

arg_t *arg_create(arg_type_t type, const char *value);

instruction_t *instruction_create(instruction_type_t type);
status_t parse_instruction(byte_t instruction_byte, int fd, player_t *player);
void instruction_destroy(instruction_t *instruction);

#endif /* !INSTRUCTION_H_ */
