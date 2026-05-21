/*
** EPITECH PROJECT, 2026
** my_putstr
** File description:
** Prints a string to stdout
*/
#include <unistd.h>
#include "main.h"
#include "utils/utils.h"

status_t my_putstr(char const *str)
{
    if (write(1, str, my_strlen(str)) < 0)
        return ERROR;
    return SUCCESS;
}

status_t my_putstr_error(char const *str)
{
    if (write(2, str, my_strlen(str)) < 0)
        return ERROR;
    return SUCCESS;
}
