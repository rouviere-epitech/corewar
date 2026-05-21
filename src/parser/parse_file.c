/*
** EPITECH PROJECT, 2026
** parse_file.c
** File description:
** Parses champion file arguments
*/

#include "parser/parser.h"
#include "utils/array.h"
#include "utils/utils.h"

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

static status_t set_current_filename(parse_ctx_t *ctx, char *filename)
{
    if (!ctx || !ctx->current) {
        my_putstr_error("Invalid parser context.\n");
        return ERROR;
    }
    ctx->current->filename = my_strdup(filename);
    if (!ctx->current->filename) {
        my_putstr_error("Memory allocation failed.\n");
        return ERROR;
    }
    return SUCCESS;
}

static status_t push_current_player(parse_ctx_t *ctx)
{
    if (player_number_exists(ctx->arena, ctx->current->number)) {
        my_putstr_error("Duplicate player number.\n");
        return ERROR;
    }
    if (array_push(ctx->arena->players, ctx->current) == ERROR) {
        my_putstr_error("Memory allocation failed.\n");
        return ERROR;
    }
    ctx->current = player_create(0);
    if (!ctx->current) {
        my_putstr_error("Memory allocation failed.\n");
        return ERROR;
    }
    ctx->has_number = false;
    return SUCCESS;
}

status_t parse_file(parse_ctx_t *ctx, int *i)
{
    if (set_current_filename(ctx, ctx->av[*i]) == ERROR)
        return ERROR;
    if (player_load(ctx->current) != SUCCESS)
        return ERROR;
    if (!ctx->has_number)
        ctx->current->number = get_next_available_number(ctx->arena);
    if (push_current_player(ctx) == ERROR)
        return ERROR;
    *i += 1;
    return SUCCESS;
}
