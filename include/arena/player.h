/*
** EPITECH PROJECT, 2026
** arena/player.h
** File description:
** Player management in the arena
*/

#ifndef PLAYER_H_
    #define PLAYER_H_
    #include <stdbool.h>
    #include <stddef.h>
    #include "main.h"

    #define PROG_NAME_LENGTH 128
    #define COMMENT_LENGTH 2048
    #define COREWAR_EXEC_MAGIC 0xea83f3

typedef struct header_s {
    int magic;
    char prog_name[PROG_NAME_LENGTH + 1];
    byte_t padding[3];
    int prog_size;
    char comment[COMMENT_LENGTH + 1];
    byte_t padding2[3];
} header_t;

typedef struct player_s {
    int number;
    int load_address;
    bool is_edited;
    char *filename;
    header_t header;
    byte_t *content;
    size_t last_live_cycle;
    bool has_lived;
} player_t;

player_t *player_create(int number);
void player_destroy(player_t *player);
status_t player_display(player_t *player);
status_t player_load(player_t *player);

#endif /* !PLAYER_H_ */
