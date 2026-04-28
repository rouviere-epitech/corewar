/*
** EPITECH PROJECT, 2026
** arena/player.h
** File description:
** Player management in the arena
*/

#ifndef PLAYER_H_
    #define PLAYER_H_
    #include "main.h"
    #include "op.h"
    #include <stdbool.h>
typedef struct player_s {
    int number;
    int load_address;
    bool is_edited;
    char *filename;
    header_t header;
} player_t;

player_t *player_create(void);
void player_destroy(player_t *player);
status_t player_load(player_t *player);
status_t player_display(player_t *player);

#endif /* !PLAYER_H_ */
