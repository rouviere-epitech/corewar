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

static int get_max_cycles(arena_t *arena)
{
    if (arena->dump_cycle >= 0)
        return arena->dump_cycle;
    return BONUS_DEFAULT_CYCLES;
}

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

static status_t run_bonus(arena_t *arena)
{
    int max_cycles = get_max_cycles(arena);

    arena->dump_cycle = -1;
    if (bonus_render(arena) == ERROR)
        return ERROR;
    while ((int)arena->cycle < max_cycles && bonus_has_alive_process(arena)) {
        if (bonus_should_stop())
            break;
        if (arena_run_cycle(arena) == ERROR)
            return ERROR;
        if (arena->cycle % BONUS_RENDER_STEP == 0
            && bonus_render(arena) == ERROR)
            return ERROR;
        if (arena->cycle % BONUS_RENDER_STEP == 0)
            bonus_wait_frame();
        if (bonus_has_single_player_alive(arena))
            break;
    }
    return bonus_render(arena);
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
