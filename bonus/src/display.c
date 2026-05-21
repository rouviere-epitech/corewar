/*
** EPITECH PROJECT, 2026
** corewar bonus
** File description:
** Ncurses display lifecycle
*/
#include <ncurses.h>
#include "bonus.h"

static void init_colors(void)
{
    init_pair(1, COLOR_BLACK, COLOR_BLACK);
    init_pair(2, COLOR_RED, COLOR_BLACK);
    init_pair(3, COLOR_GREEN, COLOR_BLACK);
    init_pair(4, COLOR_YELLOW, COLOR_BLACK);
    init_pair(5, COLOR_BLUE, COLOR_BLACK);
    init_pair(6, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(7, COLOR_CYAN, COLOR_BLACK);
}

status_t bonus_init_display(void)
{
    if (initscr() == NULL)
        return ERROR;
    noecho();
    cbreak();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    curs_set(0);
    if (has_colors()) {
        start_color();
        init_colors();
    }
    return SUCCESS;
}

void bonus_close_display(void)
{
    endwin();
}

static void update_speed(bonus_state_t *state, int input)
{
    if (input == KEY_RIGHT && state->cycles_per_frame < BONUS_MAX_SPEED)
        state->cycles_per_frame *= 2;
    if (input == KEY_LEFT && state->cycles_per_frame > BONUS_MIN_SPEED)
        state->cycles_per_frame /= 2;
}

void bonus_handle_input(bonus_state_t *state)
{
    int input = getch();

    if (!state)
        return;
    if (input == 'q' || input == 'Q')
        state->should_stop = true;
    update_speed(state, input);
}

void bonus_wait_frame(void)
{
    napms(35);
}
