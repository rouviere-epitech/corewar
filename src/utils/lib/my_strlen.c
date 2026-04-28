/*
** EPITECH PROJECT, 2026
** my_strlen
** File description:
** Returns the length of a string
*/
#include "utils/utils.h"

size_t my_strlen(char const *str)
{
    int len = 0;

    while (str[len])
        ++len;
    return len;
}
