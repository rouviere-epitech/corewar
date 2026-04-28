/*
** EPITECH PROJECT, 2026
** my_strdup
** File description:
** Duplicates a string
*/

#include "utils/utils.h"
#include <stdlib.h>

char *my_strdup(const char *str)
{
    char *copy;

    if (!str)
        return NULL;
    copy = malloc(sizeof(char) * (my_strlen(str) + 1));
    if (!copy)
        return NULL;
    my_strcpy(copy, str);
    return copy;
}
