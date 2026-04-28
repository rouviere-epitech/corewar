/*
** EPITECH PROJECT, 2026
** process_destroy.c
** File description:
** Destroys a process and frees its resources
*/
#include <stdlib.h>
#include "arena/process.h"

void process_destroy(process_t *process)
{
    if (process == NULL)
        return;
    free(process);
}
