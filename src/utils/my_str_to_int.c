/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** Strict integer parser
*/

#include <limits.h>
#include "utils/utils.h"

static void parse_sign(char *str, size_t *i, int *sign)
{
    if (str[*i] == '-') {
        *sign = -1;
        (*i)++;
        return;
    }
    if (str[*i] == '+')
        (*i)++;
}

static status_t append_digit(long *result, char digit)
{
    if (digit < '0' || digit > '9')
        return ERROR;
    if (*result > (((long)INT_MAX + 1) - (digit - '0')) / 10)
        return ERROR;
    *result = *result * 10 + digit - '0';
    return SUCCESS;
}

status_t my_str_to_int(char *str, int *value)
{
    size_t i = 0;
    int sign = 1;
    long result = 0;

    if (!str || !value || str[0] == '\0')
        return ERROR;
    parse_sign(str, &i, &sign);
    if (str[i] == '\0')
        return ERROR;
    for (; str[i] != '\0'; i++)
        if (append_digit(&result, str[i]) == ERROR)
            return ERROR;
    if ((sign == 1 && result > INT_MAX) ||
        (sign == -1 && result > (long)INT_MAX + 1))
        return ERROR;
    *value = (int)(result * sign);
    return SUCCESS;
}
