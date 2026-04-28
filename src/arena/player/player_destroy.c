/*
** EPITECH PROJECT, 2026
** player_destroy.c
** File description:
** Destroys a player and frees its resources
*/
#include <stdlib.h>
#include "arena/player.h"

void player_destroy(player_t *player)
{
    if (player == NULL)
        return;
    if (player->filename)
        free(player->filename);
    if (player->content)
        free(player->content);
    free(player);
}
