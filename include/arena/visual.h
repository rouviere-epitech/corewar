/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** Ncurses visualizer structures
*/

#ifndef ARENA_VISUAL_H_
    #define ARENA_VISUAL_H_
    #include <stdbool.h>
    #include <stddef.h>

enum {
    VIS_MIN_WIDTH = 76,
    VIS_MIN_HEIGHT = 20,
    VIS_BUTTON_MAX = 9,
    VIS_DEFAULT_SPEED = 25,
    VIS_MIN_SPEED = 1,
    VIS_MAX_SPEED = 5000,
    VIS_FRAME_DELAY = 20,
    VIS_PLAYER_COLORS = 6,
    VIS_MINIMAP_HEIGHT = 6,
    VIS_WRITE_HEAT = 32
};

typedef enum visual_action_e {
    VIS_ACTION_PAUSE,
    VIS_ACTION_STEP,
    VIS_ACTION_SLOWER,
    VIS_ACTION_FASTER,
    VIS_ACTION_FOLLOW,
    VIS_ACTION_VIEW,
    VIS_ACTION_PAGE_UP,
    VIS_ACTION_PAGE_DOWN,
    VIS_ACTION_QUIT
} visual_action_t;

typedef struct visual_button_s {
    int y;
    int x;
    int width;
    visual_action_t action;
} visual_button_t;

typedef struct visual_state_s {
    bool paused;
    bool step_once;
    bool quit;
    bool finished;
    bool dump_reached;
    bool follow_pc;
    bool has_selection;
    bool compact_memory;
    bool colors;
    int speed_cps;
    int rows;
    int cols;
    int memory_y;
    int memory_x;
    int memory_h;
    int memory_w;
    int panel_x;
    int panel_w;
    int minimap_y;
    int minimap_x;
    int minimap_h;
    int minimap_w;
    int bytes_per_row;
    int memory_cells_per_row;
    size_t memory_cell_span;
    size_t memory_offset;
    size_t selected_addr;
    visual_button_t buttons[VIS_BUTTON_MAX];
    int button_count;
} visual_state_t;

#endif /* !ARENA_VISUAL_H_ */
