/*
** EPITECH PROJECT, 2026
** my_putstr_fd
** File description:
** Prints a string to the given file descriptor
*/
#include <unistd.h>
#include "main.h"
#include "utils/utils.h"

status_t my_putstr_fd(char const *str, int fd)
{
    if (write(fd, str, my_strlen(str)) < 0)
        return ERROR;
    return SUCCESS;
}
