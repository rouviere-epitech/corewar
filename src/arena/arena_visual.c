/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** Ncurses visualizer for the Corewar arena
*/

#include <ncurses.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "arena/arena.h"
#include "arena/process.h"
#include "arena/visual.h"
#include "operation.h"

enum {
    VIS_PAIR_FRAME = 1,
    VIS_PAIR_MUTED,
    VIS_PAIR_TEXT,
    VIS_PAIR_WARN,
    VIS_PAIR_DANGER,
    VIS_PAIR_BUTTON,
    VIS_PAIR_BUTTON_ACTIVE,
    VIS_PAIR_SELECTED,
    VIS_PAIR_PC,
    VIS_PAIR_BAR,
    VIS_PAIR_BAR_BG,
    VIS_PAIR_HOT,
    VIS_PAIR_PLAYER_BASE
};

static int max_int(int left, int right)
{
    return left > right ? left : right;
}

static int min_int(int left, int right)
{
    return left < right ? left : right;
}

static size_t min_size(size_t left, size_t right)
{
    return left < right ? left : right;
}

static void attr_start(visual_state_t *state, int pair, int attrs)
{
    if (state->colors)
        attron(COLOR_PAIR(pair));
    if (attrs)
        attron(attrs);
}

static void attr_stop(visual_state_t *state, int pair, int attrs)
{
    if (attrs)
        attroff(attrs);
    if (state->colors)
        attroff(COLOR_PAIR(pair));
}

static void print_limited(int y, int x, int width, const char *format, ...)
{
    char buffer[512];
    va_list args;

    if (width <= 0 || y < 0 || x < 0 || y >= LINES || x >= COLS)
        return;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    mvaddnstr(y, x, buffer, min_int(width, COLS - x));
}

static void draw_rect(visual_state_t *state, int y, int x, int h, int w)
{
    if (h < 2 || w < 2)
        return;
    attr_start(state, VIS_PAIR_FRAME, A_BOLD);
    mvaddch(y, x, '+');
    mvaddch(y, x + w - 1, '+');
    mvaddch(y + h - 1, x, '+');
    mvaddch(y + h - 1, x + w - 1, '+');
    mvhline(y, x + 1, '-', w - 2);
    mvhline(y + h - 1, x + 1, '-', w - 2);
    mvvline(y + 1, x, '|', h - 2);
    mvvline(y + 1, x + w - 1, '|', h - 2);
    attr_stop(state, VIS_PAIR_FRAME, A_BOLD);
}

static void draw_title(visual_state_t *state, int y, int x, const char *title)
{
    attr_start(state, VIS_PAIR_FRAME, A_BOLD);
    print_limited(y, x + 2, state->cols - x - 4, " %s ", title);
    attr_stop(state, VIS_PAIR_FRAME, A_BOLD);
}

static int player_index(arena_t *arena, int number)
{
    player_t *player = NULL;

    if (!arena || !arena->players)
        return -1;
    for (size_t i = 0; i < arena->players->count; i++) {
        player = arena->players->data[i];
        if (player && player->number == number)
            return (int)i;
    }
    return -1;
}

static int player_pair(arena_t *arena, int number)
{
    int index = player_index(arena, number);

    if (index < 0)
        return VIS_PAIR_MUTED;
    return VIS_PAIR_PLAYER_BASE + (index % VIS_PLAYER_COLORS);
}

static player_t *winner_player(arena_t *arena)
{
    if (!arena || !arena->players || arena->players->count == 0)
        return NULL;
    if (arena->last_live_player)
        return arena->last_live_player;
    return arena->players->data[0];
}

static const char *opcode_name(unsigned char code)
{
    operation_t *op_table = get_op_table();

    if (code == 0)
        return "--";
    for (size_t i = 0; op_table[i].name; i++) {
        if ((unsigned char)op_table[i].code == code)
            return op_table[i].name;
    }
    return "data";
}

static process_t *process_at_pc(arena_t *arena, size_t address)
{
    process_t *process = NULL;

    if (!arena || !arena->processes)
        return NULL;
    for (size_t i = 0; i < arena->processes->count; i++) {
        process = arena->processes->data[i];
        if (process && process->pc % MEM_SIZE == address)
            return process;
    }
    return NULL;
}

static process_t *first_process(arena_t *arena)
{
    if (!arena || !arena->processes || arena->processes->count == 0)
        return NULL;
    return arena->processes->data[0];
}

static int dominant_owner_in_range(arena_t *arena, size_t start, size_t end);

static int memory_data_y(visual_state_t *state)
{
    return state->memory_y + 2;
}

static int visible_memory_lines(visual_state_t *state)
{
    return max_int(0, state->memory_h - 3);
}

static int total_memory_lines(visual_state_t *state)
{
    size_t line_span = 0;

    if (state->compact_memory) {
        line_span = (size_t)max_int(1, state->memory_cells_per_row) *
            max_int(1, (int)state->memory_cell_span);
        return (MEM_SIZE + line_span - 1) / line_span;
    }
    if (state->bytes_per_row <= 0)
        return 1;
    return (MEM_SIZE + state->bytes_per_row - 1) / state->bytes_per_row;
}

static size_t memory_line_span(visual_state_t *state)
{
    if (state->compact_memory)
        return (size_t)max_int(1, state->memory_cells_per_row) *
            max_int(1, (int)state->memory_cell_span);
    return (size_t)max_int(1, state->bytes_per_row);
}

