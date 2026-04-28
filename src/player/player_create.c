/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** player_create
*/

#include <stdlib.h>
#include "player.h"

player_t *player_create()
{
    player_t *player = malloc(sizeof(player_t));

    if (player == NULL)
        return NULL;
    player->number = 0;
    player->load_address = -1;
    player->filename = NULL;
    player->size = 0;
    player->header = (header_t){0};
    return player;
}
