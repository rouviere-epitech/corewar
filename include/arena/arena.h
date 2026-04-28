/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** arena
*/

#ifndef ARENA_H_
    #define ARENA_H_
    #include "utils/array.h"
    #include "main.h"
    #define MEM_SIZE (sizeof(byte_t) * 6 * 1024)

typedef struct arena_s {
    int dump_cycle;
    array_t *players;
    array_t *processes;
    byte_t memory[MEM_SIZE];
} arena_t;

arena_t *arena_create(void);
void arena_destroy(arena_t *arena);
status_t arena_display_players(arena_t *arena);
status_t arena_display_info(arena_t *arena);

#endif /* !ARENA_H_ */