static void clamp_memory_offset(visual_state_t *state)
{
    int visible = visible_memory_lines(state);
    int total = total_memory_lines(state);
    int max_line = max_int(0, total - visible);
    int line = 0;
    size_t line_span = memory_line_span(state);

    if (line_span == 0)
        return;
    line = (int)(state->memory_offset / line_span);
    line = min_int(max_int(line, 0), max_line);
    state->memory_offset = (size_t)line * line_span;
}

static void scroll_memory(visual_state_t *state, int delta)
{
    int visible = visible_memory_lines(state);
    int total = total_memory_lines(state);
    int max_line = max_int(0, total - visible);
    int line = 0;
    size_t line_span = memory_line_span(state);

    if (line_span == 0)
        return;
    line = (int)(state->memory_offset / line_span);
    line = min_int(max_int(line + delta, 0), max_line);
    state->memory_offset = (size_t)line * line_span;
}

static void follow_first_pc(arena_t *arena, visual_state_t *state)
{
    process_t *process = first_process(arena);
    int visible = visible_memory_lines(state);
    int line = 0;
    int target = 0;
    size_t line_span = memory_line_span(state);

    if (!state->follow_pc || !process || line_span == 0)
        return;
    line = (int)(process->pc / line_span);
    target = max_int(0, line - visible / 2);
    state->memory_offset = (size_t)target * line_span;
    clamp_memory_offset(state);
}

static void layout_screen(visual_state_t *state)
{
    int visible = 0;
    size_t cells = 0;

    getmaxyx(stdscr, state->rows, state->cols);
    state->minimap_y = 0;
    state->minimap_x = 0;
    state->minimap_h = 0;
    state->minimap_w = 0;
    state->memory_y = 5;
    state->memory_x = 1;
    state->panel_w = (!state->compact_memory && state->cols >= 140) ? 34 : 0;
    state->memory_w = state->cols - 2;
    if (state->panel_w > 0)
        state->memory_w = state->cols - state->panel_w - 3;
    if (state->memory_w < 42 || state->compact_memory) {
        state->panel_w = 0;
        state->memory_w = state->cols - 2;
    }
    state->memory_h = state->rows - state->memory_y - 2;
    state->panel_x = state->panel_w ? state->memory_x + state->memory_w + 1 : 0;
    state->bytes_per_row = (state->memory_w - 10) / 3;
    state->bytes_per_row = min_int(max_int(state->bytes_per_row, 8), MEM_SIZE);
    state->memory_cells_per_row = max_int(1, state->memory_w - 2);
    state->memory_cell_span = 1;
    if (state->compact_memory) {
        visible = max_int(1, visible_memory_lines(state));
        cells = (size_t)state->memory_cells_per_row * (size_t)visible;
        if (cells > 0)
            state->memory_cell_span = (MEM_SIZE + cells - 1) / cells;
    }
    clamp_memory_offset(state);
}

static const char *button_label(visual_state_t *state, visual_action_t action)
{
    switch (action) {
        case VIS_ACTION_PAUSE:
            return state->paused ? "Run" : "Pause";
        case VIS_ACTION_STEP:
            return "Step";
        case VIS_ACTION_SLOWER:
            return "Slow";
        case VIS_ACTION_FASTER:
            return "Fast";
        case VIS_ACTION_FOLLOW:
            return state->follow_pc ? "Follow:on" : "Follow:off";
        case VIS_ACTION_VIEW:
            return state->compact_memory ? "Hex" : "Map";
        case VIS_ACTION_PAGE_UP:
            return "Mem-";
        case VIS_ACTION_PAGE_DOWN:
            return "Mem+";
        case VIS_ACTION_QUIT:
            return "Quit";
    }
    return "";
}

static void add_button(visual_state_t *state, int *x, visual_action_t action)
{
    const char *label = button_label(state, action);
    int width = (int)strlen(label) + 4;

    if (state->button_count >= VIS_BUTTON_MAX || *x + width >= state->cols)
        return;
    state->buttons[state->button_count] =
        (visual_button_t){3, *x, width, action};
    state->button_count++;
    *x += width + 1;
}

static void draw_button(visual_state_t *state, visual_button_t *button)
{
    const char *label = button_label(state, button->action);
    int active = VIS_PAIR_BUTTON;
    int attrs = A_BOLD;

    if ((button->action == VIS_ACTION_PAUSE && state->paused) ||
        (button->action == VIS_ACTION_FOLLOW && state->follow_pc) ||
        (button->action == VIS_ACTION_VIEW && state->compact_memory))
        active = VIS_PAIR_BUTTON_ACTIVE;
    if (button->action == VIS_ACTION_QUIT)
        active = VIS_PAIR_DANGER;
    attr_start(state, active, attrs);
    print_limited(button->y, button->x, button->width, "[ %s ]", label);
    attr_stop(state, active, attrs);
}

static void draw_buttons(visual_state_t *state)
{
    int x = 2;

    state->button_count = 0;
    add_button(state, &x, VIS_ACTION_PAUSE);
    add_button(state, &x, VIS_ACTION_STEP);
    add_button(state, &x, VIS_ACTION_SLOWER);
    add_button(state, &x, VIS_ACTION_FASTER);
    add_button(state, &x, VIS_ACTION_FOLLOW);
    add_button(state, &x, VIS_ACTION_VIEW);
    add_button(state, &x, VIS_ACTION_QUIT);
    if (!state->compact_memory) {
        add_button(state, &x, VIS_ACTION_PAGE_UP);
        add_button(state, &x, VIS_ACTION_PAGE_DOWN);
    }
    for (int i = 0; i < state->button_count; i++)
        draw_button(state, &state->buttons[i]);
}

