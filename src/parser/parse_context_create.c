/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** parse_context_create
*/

#include "parser.h"
#include "arena/arena.h"
#include <stdlib.h>

parse_ctx_t *parse_ctx_create(int ac, char **av, arena_t *arena)
{
    parse_ctx_t *ctx = NULL;

    if (arena == NULL)
        return NULL;
    ctx = malloc(sizeof(parse_ctx_t));
    if (ctx == NULL)
        return NULL;
    ctx->arena = arena;
    ctx->current = player_create();
    if (ctx->current == NULL) {
        free(ctx);
        return NULL;
    }
    ctx->ac = ac;
    ctx->av = av;
    return ctx;
}
