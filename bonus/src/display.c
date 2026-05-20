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

bool bonus_should_stop(void)
{
    int input = getch();

    return input == 'q' || input == 'Q';
}

void bonus_wait_frame(void)
{
    napms(30);
}