static size_t count_player_processes(arena_t *arena, player_t *player)
{
    process_t *process = NULL;
    size_t count = 0;

    if (!arena || !arena->processes || !player)
        return 0;
    for (size_t i = 0; i < arena->processes->count; i++) {
        process = arena->processes->data[i];
        if (process && process->owner == player)
            count++;
    }
    return count;
}

static void draw_bar_segment(visual_state_t *state, int y, int x, bool full)
{
    int pair = full ? VIS_PAIR_BAR : VIS_PAIR_BAR_BG;
    int attrs = full ? A_BOLD : 0;
    char value = '.';

    if (full)
        value = '#';
    attr_start(state, pair, attrs);
    mvaddch(y, x, value);
    attr_stop(state, pair, attrs);
}

static void draw_horizontal_bar(visual_state_t *state, int y, int x,
    int width, int filled)
{
    if (width <= 0)
        return;
    filled = min_int(max_int(filled, 0), width);
    for (int i = 0; i < width; i++)
        draw_bar_segment(state, y, x + i, i < filled);
}

static void draw_cycle_bar(arena_t *arena, visual_state_t *state)
{
    int width = min_int(28, state->cols - 20);
    int elapsed = (int)(arena->cycle - arena->last_check_cycle);
    int filled = width;

    if (width <= 8)
        return;
    if (arena->cycle_to_die > 0)
        filled = elapsed * width / arena->cycle_to_die;
    attr_start(state, VIS_PAIR_MUTED, 0);
    print_limited(2, 2, 12, "cycle gate");
    attr_stop(state, VIS_PAIR_MUTED, 0);
    draw_horizontal_bar(state, 2, 14, width, filled);
    attr_start(state, VIS_PAIR_MUTED, 0);
    print_limited(2, 16 + width, state->cols - width - 18,
        "%d/%d", elapsed, arena->cycle_to_die);
    attr_stop(state, VIS_PAIR_MUTED, 0);
}

static void draw_header_status(arena_t *arena, visual_state_t *state)
{
    player_t *winner = winner_player(arena);

    attr_start(state, VIS_PAIR_FRAME, A_BOLD);
    print_limited(0, 2, state->cols - 4,
        "COREWAR VISU-CRT  cycle:%zu  die:%d  live:%d  proc:%zu  speed:%dc/s",
        arena->cycle, arena->cycle_to_die, arena->live_count,
        arena->processes ? arena->processes->count : 0, state->speed_cps);
    attr_stop(state, VIS_PAIR_FRAME, A_BOLD);
    draw_cycle_bar(arena, state);
    if (state->finished && winner) {
        attr_start(state, player_pair(arena, winner->number), A_BOLD);
        print_limited(1, 2, state->cols - 4,
            "WINNER #%d %s - press q or click Quit",
            winner->number, winner->header.prog_name);
        attr_stop(state, player_pair(arena, winner->number), A_BOLD);
        return;
    }
    if (state->dump_reached) {
        attr_start(state, VIS_PAIR_WARN, A_BOLD);
        print_limited(1, 2, state->cols - 4,
            "DUMP cycle reached at %zu - press q or click Quit", arena->cycle);
        attr_stop(state, VIS_PAIR_WARN, A_BOLD);
        return;
    }
    attr_start(state, state->paused ? VIS_PAIR_WARN : VIS_PAIR_TEXT, A_BOLD);
    print_limited(1, 2, state->cols - 4,
        "%s  space pause | n step | +/- speed | arrows/page | f follow | q",
        state->paused ? "PAUSED" : "RUNNING");
    attr_stop(state, state->paused ? VIS_PAIR_WARN : VIS_PAIR_TEXT, A_BOLD);
}

static void draw_too_small(visual_state_t *state)
{
    erase();
    attr_start(state, VIS_PAIR_WARN, A_BOLD);
    print_limited(state->rows / 2 - 1, 2, state->cols - 4,
        "Terminal too small for the Corewar visualizer.");
    print_limited(state->rows / 2, 2, state->cols - 4,
        "Need at least %dx%d, current size is %dx%d.",
        VIS_MIN_WIDTH, VIS_MIN_HEIGHT, state->cols, state->rows);
    print_limited(state->rows / 2 + 1, 2, state->cols - 4,
        "Resize the terminal, or press q to quit.");
    attr_stop(state, VIS_PAIR_WARN, A_BOLD);
    refresh();
}

static bool byte_is_hot(arena_t *arena, size_t address)
{
    size_t write_cycle = arena->write_cycles[address];

    if (write_cycle == 0 || arena->cycle < write_cycle)
        return false;
    return arena->cycle - write_cycle <= VIS_WRITE_HEAT;
}

