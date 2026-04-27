/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** parse_context_create
*/

#include "parser.h"
#include "arena.h"
#include <stdlib.h>

parse_ctx_t *parse_ctx_create(int ac, char **av)
{
    parse_ctx_t *ctx = malloc(sizeof(parse_ctx_t));

    if (ctx == NULL)
        return NULL;
    ctx->arena = arena_create();
    if (ctx->arena == NULL) {
        free(ctx);
        return NULL;
    }
    ctx->current = player_create();
    if (ctx->current == NULL) {
        arena_destroy(ctx->arena);
        free(ctx);
        return NULL;
    }
    ctx->ac = ac;
    ctx->av = av;
    return ctx;
}
