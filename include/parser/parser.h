/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** parser
*/

#ifndef PARSER_H_
    #define PARSER_H_
    #include <stdbool.h>
    #include "main.h"
    #include "arena/arena.h"
    #include "arena/player.h"

typedef struct parse_ctx_s {
    arena_t *arena;
    player_t *current;
    int ac;
    char **av;
} parse_ctx_t;

status_t parse_data(int ac, char **av, arena_t *arena);
parse_ctx_t *parse_ctx_create(int ac, char **av, arena_t *arena);
bool parse_number(char *str, int *value);

#endif /* !PARSER_H_ */