static void draw_memory_byte(arena_t *arena, visual_state_t *state,
    size_t address, int y, int x)
{
    process_t *process = process_at_pc(arena, address);
    int owner = (int)arena->editing_ids[address];
    int pair = owner > 0 ? player_pair(arena, owner) : VIS_PAIR_MUTED;
    int attrs = 0;
    bool selected = state->has_selection && state->selected_addr == address;

    if (selected) {
        pair = VIS_PAIR_SELECTED;
        attrs = A_BOLD;
    }
    if (!selected && process) {
        pair = VIS_PAIR_PC;
        attrs = A_BOLD;
    }
    if (!selected && !process && byte_is_hot(arena, address)) {
        pair = owner > 0 ? pair : VIS_PAIR_HOT;
        attrs = A_BOLD | A_REVERSE;
    }
    attr_start(state, pair, attrs);
    print_limited(y, x, 2, "%02X", (unsigned char)arena->memory[address]);
    attr_stop(state, pair, attrs);
}

static void draw_memory_header(visual_state_t *state)
{
    int y = state->memory_y + 1;
    int x = state->memory_x + 8;

    mvhline(y, state->memory_x + 1, ' ', state->memory_w - 2);
    attr_start(state, VIS_PAIR_MUTED, A_BOLD);
    print_limited(y, state->memory_x + 1, 6, "ADDR");
    for (int i = 0; i < state->bytes_per_row; i++) {
        if (x + i * 3 + 1 >= state->memory_x + state->memory_w - 2)
            break;
        print_limited(y, x + i * 3, 2, "%02X", i);
    }
    attr_stop(state, VIS_PAIR_MUTED, A_BOLD);
}

static void draw_memory_line(arena_t *arena, visual_state_t *state, int row)
{
    size_t address = state->memory_offset +
        (size_t)row * (size_t)state->bytes_per_row;
    int y = memory_data_y(state) + row;
    int x = state->memory_x + 8;

    mvhline(y, state->memory_x + 1, ' ', state->memory_w - 2);
    if (address >= MEM_SIZE)
        return;
    attr_start(state, VIS_PAIR_MUTED, 0);
    print_limited(y, state->memory_x + 1, 6, "%04zX", address);
    attr_stop(state, VIS_PAIR_MUTED, 0);
    for (int i = 0; i < state->bytes_per_row; i++) {
        if (address + (size_t)i >= MEM_SIZE)
            break;
        if (x + i * 3 + 1 >= state->memory_x + state->memory_w - 1)
            break;
        draw_memory_byte(arena, state, address + (size_t)i, y, x + i * 3);
    }
}

static process_t *process_in_range(arena_t *arena, size_t start, size_t end)
{
    process_t *process = NULL;
    size_t pc = 0;

    if (!arena || !arena->processes)
        return NULL;
    end = min_size(end, MEM_SIZE);
    for (size_t i = 0; i < arena->processes->count; i++) {
        process = arena->processes->data[i];
        if (!process)
            continue;
        pc = process->pc % MEM_SIZE;
        if (pc >= start && pc < end)
            return process;
    }
    return NULL;
}

static bool range_is_hot(arena_t *arena, size_t start, size_t end)
{
    end = min_size(end, MEM_SIZE);
    for (size_t i = start; i < end; i++) {
        if (byte_is_hot(arena, i))
            return true;
    }
    return false;
}

static bool selection_in_range(visual_state_t *state, size_t start, size_t end)
{
    return state->has_selection &&
        state->selected_addr >= start && state->selected_addr < end;
}

static void draw_compact_memory_cell(arena_t *arena, visual_state_t *state,
    size_t start, size_t end, int y, int x)
{
    process_t *process = process_in_range(arena, start, end);
    int owner = dominant_owner_in_range(arena, start, end);
    int pair = owner > 0 ? player_pair(arena, owner) : VIS_PAIR_MUTED;
    int attrs = 0;
    char value = owner > 0 ? '#' : '.';
    bool hot = range_is_hot(arena, start, end);
    bool selected = selection_in_range(state, start, end);

    if (hot) {
        value = '*';
        attrs = A_BOLD | A_REVERSE;
        if (owner <= 0)
            pair = VIS_PAIR_HOT;
    }
    if (process) {
        value = '@';
        pair = VIS_PAIR_PC;
        attrs = A_BOLD;
    }
    if (selected) {
        value = 'X';
        pair = VIS_PAIR_SELECTED;
        attrs = A_BOLD;
    }
    attr_start(state, pair, attrs);
    mvaddch(y, x, value);
    attr_stop(state, pair, attrs);
}

static void draw_compact_memory_header(arena_t *arena, visual_state_t *state)
{
    int y = state->memory_y + 1;
    int info_x = state->memory_x + state->memory_w - 31;
    unsigned char value = 0;

    mvhline(y, state->memory_x + 1, ' ', state->memory_w - 2);
    attr_start(state, VIS_PAIR_MUTED, A_BOLD);
    print_limited(y, state->memory_x + 1, state->memory_w - 2,
        "FULL ARENA  cell:%zub  m:hex  click:select",
        state->memory_cell_span);
    if (state->has_selection && state->memory_w > 64) {
        value = (unsigned char)arena->memory[state->selected_addr];
        print_limited(y, info_x, 29, "sel:%04zX %02X %-5s",
            state->selected_addr, value, opcode_name(value));
    }
    attr_stop(state, VIS_PAIR_MUTED, A_BOLD);
}

static void draw_compact_memory(arena_t *arena, visual_state_t *state)
{
    int visible = visible_memory_lines(state);
    int y = memory_data_y(state);
    int x = state->memory_x + 1;
    size_t cell = 0;
    size_t start = 0;
    size_t end = 0;

    draw_compact_memory_header(arena, state);
    for (int row = 0; row < visible; row++) {
        mvhline(y + row, state->memory_x + 1, ' ', state->memory_w - 2);
        for (int col = 0; col < state->memory_cells_per_row; col++) {
            cell = (size_t)row * (size_t)state->memory_cells_per_row +
                (size_t)col;
            start = state->memory_offset + cell * state->memory_cell_span;
            end = start + state->memory_cell_span;
            if (start >= MEM_SIZE)
                break;
            draw_compact_memory_cell(arena, state, start, end,
                y + row, x + col);
        }
    }
}

