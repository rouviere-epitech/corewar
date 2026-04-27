/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** arena
*/

#ifndef ARENA_H_
    #define ARENA_H_
    #include "player.h"

typedef struct arena_s {
    int dump_cycle;
    player_t **player;
    int nb_players;
} arena_t;

arena_t *arena_create(void);
void arena_destroy(arena_t *arena);
player_t *arena_add_player(arena_t *arena, player_t *player);
status_t arena_player_display(arena_t *arena);

#endif /* !ARENA_H_ */
