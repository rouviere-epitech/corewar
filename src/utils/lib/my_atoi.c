/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-robotfactory-2
** File description:
** my_atoi
*/

#include "utils/utils.h"

static int is_valid_digit(char c)
{
    if (!c)
        return 0;
    return (c >= '0' && c <= '9');
}

static int get_sign(const char *str, size_t *index)
{
    if (!str || !index || str[*index] == '\0')
        return 1;
    if (str[*index] == '-') {
        (*index)++;
        return -1;
    }
    if (str[*index] == '+')
        (*index)++;
    return 1;
}

int my_atoi(const char *str)
{
    size_t i = 0;
    int sign = 1;
    int result = 0;

    if (!str || str[0] == '\0')
        return 0;
    sign = get_sign(str, &i);
    while (str[i] != '\0' && is_valid_digit(str[i])) {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return result * sign;
}
