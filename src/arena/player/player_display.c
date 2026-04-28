/*
** EPITECH PROJECT, 2026
** player_display_info.c
** File description:
** Displays a player's information
*/
#include "arena/player.h"
#include "utils/utils.h"

status_t player_display(player_t *player)
{
    if (!player)
        return ERROR;
    if (my_putstr("Player n=") != SUCCESS || my_put_nbr(player->number) == -1)
        return ERROR;
    if (my_putstr(" weigh=") != SUCCESS ||
        my_put_nbr(player->header.prog_size) == -1)
        return ERROR;
    if (my_putstr(" name=") != SUCCESS ||
        my_putstr(player->filename) != SUCCESS)
        return ERROR;
    if (my_putstr(" load_adress=") != SUCCESS ||
        my_put_nbr(player->load_address) == -1)
        return ERROR;
    if (my_putstr(" prog_name=") != SUCCESS ||
        my_putstr(player->header.prog_name) != SUCCESS)
        return ERROR;
    if (my_putstr(" comment=") != SUCCESS ||
        my_putstr(player->header.comment) != SUCCESS ||
        my_putstr("\n") != SUCCESS)
        return ERROR;
    return SUCCESS;
}
