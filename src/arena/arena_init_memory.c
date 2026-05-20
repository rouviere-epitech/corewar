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

static status_t
load_player_in_memory(arena_t *arena, size_t index, size_t *cursor)
{
    player_t *player = arena->players->data[index];
    process_t *process = process_create(player, arena->processes->count);

    if (!player || !player->content || !process)
        return ERROR;
    if (array_push(arena->processes, process) == ERROR) {
        process_destroy(process);
        return ERROR;
    }
    process_init_memory(arena, process, *cursor);
    *cursor += player->header.prog_size;
    return SUCCESS;
}

status_t arena_init_memory(arena_t *arena)
{
    size_t cursor = 0;

    if (!arena || !arena->players)
        return ERROR;
    for (size_t i = 0; i < arena->players->count; i++) {
        if (load_player_in_memory(arena, i, &cursor) == ERROR)
            return ERROR;
    }
    return SUCCESS;
}
