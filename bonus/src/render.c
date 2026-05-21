/*
** EPITECH PROJECT, 2026
** corewar bonus
** File description:
** Ncurses renderer
*/
#include <ncurses.h>
#include "arena/process.h"
#include "bonus.h"

static int get_pair(ssize_t owner)
{
    if (owner < 0)
        return 1;
    return 2 + owner % 6;
}

static bool has_process_at(arena_t *arena, size_t address)
{
    process_t *process = NULL;

    for (size_t i = 0; i < arena->processes->count; i++) {
        process = arena->processes->data[i];
        if (process->alive && process->pc % MEM_SIZE == address)
            return true;
    }
    return false;
}

static void draw_cell(arena_t *arena, size_t address, int y, int x)
{
    int pair = get_pair(arena->editing_ids[address]);
    int attrs = COLOR_PAIR(pair);
    char cell = arena->memory[address] == 0 ? '.' : '#';

    if (has_process_at(arena, address))
        attrs |= A_REVERSE | A_BOLD;
    attron(attrs);
    mvaddch(y, x, cell);
    attroff(attrs);
}

static void draw_grid(arena_t *arena, int top)
{
    int y = 0;
    int x = 0;

    for (size_t i = 0; i < MEM_SIZE; i++) {
        y = top + i / BONUS_GRID_WIDTH;
        x = i % BONUS_GRID_WIDTH;
        draw_cell(arena, i, y, x);
    }
}

static void draw_player(player_t *player, int line)
{
    mvprintw(line, 0, "P%d %-24s size=%d last_live=%zu",
        player->number, player->header.prog_name,
        player->header.prog_size, player->last_live_cycle);
}

static void draw_players(arena_t *arena)
{
    for (size_t i = 0; i < arena->players->count; i++)
        draw_player(arena->players->data[i], 3 + i);
}

static void draw_header(arena_t *arena, bonus_state_t *state)
{
    mvprintw(0, 0, "COREWAR BONUS - ncurses arena");
    mvprintw(1, 0, "cycle=%zu cycle_to_die=%d live_count=%d processes=%zu",
        arena->cycle, arena->cycle_to_die,
        arena->live_count, arena->processes->count);
    mvprintw(2, 0,
        "left: slower | right: faster | q: quit | speed=%d cycles/frame",
        state->cycles_per_frame);
}

status_t bonus_render(arena_t *arena, bonus_state_t *state)
{
    if (!arena || !state)
        return ERROR;
    erase();
    draw_header(arena, state);
    draw_players(arena);
    draw_grid(arena, 4 + arena->players->count);
    refresh();
    return SUCCESS;
}
