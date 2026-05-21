/*
** EPITECH PROJECT, 2026
** process_dump.c
** File description:
** Dumps a process's state
*/
#include "arena/process.h"
#include "utils/utils.h"

static status_t my_put_hex_int(unsigned int value)
{
    const char *hex_digits = "0123456789ABCDEF";
    char hex[9];

    for (int i = 7; i >= 0; i--)
        hex[7 - i] = hex_digits[(value >> (i * 4)) & 0x0F];
    hex[8] = '\0';
    return my_putstr(hex);
}

static status_t display_register_name(int index)
{
    if (my_putstr("r") != SUCCESS || my_put_nbr(index) == -1)
        return ERROR;
    if (index < 10)
        return my_putstr(" : ");
    return my_putstr(": ");
}

static bool is_last_register_on_line(int index)
{
    return index % 6 == 0 || index == REG_NUMBER;
}

static status_t display_registers(process_t *process)
{
    for (int i = 0; i < REG_NUMBER; i++) {
        if (display_register_name(i + 1) != SUCCESS ||
            my_put_hex_int((unsigned int)process->registers[i]) != SUCCESS)
            return ERROR;
        if (is_last_register_on_line(i + 1) && my_putstr("\n") != SUCCESS)
            return ERROR;
    }
    return SUCCESS;
}

status_t process_dump(process_t *process)
{
    if (!process)
        return ERROR;
    my_putstr(process->owner->header.prog_name);
    my_putstr("(");
    my_put_nbr(process->owner->number);
    my_putstr("): ");
    my_putstr(process->alive ? "alive\n" : "dead\n");
    if (display_registers(process) != SUCCESS)
        return ERROR;
    if (my_putstr("PC : ") != SUCCESS ||
        my_put_hex_int((unsigned int)process->pc) != SUCCESS ||
        my_putstr("carry: ") != SUCCESS ||
        my_put_nbr(process->carry ? 1 : 0) == -1 ||
        my_putstr("\n") != SUCCESS)
        return ERROR;
    return SUCCESS;
}
