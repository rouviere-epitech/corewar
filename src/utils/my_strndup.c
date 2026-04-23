/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-robotfactory-2
** File description:
** my_strndup
*/

#include "utils/utils.h"
#include <stdlib.h>

char *my_strndup(const char *str, size_t n)
{
    char *result = NULL;
    size_t i = 0;

    if (!str)
        return NULL;
    result = malloc(n + 1);
    if (!result)
        return NULL;
    while (i < n && str[i] != '\0') {
        result[i] = str[i];
        i++;
    }
    result[i] = '\0';
    return result;
}
