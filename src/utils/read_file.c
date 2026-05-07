/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-robotfactory-2
** File description:
** read_file
*/
#include <unistd.h>
#include <stdlib.h>

char *read_file(int fd)
{
    off_t size;
    char *buffer = NULL;

    if (fd == -1)
        return NULL;
    size = lseek(fd, 0, SEEK_END);
    if (size == -1)
        return NULL;
    if (lseek(fd, 0, SEEK_SET) == -1)
        return NULL;
    buffer = malloc(sizeof(char) * (size + 1));
    if (!buffer)
        return NULL;
    if (read(fd, buffer, size) == -1) {
        free(buffer);
        return NULL;
    }
    buffer[size] = '\0';
    return buffer;
}
