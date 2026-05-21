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

    if (*i + 1 >= ctx->ac)
        return ERROR;
    if (my_str_to_int(ctx->av[*i + 1], &dump_cycle) == ERROR ||
        dump_cycle < 0)
        return ERROR;
    ctx->arena->dump_cycle = dump_cycle;
    *i += 2;
    return SUCCESS;
}

static status_t parse_prog_number(parse_ctx_t *ctx, int *i)
{
    int number = 0;

    if (*i + 1 >= ctx->ac)
        return ERROR;
    if (my_str_to_int(ctx->av[*i + 1], &number) == ERROR || number <= 0)
        return ERROR;
    ctx->current->number = number;
    ctx->has_number = true;
    ctx->current->is_edited = true;
    *i += 2;
    return SUCCESS;
}

static status_t parse_load_adress(parse_ctx_t *ctx, int *i)
{
    int address = 0;

    if (*i + 1 >= ctx->ac)
        return ERROR;
    if (my_str_to_int(ctx->av[*i + 1], &address) == ERROR)
        return ERROR;
    ctx->current->load_address = address;
    ctx->current->is_edited = true;
    *i += 2;
    return SUCCESS;
}

static bool player_number_exists(arena_t *arena, int number)
{
    player_t *player = NULL;

    for (size_t i = 0; i < arena->players->count; i++) {
        player = arena->players->data[i];
        if (player && player->number == number)
            return true;
    }
    return false;
}

static int get_next_available_number(arena_t *arena)
{
    int number = 1;

    while (player_number_exists(arena, number))
        number++;
    return number;
}

static status_t parse_file(parse_ctx_t *ctx, int *i)
{
    if (!ctx || !ctx->current)
        return ERROR;
    ctx->current->filename = my_strdup(ctx->av[*i]);
    if (!ctx->current->filename)
        return ERROR;
    if (player_load(ctx->current) != SUCCESS)
        return ERROR;
    if (!ctx->has_number)
        ctx->current->number = get_next_available_number(ctx->arena);
    if (player_number_exists(ctx->arena, ctx->current->number))
        return ERROR;
    if (array_push(ctx->arena->players, ctx->current) == ERROR)
        return ERROR;
    ctx->current = player_create(0);
    if (!ctx->current)
        return ERROR;
    ctx->has_number = false;
    *i += 1;
    return SUCCESS;
}

static status_t parse_loop(parse_ctx_t *ctx, int *i)
{
    if (my_strcmp(ctx->av[*i], "-dump") == 0)
        return parse_dump(ctx, i);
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
            free(ctx->current);
        free(ctx);
    }
}

status_t parse_data(int ac, char **av, arena_t *arena)
{
    parse_ctx_t *ctx = NULL;
    int i = 1;

    if (arena == NULL)
        return ERROR;
    ctx = parse_ctx_create(ac, av, arena);
    if (ctx == NULL)
        return ERROR;
    while (i < ctx->ac) {
        if (parse_loop(ctx, &i) != SUCCESS) {
            free_context(ctx);
            return ERROR;
        }
    }
    if (ctx->current->is_edited == true) {
        free_context(ctx);
        return ERROR;
    }
    free_context(ctx);
    return SUCCESS;
}
