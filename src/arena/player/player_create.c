/*
** EPITECH PROJECT, 2026
** player_create.c
** File description:
** Creates a player structure with default values
*/
#include <stdlib.h>
#include "arena/player.h"

player_t *player_create(void)
{
    player_t *player = malloc(sizeof(player_t));

    if (player == NULL)
        return NULL;
    player->number = 0;
    player->load_address = -1;
    player->is_edited = false;
    player->filename = NULL;
    player->header = (header_t){0};
    player->content = NULL;
    if (player->content == NULL) {
        free(player);
        return NULL;
    }
    return player;
}
