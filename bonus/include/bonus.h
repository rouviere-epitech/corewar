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

    #define BONUS_DEFAULT_CYCLES 5000
    #define BONUS_RENDER_STEP 25
    #define BONUS_GRID_WIDTH 96

status_t bonus_render(arena_t *arena);
status_t bonus_init_display(void);
void bonus_close_display(void);
void bonus_wait_frame(void);
bool bonus_should_stop(void);
bool bonus_has_alive_process(arena_t *arena);
bool bonus_has_single_player_alive(arena_t *arena);
status_t bonus_display_usage(void);

#endif /* !BONUS_H_ */
