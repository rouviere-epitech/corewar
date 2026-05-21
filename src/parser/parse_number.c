/*
** EPITECH PROJECT, 2026
** parse_number.c
** File description:
** Parses a signed integer safely
*/
#include <limits.h>
#include "parser/parser.h"

static bool parse_sign(char *str, int *i, int *sign)
{
    if (!str[*i])
        return false;
    if (str[*i] == '-')
        *sign = -1;
    if (str[*i] == '-' || str[*i] == '+')
        *i += 1;
    return str[*i] != '\0';
}

static bool append_digit(char c, long long *result, int sign)
{
    long long limit = INT_MAX;
    int digit = c - '0';

    if (c < '0' || c > '9')
        return false;
    if (sign < 0)
        limit = -(long long)INT_MIN;
    if (*result > (limit - digit) / 10)
        return false;
    *result = *result * 10 + digit;
    return true;
}

bool parse_number(char *str, int *value)
{
    int i = 0;
    int sign = 1;
    long long result = 0;

    if (!str || !value)
        return false;
    if (!parse_sign(str, &i, &sign))
        return false;
    for (; str[i] != '\0'; i++)
        if (!append_digit(str[i], &result, sign))
            return false;
    *value = result * sign;
    return true;
}
