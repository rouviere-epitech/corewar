/*
** EPITECH PROJECT, 2026
** parse_data.c
** File description:
** Parses the command line arguments and fills the arena
*/
#include <stdlib.h>
#include "arena/arena.h"
#include "arena/player.h"
#include "main.h"
#include "parser/parser.h"
#include "utils/utils.h"

static status_t parse_dump(parse_ctx_t *ctx, int *i)
{
    int dump_cycle = 0;

    if (*i + 1 >= ctx->ac) {
        my_putstr_error("Missing -dump value.\n");
        return ERROR;
    }
    if (my_str_to_int(ctx->av[*i + 1], &dump_cycle) == ERROR ||
        dump_cycle < 0) {
        my_putstr_error("Invalid -dump value.\n");
        return ERROR;
    }
    ctx->arena->dump_cycle = dump_cycle;
    *i += 2;
    return SUCCESS;
}

static status_t parse_prog_number(parse_ctx_t *ctx, int *i)
{
    int number = 0;

    if (*i + 1 >= ctx->ac) {
        my_putstr_error("Missing -n value.\n");
        return ERROR;
    }
    if (my_str_to_int(ctx->av[*i + 1], &number) == ERROR || number <= 0) {
        my_putstr_error("Invalid -n value.\n");
        return ERROR;
    }
    ctx->current->number = number;
    ctx->has_number = true;
    ctx->current->is_edited = true;
    *i += 2;
    return SUCCESS;
}

static status_t parse_load_adress(parse_ctx_t *ctx, int *i)
{
    int address = 0;

    if (*i + 1 >= ctx->ac) {
        my_putstr_error("Missing -a value.\n");
        return ERROR;
    }
    if (my_str_to_int(ctx->av[*i + 1], &address) == ERROR) {
        my_putstr_error("Invalid -a value.\n");
        return ERROR;
    }
    ctx->current->load_address = address;
    ctx->current->is_edited = true;
    *i += 2;
    return SUCCESS;
}

static status_t parse_visual(parse_ctx_t *ctx, int *i)
{
    ctx->arena->visual_enabled = true;
    *i += 1;
    return SUCCESS;
}

static status_t parse_loop(parse_ctx_t *ctx, int *i)
{
    if (my_strcmp(ctx->av[*i], "-dump") == 0)
        return parse_dump(ctx, i);
    if (my_strcmp(ctx->av[*i], "-visu") == 0 ||
        my_strcmp(ctx->av[*i], "--visual") == 0)
        return parse_visual(ctx, i);
    if (my_strcmp(ctx->av[*i], "-n") == 0)
        return parse_prog_number(ctx, i);
    if (my_strcmp(ctx->av[*i], "-a") == 0)
        return parse_load_adress(ctx, i);
    return parse_file(ctx, i);
}

static void free_context(parse_ctx_t *ctx)
{
    if (ctx) {
        if (ctx->current)
            player_destroy(ctx->current);
        free(ctx);
    }
}

static status_t parse_all_args(parse_ctx_t *ctx)
{
    int i = 1;

    while (i < ctx->ac) {
        if (parse_loop(ctx, &i) != SUCCESS)
            return ERROR;
    }
    if (ctx->current->is_edited == true) {
        my_putstr_error("Missing champion after option.\n");
        return ERROR;
    }
    return SUCCESS;
}

status_t parse_data(int ac, char **av, arena_t *arena)
{
    parse_ctx_t *ctx = NULL;
    status_t status = SUCCESS;

    if (arena == NULL)
        return ERROR;
    ctx = parse_ctx_create(ac, av, arena);
    if (ctx == NULL)
        return ERROR;
    status = parse_all_args(ctx);
    free_context(ctx);
    return status;
}
