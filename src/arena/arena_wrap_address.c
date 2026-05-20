/*
** EPITECH PROJECT, 2026
** arena_wrap_address.c
** File description:
** Wraps an address in the arena memory
*/
#include "arena/arena.h"

size_t arena_wrap_address(int address)
{
    int wrapped = address % (int)MEM_SIZE;

    if (wrapped < 0)
        wrapped += (int)MEM_SIZE;
    return (size_t)wrapped;
}