static void draw_memory_scrollbar(visual_state_t *state)
{
    int top = memory_data_y(state);
    int height = visible_memory_lines(state);
    int total = total_memory_lines(state);
    int visible = visible_memory_lines(state);
    int line = 0;
    int thumb_h = 1;
    int thumb_y = top;
    int x = state->memory_x + state->memory_w - 2;

    if (height <= 0 || state->bytes_per_row <= 0)
        return;
    line = (int)(state->memory_offset / (size_t)state->bytes_per_row);
    if (total > 0)
        thumb_h = max_int(1, visible * height / total);
    if (total > visible)
        thumb_y = top + line * (height - thumb_h) / (total - visible);
    attr_start(state, VIS_PAIR_MUTED, 0);
    mvvline(top, x, '.', height);
    attr_stop(state, VIS_PAIR_MUTED, 0);
    attr_start(state, VIS_PAIR_BAR, A_BOLD);
    mvvline(thumb_y, x, '#', thumb_h);
    attr_stop(state, VIS_PAIR_BAR, A_BOLD);
}

static void draw_memory(arena_t *arena, visual_state_t *state)
{
    int visible = visible_memory_lines(state);

    draw_rect(state, state->memory_y, state->memory_x,
        state->memory_h, state->memory_w);
    draw_title(state, state->memory_y, state->memory_x,
        state->compact_memory ? "ARENA MAP" : "MEMORY");
    if (state->compact_memory) {
        draw_compact_memory(arena, state);
        return;
    }
    draw_memory_header(state);
    for (int row = 0; row < visible; row++)
        draw_memory_line(arena, state, row);
    draw_memory_scrollbar(state);
}

static void draw_player_line(arena_t *arena, visual_state_t *state,
    player_t *player, int y)
{
    int pair = player_pair(arena, player->number);
    size_t process_count = count_player_processes(arena, player);
    size_t live_age = arena->cycle - player->last_live_cycle;
    int live_attrs = player->last_live_cycle ? A_BOLD : 0;

    attr_start(state, pair, A_BOLD);
    print_limited(y, state->panel_x + 2, state->panel_w - 4,
        "#%d %s", player->number, player->header.prog_name);
    attr_stop(state, pair, A_BOLD);
    attr_start(state, player->last_live_cycle ? pair : VIS_PAIR_MUTED,
        live_attrs);
    print_limited(y + 1, state->panel_x + 4, state->panel_w - 6,
        "proc:%zu size:%d live:%zu", process_count,
        player->header.prog_size, live_age);
    attr_stop(state, player->last_live_cycle ? pair : VIS_PAIR_MUTED,
        live_attrs);
}

static int draw_players(arena_t *arena, visual_state_t *state, int y, int max_y)
{
    player_t *player = NULL;

    attr_start(state, VIS_PAIR_TEXT, A_BOLD);
    print_limited(y, state->panel_x + 2, state->panel_w - 4, "PLAYERS");
    attr_stop(state, VIS_PAIR_TEXT, A_BOLD);
    y += 2;
    if (!arena->players)
        return y;
    for (size_t i = 0; i < arena->players->count && y + 1 < max_y; i++) {
        player = arena->players->data[i];
        if (!player)
            continue;
        draw_player_line(arena, state, player, y);
        y += 3;
    }
    return y;
}

static void draw_selected_info(arena_t *arena, visual_state_t *state,
    int y, int max_y)
{
    int owner = 0;
    int pair = VIS_PAIR_MUTED;
    size_t write_cycle = 0;
    size_t write_age = 0;
    unsigned char value = 0;

    if (y + 4 >= max_y || !state->has_selection)
        return;
    owner = (int)arena->editing_ids[state->selected_addr];
    if (owner > 0)
        pair = player_pair(arena, owner);
    write_cycle = arena->write_cycles[state->selected_addr];
    if (arena->cycle >= write_cycle)
        write_age = arena->cycle - write_cycle;
    value = (unsigned char)arena->memory[state->selected_addr];
    attr_start(state, VIS_PAIR_TEXT, A_BOLD);
    print_limited(y, state->panel_x + 2, state->panel_w - 4, "SELECTED");
    attr_stop(state, VIS_PAIR_TEXT, A_BOLD);
    attr_start(state, pair, 0);
    print_limited(y + 1, state->panel_x + 4, state->panel_w - 6,
        "addr:0x%04zX  value:%02X", state->selected_addr, value);
    print_limited(y + 2, state->panel_x + 4, state->panel_w - 6,
        "owner:#%d  op:%s", owner, opcode_name(value));
    print_limited(y + 3, state->panel_x + 4, state->panel_w - 6,
        "write age:%zu", write_age);
    attr_stop(state, pair, 0);
}

