/*
** EPITECH PROJECT, 2026
** my_strcmp
** File description:
** Compares two strings
*/
#include "utils/utils.h"

int my_strcmp(const char *s1, const char *s2)
{
    int i = 0;

    while (s1[i] && s2[i] && s1[i] == s2[i])
        i++;
    return s1[i] - s2[i];
}
