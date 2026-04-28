/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** player_load
*/

#include "arena/player.h"
#include <fcntl.h>
#include <unistd.h>

static int swap_endian(int n)
{
    return ((n & 0xFF) << 24) |
        ((n & 0xFF00) << 8) |
        ((n & 0xFF0000) >> 8) |
        ((n >> 24) & 0xFF);
}

static status_t player_check_data(player_t *player)
{
    if (!player)
        return ERROR;
    player->header.magic = swap_endian(player->header.magic);
    player->header.prog_size = swap_endian(player->header.prog_size);
    if (player->header.magic != COREWAR_EXEC_MAGIC)
        return ERROR;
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
    if (read(fd, &player->header, sizeof(header_t)) != sizeof(header_t)) {
        if (close(fd) == -1)
            return ERROR;
        return ERROR;
    }
    if (player_check_data(player) == ERROR) {
        if (close(fd) == -1)
            return ERROR;
        return ERROR;
    }
    if (close(fd) == -1)
        return ERROR;
    return SUCCESS;
}
