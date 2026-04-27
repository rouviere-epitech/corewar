/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** player
*/

#ifndef PLAYER_H_
    #define PLAYER_H_
    #include "main.h"

typedef struct player_s {
    int number;
    int load_address;
    int size;
    char *filename;
} player_t;

player_t *player_create(void);
void player_destroy(player_t *player);

#endif /* !PLAYER_H_ */
