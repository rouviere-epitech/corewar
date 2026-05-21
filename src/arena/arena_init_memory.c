/*
** EPITECH PROJECT, 2026
** arena_init_memory.c
** File description:
** Initializes the arena's memory with the players' content
*/
#include "arena/arena.h"
#include "arena/player.h"
#include "arena/process.h"
#include "main.h"

static size_t wrap_address(int address)
{
    int wrapped = address % (int)MEM_SIZE;

    if (wrapped < 0)
        wrapped += (int)MEM_SIZE;
    return (size_t)wrapped;
}

static size_t get_load_address(arena_t *arena, player_t *player, size_t index)
{
    if (player->load_address != -1)
        return wrap_address(player->load_address);
    return (index * MEM_SIZE) / arena->players->count;
}

static status_t load_player_in_memory(arena_t *arena, size_t index)
{
    player_t *player = arena->players->data[index];
    process_t *process = NULL;
    size_t address = 0;

    if (!player || !player->content)
        return ERROR;
    if (player->header.prog_size > (int)MEM_SIZE)
        return ERROR;
    process = process_create(player, arena->processes->count);
    if (!process)
        return ERROR;
    if (array_push(arena->processes, process) == ERROR) {
        process_destroy(process);
        return ERROR;
    }
    address = get_load_address(arena, player, index);
    process_init_memory(arena, process, address);
    return SUCCESS;
}

status_t arena_init_memory(arena_t *arena)
{
    if (!arena || !arena->players || arena->players->count == 0)
        return ERROR;
    for (size_t i = 0; i < arena->players->count; i++) {
        if (load_player_in_memory(arena, i) == ERROR)
            return ERROR;
    }
    return SUCCESS;
}
