/*
** EPITECH PROJECT, 2026
** corewar bonus
** File description:
** Graphical terminal bonus entry point
*/
#include "arena/arena.h"
#include "bonus.h"
#include "parser/parser.h"
#include "utils/utils.h"

static status_t init_bonus_arena(int ac, char **av, arena_t **arena)
{
    *arena = arena_create();
    if (!*arena)
        return ERROR;
    if (parse_data(ac, av, *arena) != SUCCESS)
        return ERROR;
    if ((*arena)->players->count < 2)
        return ERROR;
    return arena_init_memory(*arena);
}

static bool simulation_is_frozen(arena_t *arena)
{
    if (!bonus_has_alive_process(arena))
        return true;
    return bonus_has_single_player_alive(arena);
}

static status_t run_one_cycle(arena_t *arena)
{
    if (simulation_is_frozen(arena))
        return SUCCESS;
    return arena_run_cycle(arena);
}

static status_t run_frame(arena_t *arena, bonus_state_t *state)
{
    for (int i = 0; i < state->cycles_per_frame; i++)
        if (run_one_cycle(arena) == ERROR)
            return ERROR;
    if (bonus_render(arena, state) == ERROR)
        return ERROR;
    bonus_wait_frame();
    return SUCCESS;
}

static status_t run_bonus(arena_t *arena)
{
    bonus_state_t state = {false, 1};

    arena->dump_cycle = -1;
    if (bonus_render(arena, &state) == ERROR)
        return ERROR;
    while (!state.should_stop) {
        bonus_handle_input(&state);
        if (run_frame(arena, &state) == ERROR)
            return ERROR;
    }
    return bonus_render(arena, &state);
}

status_t main(int ac, char **av)
{
    arena_t *arena = NULL;
    status_t status = SUCCESS;

    if (ac < 2 || my_strcmp(av[1], "-h") == 0)
        return bonus_display_usage();
    if (init_bonus_arena(ac, av, &arena) != SUCCESS) {
        arena_destroy(arena);
        return ERROR;
    }
    if (bonus_init_display() == ERROR) {
        arena_destroy(arena);
        return ERROR;
    }
    status = run_bonus(arena);
    bonus_close_display();
    arena_destroy(arena);
    return status;
}
