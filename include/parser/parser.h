/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** parser
*/

#ifndef PARSER_H_
    #define PARSER_H_
    #include "main.h"
    #include "arena/arena.h"
    #include "arena/player.h"

typedef struct parse_ctx_s {
    arena_t *arena;
    player_t *current;
    bool has_number;
    int ac;
    char **av;
} parse_ctx_t;

status_t parse_data(int ac, char **av, arena_t *arena);
parse_ctx_t *parse_ctx_create(int ac, char **av, arena_t *arena);
status_t parse_file(parse_ctx_t *ctx, int *i);

#endif /* !PARSER_H_ */