static int dominant_owner_in_range(arena_t *arena, size_t start, size_t end)
{
    int owners[VIS_PLAYER_COLORS];
    int counts[VIS_PLAYER_COLORS] = {0};
    int best = -1;
    int owner = 0;
    int index = 0;
    int slot = 0;

    for (int i = 0; i < VIS_PLAYER_COLORS; i++)
        owners[i] = -1;
    for (size_t i = start; i < end && i < MEM_SIZE; i++) {
        owner = (int)arena->editing_ids[i];
        index = player_index(arena, owner);
        slot = index >= 0 ? index % VIS_PLAYER_COLORS : -1;
        if (slot < 0)
            continue;
        owners[slot] = owner;
        counts[slot]++;
        if (best < 0 || counts[slot] > counts[best])
            best = slot;
    }
    return best < 0 ? -1 : owners[best];
}

static bool range_hits_view(visual_state_t *state, size_t start, size_t end)
{
    size_t view_start = state->memory_offset;
    size_t view_size = (size_t)visible_memory_lines(state) *
        (size_t)state->bytes_per_row;
    size_t view_end = view_start + view_size;

    return start < view_end && end > view_start;
}

static void draw_minimap_cell(arena_t *arena, visual_state_t *state,
    int cell, int y, int x)
{
    int total = max_int(1, state->minimap_w * state->minimap_h);
    size_t start = (size_t)cell * MEM_SIZE / (size_t)total;
    size_t end = (size_t)(cell + 1) * MEM_SIZE / (size_t)total;
    int owner = 0;
    int pair = VIS_PAIR_MUTED;
    int attrs = 0;
    char value = '.';

    if (end <= start)
        end = start + 1;
    owner = dominant_owner_in_range(arena, start, end);
    pair = owner > 0 ? player_pair(arena, owner) : VIS_PAIR_MUTED;
    attrs = range_hits_view(state, start, end) ? A_REVERSE : 0;
    if (owner > 0)
        value = '#';
    attr_start(state, pair, attrs);
    mvaddch(y, x, value);
    attr_stop(state, pair, attrs);
}

static int draw_minimap(arena_t *arena, visual_state_t *state, int y, int max_y)
{
    int available = max_y - y - 1;

    if (available < 3)
        return y;
    state->minimap_h = min_int(VIS_MINIMAP_HEIGHT, available - 1);
    state->minimap_w = state->panel_w - 4;
    state->minimap_y = y + 1;
    state->minimap_x = state->panel_x + 2;
    attr_start(state, VIS_PAIR_TEXT, A_BOLD);
    print_limited(y, state->panel_x + 2, state->panel_w - 4, "MEM MAP");
    attr_stop(state, VIS_PAIR_TEXT, A_BOLD);
    for (int row = 0; row < state->minimap_h; row++) {
        for (int col = 0; col < state->minimap_w; col++) {
            draw_minimap_cell(arena, state,
                row * state->minimap_w + col,
                state->minimap_y + row, state->minimap_x + col);
        }
    }
    return y + state->minimap_h + 2;
}

static void draw_process_line(arena_t *arena, visual_state_t *state,
    process_t *process, int y)
{
    int pair = process && process->owner ?
        player_pair(arena, process->owner->number) : VIS_PAIR_MUTED;
    unsigned char opcode = 0;

    if (!process)
        return;
    opcode = (unsigned char)arena->memory[process->pc % MEM_SIZE];
    attr_start(state, pair, 0);
    print_limited(y, state->panel_x + 2, state->panel_w - 4,
        "p%-3zu pc:%04zu %-5s w:%d %c",
        process->id, process->pc, opcode_name(opcode), process->cycles_to_wait,
        process->carry ? 'C' : '-');
    attr_stop(state, pair, 0);
}

static void draw_processes(arena_t *arena, visual_state_t *state,
    int y, int max_y)
{
    process_t *process = NULL;

    if (y + 2 >= max_y)
        return;
    attr_start(state, VIS_PAIR_TEXT, A_BOLD);
    print_limited(y, state->panel_x + 2, state->panel_w - 4, "PROCESSES");
    attr_stop(state, VIS_PAIR_TEXT, A_BOLD);
    y += 2;
    if (!arena->processes)
        return;
    for (size_t i = 0; i < arena->processes->count && y < max_y; i++) {
        process = arena->processes->data[i];
        draw_process_line(arena, state, process, y);
        y++;
    }
}

static void draw_panel(arena_t *arena, visual_state_t *state)
{
    int y = state->memory_y + 1;
    int max_y = state->memory_y + state->memory_h - 1;

    if (state->panel_w <= 0)
        return;
    draw_rect(state, state->memory_y, state->panel_x,
        state->memory_h, state->panel_w);
    draw_title(state, state->memory_y, state->panel_x, "DASHBOARD");
    y = draw_players(arena, state, y, max_y);
    y++;
    y = draw_minimap(arena, state, y, max_y);
    draw_selected_info(arena, state, y, max_y);
    y += state->has_selection ? 5 : 1;
    draw_processes(arena, state, y, max_y);
}

static void draw_footer(visual_state_t *state)
{
    attr_start(state, VIS_PAIR_MUTED, 0);
    mvhline(state->rows - 1, 0, ' ', state->cols);
    print_limited(state->rows - 1, 2, state->cols - 4,
        "+/- speed 1..5000 | m map/hex | mouse arena | wheel/page scroll");
    attr_stop(state, VIS_PAIR_MUTED, 0);
}

