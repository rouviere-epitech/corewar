/*
** EPITECH PROJECT, 2026
** process_dump.c
** File description:
** Dumps a process's state
*/
#include "arena/process.h"
#include "utils/utils.h"

static void my_put_hex_byte(byte_t byte)
{
    char *digits = "0123456789ABCDEF";
    char output[3];

    output[0] = digits[(byte >> 4) & 0x0F];
    output[1] = digits[byte & 0x0F];
    output[2] = '\0';
    my_putstr(output);
}

static void my_put_hex_int(int value)
{
    unsigned int raw = (unsigned int)value;

    for (int i = 3; i >= 0; i--)
        my_put_hex_byte((raw >> (i * 8)) & 0xFF);
}

static void dump_register(process_t *process, int index)
{
    my_putstr("r");
    my_put_nbr(index + 1);
    if (index + 1 < 10)
        my_putstr(" : ");
    else
        my_putstr(": ");
    my_put_hex_int(process->registers[index]);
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
    for (int i = 0; i < REG_NUMBER; i++) {
        dump_register(process, i);
        if (i % 6 == 5 || i == REG_NUMBER - 1)
            my_putstr("\n");
    }
    my_putstr("PC : ");
    my_put_hex_int((int)process->pc);
    my_putstr("carry: ");
    my_put_nbr(process->carry ? 1 : 0);
    my_putstr("\n");
    return SUCCESS;
}
