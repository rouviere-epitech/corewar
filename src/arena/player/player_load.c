/*
** EPITECH PROJECT, 2026
** player_load.c
** File description:
** Loads a player's data from its file
*/
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include "arena/arena.h"
#include "arena/player.h"
#include "utils/utils.h"

static status_t player_check_data(player_t *player)
{
    if (!player)
        return ERROR;
    player->header.magic = swap_endian(player->header.magic);
    player->header.prog_size = swap_endian(player->header.prog_size);
    if (player->header.magic != COREWAR_EXEC_MAGIC)
        return ERROR;
    if (player->header.prog_size <= 0)
        return ERROR;
    if ((size_t)player->header.prog_size > MEM_SIZE)
        return ERROR;
    return SUCCESS;
}

static status_t player_parse_header(player_t *player, int fd)
{
    if (read(fd, &player->header, sizeof(header_t)) != sizeof(header_t))
        return ERROR;
    if (player_check_data(player) == ERROR)
        return ERROR;
    return SUCCESS;
}

static status_t player_save_content(player_t *player, int fd)
{
    byte_t buffer[1];

    player->content = malloc(sizeof(byte_t) * player->header.prog_size);
    if (player->content == NULL)
        return ERROR;
    if (read(fd, player->content, player->header.prog_size) !=
        player->header.prog_size) {
        free(player->content);
        return ERROR;
    }
    if (read(fd, buffer, 1) != 0) {
        free(player->content);
        return ERROR;
    }
    return SUCCESS;
}

status_t player_load(player_t *player)
{
    int fd = 0;

    if (!player || !player->filename)
        return ERROR;
    fd = open(player->filename, O_RDONLY);
    if (fd == -1)
        return ERROR;
    if (player_parse_header(player, fd) == ERROR) {
        close(fd);
        return ERROR;
    }
    if (player_save_content(player, fd) == ERROR) {
        close(fd);
        return ERROR;
    }
    if (close(fd) < 0)
        return ERROR;
    return SUCCESS;
}
