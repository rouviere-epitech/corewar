/*
** EPITECH PROJECT, 2026
** corewar bonus
** File description:
** Bonus usage display
*/
#include "bonus.h"
#include "utils/utils.h"

status_t bonus_display_usage(void)
{
    if (my_putstr("USAGE\n") != SUCCESS)
        return ERROR;
    if (my_putstr("./corewar_bonus [-dump nbr_cycle] ") != SUCCESS)
        return ERROR;
    if (my_putstr("[[-n prog_number] [-a load_address] prog_name] ...\n")
        != SUCCESS)
        return ERROR;
    return my_putstr("DESCRIPTION\nterminal graphical Corewar arena.\n");
}
