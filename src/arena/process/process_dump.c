/*
** EPITECH PROJECT, 2026
** process_dump.c
** File description:
** Dumps a process's state
*/
#include "arena/process.h"
#include "utils/utils.h"

status_t process_dump(process_t *process)
{
    if (!process)
        return ERROR;
    my_putstr(process->owner->header.prog_name);
    my_putstr("(");
    my_put_nbr(process->owner->number);
    my_putstr("): ");
    my_putstr(process->alive ? "alive\n" : "dead\n");
    for (int i = 0; i < REG_NUMBER; i++) {
        my_putstr("r");
        my_put_nbr(i + 1);
        my_putstr(": ");
        my_put_nbr(process->registers[i]);
        if (i < REG_NUMBER - 1)
            my_putstr(", ");
        else
            my_putstr("\n");
    }
    my_putstr("\n");
    return SUCCESS;
}