static void draw_screen(arena_t *arena, visual_state_t *state)
{
    layout_screen(state);
    if (state->rows < VIS_MIN_HEIGHT || state->cols < VIS_MIN_WIDTH) {
        draw_too_small(state);
        return;
    }
    follow_first_pc(arena, state);
    erase();
    draw_header_status(arena, state);
    draw_buttons(state);
    draw_memory(arena, state);
    draw_panel(arena, state);
    draw_footer(state);
    refresh();
}

static void run_button_action(visual_state_t *state, visual_action_t action)
{
    int page = max_int(1, visible_memory_lines(state) - 1);

    switch (action) {
        case VIS_ACTION_PAUSE:
            if (!state->finished && !state->dump_reached)
                state->paused = !state->paused;
            break;
        case VIS_ACTION_STEP:
            if (!state->finished && !state->dump_reached) {
                state->paused = true;
                state->step_once = true;
            }
            break;
        case VIS_ACTION_SLOWER:
            state->speed_cps = max_int(VIS_MIN_SPEED, state->speed_cps / 2);
            break;
        case VIS_ACTION_FASTER:
            state->speed_cps = min_int(VIS_MAX_SPEED, state->speed_cps * 2);
            break;
        case VIS_ACTION_FOLLOW:
            state->follow_pc = !state->follow_pc;
            break;
        case VIS_ACTION_VIEW:
            state->compact_memory = !state->compact_memory;
            state->memory_offset = 0;
            break;
        case VIS_ACTION_PAGE_UP:
            state->follow_pc = false;
            scroll_memory(state, -page);
            break;
        case VIS_ACTION_PAGE_DOWN:
            state->follow_pc = false;
            scroll_memory(state, page);
            break;
        case VIS_ACTION_QUIT:
            state->quit = true;
            break;
    }
}

static bool mouse_hits_button(visual_state_t *state, MEVENT *event)
{
    visual_button_t *button = NULL;

    for (int i = 0; i < state->button_count; i++) {
        button = &state->buttons[i];
        if (event->y == button->y && event->x >= button->x
            && event->x < button->x + button->width) {
            run_button_action(state, button->action);
            return true;
        }
    }
    return false;
}

static bool mouse_hits_minimap(visual_state_t *state, MEVENT *event)
{
    int row = event->y - state->minimap_y;
    int col = event->x - state->minimap_x;
    int total = state->minimap_w * state->minimap_h;
    int cell = 0;
    size_t address = 0;

    if (state->minimap_w <= 0 || state->minimap_h <= 0)
        return false;
    if (row < 0 || row >= state->minimap_h ||
        col < 0 || col >= state->minimap_w)
        return false;
    cell = row * state->minimap_w + col;
    address = (size_t)cell * MEM_SIZE / (size_t)max_int(1, total);
    state->memory_offset = address;
    clamp_memory_offset(state);
    state->selected_addr = address;
    state->has_selection = true;
    state->follow_pc = false;
    return true;
}

static bool mouse_hits_memory(visual_state_t *state, MEVENT *event)
{
    int row = event->y - memory_data_y(state);
    int cell = event->x - (state->memory_x + 8);
    size_t address = 0;

    if (state->compact_memory) {
        cell = event->x - (state->memory_x + 1);
        if (row < 0 || row >= visible_memory_lines(state) ||
            cell < 0 || cell >= state->memory_cells_per_row)
            return false;
        address = state->memory_offset +
            ((size_t)row * (size_t)state->memory_cells_per_row +
            (size_t)cell) * state->memory_cell_span;
        if (address >= MEM_SIZE)
            return false;
        state->selected_addr = address;
        state->has_selection = true;
        return true;
    }
    if (row < 0 || row >= visible_memory_lines(state) ||
        cell < 0 || cell % 3 > 1)
        return false;
    cell /= 3;
    if (cell < 0 || cell >= state->bytes_per_row)
        return false;
    address = state->memory_offset +
        (size_t)row * (size_t)state->bytes_per_row + (size_t)cell;
    if (address >= MEM_SIZE)
        return false;
    state->selected_addr = address;
    state->has_selection = true;
    return true;
}

static void handle_mouse(visual_state_t *state)
{
    MEVENT event;

    if (getmouse(&event) != OK)
        return;
#ifdef BUTTON4_PRESSED
    if (event.bstate & BUTTON4_PRESSED) {
        state->follow_pc = false;
        scroll_memory(state, -3);
        return;
    }
#endif
#ifdef BUTTON5_PRESSED
    if (event.bstate & BUTTON5_PRESSED) {
        state->follow_pc = false;
        scroll_memory(state, 3);
        return;
    }
#endif
    if (!(event.bstate & BUTTON1_CLICKED) &&
        !(event.bstate & BUTTON1_PRESSED) &&
        !(event.bstate & BUTTON1_RELEASED))
        return;
    if (mouse_hits_button(state, &event))
        return;
    if (mouse_hits_minimap(state, &event))
        return;
    if (mouse_hits_memory(state, &event))
        state->follow_pc = false;
}

