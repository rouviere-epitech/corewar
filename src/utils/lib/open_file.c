/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-robotfactory-2
** File description:
** open_file
*/

#include "main.h"
#include <fcntl.h>

int open_file(const char *filename)
{
    int fd = -1;

    if (!filename)
        return ERROR;
    fd = open(filename, O_RDONLY);
    if (fd == -1)
        return ERROR;
    return fd;
}
