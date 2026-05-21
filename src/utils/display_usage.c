/*
** EPITECH PROJECT, 2026
** display_usage.c
** File description:
** Displays the usage
*/
#include "main.h"
#include "utils/utils.h"

static status_t display_usage_header(int fd)
{
    if (my_putstr_fd("USAGE\n", fd) != SUCCESS)
        return ERROR;
    if (my_putstr_fd("./corewar [-dump nbr_cycle] [[-n prog_number] "
            "[-a load_address] prog_name] ...\n", fd) != SUCCESS)
        return ERROR;
    return my_putstr_fd("DESCRIPTION\n", fd);
}

status_t display_usage_fd(int fd)
{
    if (display_usage_header(fd) != SUCCESS)
        return ERROR;
    if (my_putstr_fd("-dump nbr_cycle dumps the state of the virtual "
            "machine after the nbr_cycle execution\n", fd) != SUCCESS)
        return ERROR;
    if (my_putstr_fd("-n prog_number sets the next program's number. "
            "By default, the first free number in the parameter order\n",
            fd) != SUCCESS)
        return ERROR;
    if (my_putstr_fd(
            "-a load_address sets the next program's loading address. Whe"
            "n no address is specified, optimize the addresses so that the proc"
            "esses are as far away from each other as possible. The addresses a"
            "re MEM_SIZE modulo.\n", fd) != SUCCESS)
        return ERROR;
    return SUCCESS;
}

status_t display_usage(void)
{
    return display_usage_fd(1);
}
