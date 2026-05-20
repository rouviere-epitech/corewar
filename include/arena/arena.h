/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** arena
*/

#ifndef ARENA_H_
    #define ARENA_H_
    #include <sys/types.h>
    #include "arena/_contracts.h"
    #include "utils/array.h"
    #include "main.h"
    #define MEM_SIZE (sizeof(byte_t) * 6 * 1024)
    #define IDX_MOD 512

typedef struct arena_s {
    int dump_cycle;
    int cycle_to_die;
    int live_count;
    array_t *players;
    array_t *processes;
    player_t *last_live_player;
    byte_t memory[MEM_SIZE];
    ssize_t editing_ids[MEM_SIZE];
    size_t cycle;
    size_t cycles_since_check;
} arena_t;

arena_t *arena_create(void);
void arena_destroy(arena_t *arena);
status_t arena_display_players(arena_t *arena);
status_t arena_display_info(arena_t *arena);
status_t arena_init_memory(arena_t *arena);
int arena_get_value(arena_t *arena, size_t address, size_t size);
void arena_set_value(arena_t *a, process_t *proc, size_t address, int value);
size_t arena_wrap_address(int address);
status_t arena_run(arena_t *arena);
status_t arena_run_cycle(arena_t *arena);
bool arena_check_winner(arena_t *arena);
status_t arena_dump_memory(arena_t *arena);

#endif /* !ARENA_H_ */
