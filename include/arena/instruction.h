/*
** EPITECH PROJECT, 2026
** parser/instruction.h
** File description:
** Header file for the instruction parser
*/
#ifndef INSTRUCTION_H_
    #define INSTRUCTION_H_
    #include <stddef.h>
    #include <stdint.h>
    #include "main.h"
    #include "arena/arena.h"
    #include "arena/_contracts.h"
    #define MAX_ARGS_COUNT 4

    #define REG_SIZE 4
    #define REG_ARG_SIZE 1
    #define IND_SIZE 2
    #define DIR_SIZE 4

    #define REG_CODE 0b01
    #define DIR_CODE 0b10
    #define IND_CODE 0b11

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

typedef int8_t reg_t;
typedef int16_t direct_t;
typedef int32_t indirect_t;

typedef struct arg_s {
    int type;
    int value;
} arg_t;

typedef struct instruction_s {
    size_t address;
    instruction_type_t type;
    arg_t args[MAX_ARGS_COUNT];
    size_t size;
} instruction_t;

typedef struct op_exec_s {
    instruction_type_t type;
    status_t (*exec)(arena_t *arena, process_t *proc, instruction_t *inst);
} op_exec_t;

instruction_t *instruction_create(size_t address);
status_t instruction_parse(arena_t *arena, instruction_t *instruction);
status_t instruction_execute(arena_t *a, process_t *proc, instruction_t *inst);
void instruction_destroy(instruction_t *instruction);
status_t instruction_parse_arg_values(arena_t *arena,
    instruction_t *instruction);
status_t instruction_get_arg_value(arena_t *arena,
    process_t *process, arg_t *arg, int *value);
status_t instruction_get_long_arg_value(arena_t *arena,
    process_t *process, arg_t *arg, int *value);
void instruction_destroy(instruction_t *instruction);

#endif /* !INSTRUCTION_H_ */
