/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-robotfactory-2
** File description:
** my_strncmp
*/

#include "utils/utils.h"

int my_strncmp(const char *s1, const char *s2, size_t n)
{
    size_t i = 0;

    if (!s1 || !s2)
        return -1;
    while (i < n && s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i])
            return (unsigned char)s1[i] - (unsigned char)s2[i];
        i++;
    }
    if (i == n)
        return 0;
    return (unsigned char)s1[i] - (unsigned char)s2[i];
}