static void handle_key(visual_state_t *state, int key)
{
    int page = max_int(1, visible_memory_lines(state) - 1);

    if (key == ERR)
        return;
    if (key == KEY_MOUSE) {
        handle_mouse(state);
        return;
    }
    if (key == 'q' || key == 'Q' || key == 27) {
        state->quit = true;
        return;
    }
    if (key == ' ' || key == 'p' || key == 'P')
        run_button_action(state, VIS_ACTION_PAUSE);
    if (key == 'n' || key == 'N')
        run_button_action(state, VIS_ACTION_STEP);
    if (key == '+' || key == '=')
        run_button_action(state, VIS_ACTION_FASTER);
    if (key == '-' || key == '_')
        run_button_action(state, VIS_ACTION_SLOWER);
    if (key == 'f' || key == 'F')
        run_button_action(state, VIS_ACTION_FOLLOW);
    if (key == 'm' || key == 'M')
        run_button_action(state, VIS_ACTION_VIEW);
    if (key == KEY_UP) {
        state->follow_pc = false;
        scroll_memory(state, -1);
    }
    if (key == KEY_DOWN) {
        state->follow_pc = false;
        scroll_memory(state, 1);
    }
    if (key == KEY_PPAGE || key == KEY_LEFT) {
        state->follow_pc = false;
        scroll_memory(state, -page);
    }
    if (key == KEY_NPAGE || key == KEY_RIGHT) {
        state->follow_pc = false;
        scroll_memory(state, page);
    }
}

static int input_delay(visual_state_t *state)
{
    int delay = 0;

    if (state->paused || state->finished || state->dump_reached)
        return -1;
    if (state->speed_cps >= 1000 / VIS_FRAME_DELAY)
        return VIS_FRAME_DELAY;
    delay = 1000 / max_int(1, state->speed_cps);
    return max_int(1, delay);
}

static int cycles_per_frame(visual_state_t *state)
{
    int cycles = 0;

    if (state->step_once)
        return 1;
    if (state->speed_cps < 1000 / VIS_FRAME_DELAY)
        return 1;
    cycles = state->speed_cps * VIS_FRAME_DELAY / 1000;
    return max_int(1, cycles);
}

static bool should_run_cycle(arena_t *arena, visual_state_t *state)
{
    if (state->finished || state->dump_reached)
        return false;
    if (arena->dump_cycle != -1 && arena->cycle == (size_t)arena->dump_cycle) {
        state->dump_reached = true;
        state->paused = true;
        return false;
    }
    if (state->step_once)
        return true;
    return !state->paused;
}

static status_t tick_arena(arena_t *arena, visual_state_t *state)
{
    int cycles = cycles_per_frame(state);

    for (int i = 0; i < cycles; i++) {
        if (!should_run_cycle(arena, state))
            return SUCCESS;
        state->step_once = false;
        if (arena_run_cycle(arena) == ERROR)
            return ERROR;
        if (arena_check_winner(arena)) {
            state->finished = true;
            state->paused = true;
            return SUCCESS;
        }
    }
    return SUCCESS;
}

static void setup_colors(visual_state_t *state)
{
    state->colors = has_colors();
    if (!state->colors)
        return;
    start_color();
    use_default_colors();
    init_pair(VIS_PAIR_FRAME, COLOR_GREEN, -1);
    init_pair(VIS_PAIR_MUTED, COLOR_CYAN, -1);
    init_pair(VIS_PAIR_TEXT, COLOR_WHITE, -1);
    init_pair(VIS_PAIR_WARN, COLOR_YELLOW, -1);
    init_pair(VIS_PAIR_DANGER, COLOR_RED, -1);
    init_pair(VIS_PAIR_BUTTON, COLOR_BLACK, COLOR_CYAN);
    init_pair(VIS_PAIR_BUTTON_ACTIVE, COLOR_BLACK, COLOR_GREEN);
    init_pair(VIS_PAIR_SELECTED, COLOR_BLACK, COLOR_YELLOW);
    init_pair(VIS_PAIR_PC, COLOR_BLACK, COLOR_WHITE);
    init_pair(VIS_PAIR_BAR, COLOR_GREEN, -1);
    init_pair(VIS_PAIR_BAR_BG, COLOR_BLUE, -1);
    init_pair(VIS_PAIR_HOT, COLOR_BLACK, COLOR_YELLOW);
    init_pair(VIS_PAIR_PLAYER_BASE + 0, COLOR_RED, -1);
    init_pair(VIS_PAIR_PLAYER_BASE + 1, COLOR_GREEN, -1);
    init_pair(VIS_PAIR_PLAYER_BASE + 2, COLOR_YELLOW, -1);
    init_pair(VIS_PAIR_PLAYER_BASE + 3, COLOR_BLUE, -1);
    init_pair(VIS_PAIR_PLAYER_BASE + 4, COLOR_MAGENTA, -1);
    init_pair(VIS_PAIR_PLAYER_BASE + 5, COLOR_CYAN, -1);
}

static status_t setup_screen(visual_state_t *state)
{
    if (!initscr())
        return ERROR;
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    mousemask(ALL_MOUSE_EVENTS, NULL);
    setup_colors(state);
    return SUCCESS;
}

static visual_state_t visual_state_create(void)
{
    visual_state_t state;

    memset(&state, 0, sizeof(state));
    state.speed_cps = VIS_DEFAULT_SPEED;
    state.follow_pc = true;
    state.compact_memory = true;
    state.selected_addr = 0;
    return state;
}

status_t arena_run_visual(arena_t *arena)
{
    visual_state_t state = visual_state_create();
    status_t status = SUCCESS;
    int key = ERR;

    if (!arena)
        return ERROR;
    if (setup_screen(&state) == ERROR)
        return ERROR;
    while (!state.quit) {
        draw_screen(arena, &state);
        timeout(input_delay(&state));
        key = getch();
        handle_key(&state, key);
        if (tick_arena(arena, &state) == ERROR) {
            status = ERROR;
            break;
        }
    }
    endwin();
    return status;
}
