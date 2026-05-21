/*
** EPITECH PROJECT, 2026
** arena/process.h
** File description:
** Process management in the arena
*/
#ifndef PROCESS_H_
    #define PROCESS_H_
    #include <stdbool.h>
    #include <stddef.h>
    #include "arena/arena.h"
    #include "arena/instruction.h"
    #include "arena/player.h"
    #define REG_NUMBER 16
    #define CYCLE_TO_DIE 1536
    #define CYCLE_DELTA 5
    #define NBR_LIVE 40
    #define MAX_CHECKS 10

typedef struct process_s {
    bool alive;
    size_t id;
    size_t pc;
    size_t last_live_cycle;
    bool carry;
    int registers[REG_NUMBER];
    player_t *owner;
    int cycles_to_wait;
} process_t;

process_t *process_create(player_t *player, size_t id);
void process_destroy(process_t *process);
status_t
process_init_memory(arena_t *arena, process_t *process, size_t address);
status_t process_run_cycle(arena_t *arena, process_t *process);
status_t process_run_instruction(arena_t *arena, process_t *process);
status_t process_dump(process_t *process);

status_t process_execute(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_live(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_ld(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_st(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_add(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_sub(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_and(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_or(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_xor(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_zjmp(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_ldi(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_sti(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_fork(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_lld(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_lldi(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_lfork(arena_t *a, process_t *proc, instruction_t *inst);
status_t process_exec_print(arena_t *a, process_t *proc, instruction_t *inst);

#endif /* !PROCESS_H_ */
