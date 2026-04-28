/*
** EPITECH PROJECT, 2026
** swap_endian.c
** File description:
** Swaps the endianness of a 32-bit integer
*/
#include "utils/utils.h"

int swap_endian(int n)
{
    return ((n & 0xFF) << 24) | ((n & 0xFF00) << 8) |
        ((n & 0xFF0000) >> 8) | ((n >> 24) & 0xFF);
}
