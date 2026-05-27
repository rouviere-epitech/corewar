/*
** EPITECH PROJECT, 2026
** display_usage.c
** File description:
** Displays the usage
*/
#include "main.h"
#include "utils/utils.h"

static status_t display_usage_with(status_t (*putstr)(const char *))
{
    if (putstr("USAGE\n") != SUCCESS)
        return ERROR;
    if (putstr("./corewar [-dump nbr_cycle] [[-n prog_number] [-a load_addre"
            "ss] prog_name] ...\n") != SUCCESS)
        return ERROR;
    if (putstr("DESCRIPTION\n") != SUCCESS)
        return ERROR;
    return SUCCESS;
}

static status_t display_usage_options(status_t (*putstr)(const char *))
{
    if (putstr("-dump nbr_cycle dumps the state of the virtual machine after"
            " the nbr_cycle execution\n") != SUCCESS)
        return ERROR;
    if (putstr("-visu starts the ncurses visualizer with mouse controls\n")
        != SUCCESS)
        return ERROR;
    if (putstr("-n prog_number sets the next program's number. By default, t"
            "he first free number in the parameter order\n") != SUCCESS)
        return ERROR;
    if (putstr(
            "-a load_address sets the next program's loading address. Whe"
            "n no address is specified, optimize the addresses so that the proc"
            "esses are as far away from each other as possible. The addresses a"
            "re MEM_SIZE modulo.\n") != SUCCESS)
        return ERROR;
    return SUCCESS;
}

status_t display_usage(void)
{
    if (display_usage_with(my_putstr) != SUCCESS)
        return ERROR;
    return display_usage_options(my_putstr);
}

status_t display_usage_error(void)
{
    if (display_usage_with(my_putstr_error) != SUCCESS)
        return ERROR;
    return display_usage_options(my_putstr_error);
}
