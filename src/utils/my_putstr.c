/*
** EPITECH PROJECT, 2026
** my_putstr
** File description:
** Prints a string to stdout
*/
#include "main.h"
#include "utils/utils.h"

status_t my_putstr(char const *str)
{
    return my_putstr_fd(str, 1);
}
