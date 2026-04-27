/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** player_destroy
*/

#include "player.h"
#include <stdlib.h>

void player_destroy(player_t *player)
{
    if (player == NULL)
        return;
    if (player->filename != NULL)
        free(player->filename);
    free(player);
}
