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

struct address_search_s {
    size_t preferred;
    size_t step;
    size_t size;
    size_t *address;
};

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

static bool range_is_free(bool occupied[MEM_SIZE], size_t address, size_t size)
{
    for (size_t i = 0; i < size; i++) {
        if (occupied[(address + i) % MEM_SIZE])
            return false;
    }
    return true;
}

static void mark_range(bool occupied[MEM_SIZE], size_t address, size_t size)
{
    for (size_t i = 0; i < size; i++)
        occupied[(address + i) % MEM_SIZE] = true;
}

static void init_occupied(bool occupied[MEM_SIZE])
{
    for (size_t i = 0; i < MEM_SIZE; i++)
        occupied[i] = false;
}

static status_t find_free_address(bool occupied[MEM_SIZE],
    struct address_search_s *search)
{
    size_t candidate = 0;

    for (size_t i = 0; i < MEM_SIZE; i += search->step) {
        candidate = (search->preferred + i) % MEM_SIZE;
        if (range_is_free(occupied, candidate, search->size)) {
            *search->address = candidate;
            return SUCCESS;
        }
    }
    for (size_t i = 0; i < MEM_SIZE; i++) {
        candidate = (search->preferred + i) % MEM_SIZE;
        if (range_is_free(occupied, candidate, search->size)) {
            *search->address = candidate;
            return SUCCESS;
        }
    }
    return ERROR;
}

static status_t reserve_explicit_addresses(arena_t *arena,
    bool occupied[MEM_SIZE], size_t addresses[arena->players->count])
{
    player_t *player = NULL;
    size_t address = 0;

    for (size_t i = 0; i < arena->players->count; i++) {
        player = arena->players->data[i];
        if (!player || !player->content ||
            player->header.prog_size > CHAMP_MAX_SIZE)
            return ERROR;
        if (player->load_address == -1)
            continue;
        address = wrap_address(player->load_address);
        if (!range_is_free(occupied, address, player->header.prog_size))
            return ERROR;
        addresses[i] = address;
        mark_range(occupied, address, player->header.prog_size);
    }
    return SUCCESS;
}

static status_t reserve_auto_addresses(arena_t *arena,
    bool occupied[MEM_SIZE], size_t addresses[arena->players->count])
{
    player_t *player = NULL;
    size_t preferred = 0;
    size_t step = MEM_SIZE / arena->players->count;
    struct address_search_s search;

    if (step == 0)
        step = 1;
    for (size_t i = 0; i < arena->players->count; i++) {
        player = arena->players->data[i];
        if (player->load_address != -1)
            continue;
        preferred = get_load_address(arena, player, i);
        search = (struct address_search_s){preferred, step,
            player->header.prog_size, &addresses[i]};
        if (find_free_address(occupied, &search) == ERROR)
            return ERROR;
        mark_range(occupied, addresses[i], player->header.prog_size);
    }
    return SUCCESS;
}

static status_t load_player_in_memory(arena_t *arena, size_t index,
    size_t address)
{
    player_t *player = arena->players->data[index];
    process_t *process = NULL;

    if (!player || !player->content)
        return ERROR;
    if (player->header.prog_size > CHAMP_MAX_SIZE)
        return ERROR;
    process = process_create(player, arena->processes->count);
    if (!process)
        return ERROR;
    if (array_push(arena->processes, process) == ERROR) {
        process_destroy(process);
        return ERROR;
    }
    return process_init_memory(arena, process, address);
}

status_t arena_init_memory(arena_t *arena)
{
    bool occupied[MEM_SIZE];
    size_t addresses[arena && arena->players ? arena->players->count : 1];

    if (!arena || !arena->players || arena->players->count == 0)
        return ERROR;
    init_occupied(occupied);
    if (reserve_explicit_addresses(arena, occupied, addresses) == ERROR ||
        reserve_auto_addresses(arena, occupied, addresses) == ERROR)
        return ERROR;
    for (size_t i = 0; i < arena->players->count; i++) {
        if (load_player_in_memory(arena, i, addresses[i]) == ERROR)
            return ERROR;
    }
    return SUCCESS;
}
