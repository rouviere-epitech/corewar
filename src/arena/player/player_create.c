/*
** EPITECH PROJECT, 2026
** player_create.c
** File description:
** Creates a player structure with default values
*/
#include <stdlib.h>
#include "arena/player.h"

player_t *player_create(int number)
{
    player_t *player = malloc(sizeof(player_t));

    if (player == NULL)
        return NULL;
    player->number = number;
    player->load_address = -1;
    player->is_edited = false;
    player->filename = NULL;
    player->header.magic = 0;
    player->header.prog_name[0] = '\0';
    for (size_t i = 0; i < 3; i++)
        player->header.padding[i] = 0;
    player->header.prog_size = 0;
    player->header.comment[0] = '\0';
    for (size_t i = 0; i < 3; i++)
        player->header.padding2[i] = 0;
    player->content = NULL;
    player->last_live_cycle = 0;
    player->has_lived = false;
    return player;
}
