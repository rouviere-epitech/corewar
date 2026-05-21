/*
** EPITECH PROJECT, 2026
** display_too_few_arguments.c
** File description:
** Displays too few arguments error and usage
*/
#include "main.h"
#include "utils/utils.h"

status_t display_too_few_arguments(void)
{
    if (my_putstr_fd("Too few arguments.\n", 2) != SUCCESS)
        return ERROR;
    if (display_usage_fd(2) != SUCCESS)
        return ERROR;
    return SUCCESS;
}
