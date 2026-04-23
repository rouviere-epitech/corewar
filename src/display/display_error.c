/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** display_error
*/

#include "main.h"
#include "utils/utils.h"

status_t display_usage(void)
{
    if (my_putstr("USAGE\n") != SUCCESS)
        return ERROR;
    if (my_putstr("./corewar [-dump nbr_cycle] [[-n prog_number] [-a load_addre"
            "ss] prog_name] ...\n") != SUCCESS)
        return ERROR;
    if (my_putstr("DESCRIPTION\n") != SUCCESS)
        return ERROR;
    if (my_putstr("-dump nbr_cycle dumps the state of the virtual machine after"
            " the nbr_cycle execution\n") != SUCCESS)
        return ERROR;
    if (my_putstr("-n prog_number sets the next program's number. By default, t"
            "he first free number in the parameter order\n") != SUCCESS)
        return ERROR;
    if (my_putstr("-a load_address sets the next program's loading address. Whe"
            "n no address is specified, optimize the addresses so that the proc"
            "esses are as far away from each other as possible. The addresses a"
            "re MEM_SIZE modulo.\n") != SUCCESS)
        return ERROR;
    return SUCCESS;
}

status_t display_too_few_arguments(void)
{
    if (my_putstr("Too few arguments.\n") != SUCCESS)
        return ERROR;
    if (display_usage() != SUCCESS)
        return ERROR;
    return SUCCESS;
}
