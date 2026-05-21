/*
** EPITECH PROJECT, 2026
** player_load.c
** File description:
** Loads a player's data from its file
*/
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include "arena/player.h"
#include "utils/utils.h"

static status_t player_check_data(player_t *player)
{
    if (!player)
        return ERROR;
    player->header.magic = swap_endian(player->header.magic);
    player->header.prog_size = swap_endian(player->header.prog_size);
    if (player->header.magic != COREWAR_EXEC_MAGIC) {
        my_putstr_error("Invalid champion magic number.\n");
        return ERROR;
    }
    if (player->header.prog_size <= 0 ||
        player->header.prog_size > CHAMP_MAX_SIZE) {
        my_putstr_error("Invalid champion size.\n");
        return ERROR;
    }
    return SUCCESS;
}

static status_t player_parse_header(player_t *player, int fd)
{
    if (read(fd, &player->header, sizeof(header_t)) != sizeof(header_t)) {
        my_putstr_error("Invalid champion header.\n");
        return ERROR;
    }
    if (player_check_data(player) == ERROR)
        return ERROR;
    return SUCCESS;
}

static void clear_content(player_t *player)
{
    free(player->content);
    player->content = NULL;
}

static status_t read_champion_content(player_t *player, int fd)
{
    if (read(fd, player->content, player->header.prog_size) !=
        player->header.prog_size) {
        clear_content(player);
        my_putstr_error("Invalid champion content.\n");
        return ERROR;
    }
    return SUCCESS;
}

static status_t player_save_content(player_t *player, int fd)
{
    char buffer[1];

    player->content = malloc(sizeof(byte_t) * player->header.prog_size);
    if (player->content == NULL) {
        my_putstr_error("Memory allocation failed.\n");
        return ERROR;
    }
    if (read_champion_content(player, fd) == ERROR)
        return ERROR;
    if (read(fd, buffer, 1) != 0) {
        clear_content(player);
        my_putstr_error("Invalid champion content size.\n");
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
    if (fd == -1) {
        my_putstr_error("Cannot open champion file.\n");
        return ERROR;
    }
    if (player_parse_header(player, fd) == ERROR ||
        player_save_content(player, fd) == ERROR) {
        close(fd);
        return ERROR;
    }
    if (close(fd) < 0) {
        my_putstr_error("Cannot close champion file.\n");
        return ERROR;
    }
    return SUCCESS;
}
