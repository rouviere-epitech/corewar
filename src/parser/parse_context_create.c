/*
** EPITECH PROJECT, 2026
** parse_context_create.c
** File description:
** Creates a parsing context with default values
*/
#include <stdlib.h>
#include "arena/arena.h"
#include "parser/parser.h"

parse_ctx_t *parse_ctx_create(int ac, char **av, arena_t *arena)
{
    parse_ctx_t *ctx = NULL;

    if (arena == NULL)
        return NULL;
    ctx = malloc(sizeof(parse_ctx_t));
    if (ctx == NULL)
        return NULL;
    ctx->arena = arena;
    ctx->current = player_create(0);
    if (ctx->current == NULL) {
        free(ctx);
        return NULL;
    }
    ctx->has_number = false;
    ctx->ac = ac;
    ctx->av = av;
    return ctx;
}
