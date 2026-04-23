/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-robotfactory-2
** File description:
** read_file
*/
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>

char *read_file(int fd)
{
    struct stat st;
    char *buffer = NULL;

    if (fd == -1)
        return NULL;
    if (fstat(fd, &st) == -1)
        return NULL;
    buffer = malloc(sizeof(char) * (st.st_size + 1));
    if (!buffer)
        return NULL;
    if (read(fd, buffer, st.st_size) == -1) {
        free(buffer);
        return NULL;
    }
    buffer[st.st_size] = '\0';
    return buffer;
}
