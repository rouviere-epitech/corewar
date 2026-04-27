/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** main
*/

#include "main.h"
#include "utils/utils.h"
#include "display.h"
#include "parser.h"

status_t main(int ac, char **av)
{
    if (ac < 2) {
        if (display_too_few_arguments() != SUCCESS)
            return ERROR;
        return ERROR;
    }
    if (my_strcmp(av[1], "-h") == 0) {
        if (display_usage() != SUCCESS)
            return ERROR;
        return SUCCESS;
    }
    if (parse_data(ac, av) != SUCCESS)
        return ERROR;
    return SUCCESS;
}
