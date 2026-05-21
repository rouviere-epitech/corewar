/*
** EPITECH PROJECT, 2026
** corewar bonus
** File description:
** Bonus terminal renderer declarations
*/
#ifndef BONUS_H_
    #define BONUS_H_
    #include <stdbool.h>
    #include "arena/arena.h"

    #define BONUS_GRID_WIDTH 96
    #define BONUS_MIN_SPEED 1
    #define BONUS_MAX_SPEED 256

typedef struct bonus_state_s {
    bool should_stop;
    int cycles_per_frame;
} bonus_state_t;

status_t bonus_render(arena_t *arena, bonus_state_t *state);
status_t bonus_init_display(void);
void bonus_close_display(void);
void bonus_wait_frame(void);
void bonus_handle_input(bonus_state_t *state);
bool bonus_has_alive_process(arena_t *arena);
bool bonus_has_single_player_alive(arena_t *arena);
status_t bonus_display_usage(void);

#endif /* !BONUS_H_ */
