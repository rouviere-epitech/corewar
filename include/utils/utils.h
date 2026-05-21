/*
** EPITECH PROJECT, 2026
** utils.h
** File description:
** Utils functions
*/
#ifndef UTILS_H_
    #define UTILS_H_
    #include <stddef.h>
    #include "main.h"

status_t display_too_few_arguments(void);
status_t display_usage(void);
status_t display_usage_error(void);
int swap_endian(int n);
size_t my_strlen(const char *str);
int my_putstr(const char *str);
int my_putstr_error(const char *str);
int my_strcmp(const char *s1, const char *s2);
char *read_file(int fd);
int my_atoi(const char *str);
status_t my_str_to_int(char *str, int *value);
int my_strncmp(const char *s1, const char *s2, size_t n);
char *my_strcpy(char *dest, char const *src);
int my_put_nbr(int nb);
char *my_strdup(const char *str);

#endif /* !UTILS_H_ */
