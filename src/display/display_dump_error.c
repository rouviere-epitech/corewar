/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** display_dump_error
*/

#include "utils/utils.h"
#include "main.h"

status_t display_missing_dump_value(void)
{
    if (my_putstr("Error: Missing value for -dump option.\n") != SUCCESS)
        return ERROR;
    return ERROR;
}

status_t display_invalid_dump_value(void)
{
    if (my_putstr("Error: Invalid value for -dump option. It must be a positive"
            " integer.\n") != SUCCESS)
        return ERROR;
    return ERROR;
}
