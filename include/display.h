/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** display
*/

#ifndef DISPLAY_H_
    #define DISPLAY_H_
    #include "main.h"
    #include "arena/player.h"
    #include "arena/arena.h"

status_t display_too_few_arguments(void);
status_t display_usage(void);
status_t display_player_info(player_t *player);
status_t display_player(arena_t *arena);
status_t display_arena_info(arena_t *arena);

#endif /* !DISPLAY_H_ */
