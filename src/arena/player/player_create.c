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
    player->header.magic = 0;
    player->header.prog_name[0] = '\0';
    player->header.padding[0] = 0;
    player->header.padding[1] = 0;
    player->header.padding[2] = 0;
    player->header.prog_size = 0;
    player->header.comment[0] = '\0';
    player->header.padding2[0] = 0;
    player->header.padding2[1] = 0;
    player->header.padding2[2] = 0;
    player->content = NULL;
    return player;
}
