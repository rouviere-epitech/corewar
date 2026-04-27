/*
** EPITECH PROJECT, 2026
** utils.h
** File description:
** Utils functions
*/
#ifndef UTILS_H_
    #define UTILS_H_
    #include <stddef.h>

size_t my_strlen(const char *str);
int my_putstr(const char *str);
int my_strcmp(const char *s1, const char *s2);
int open_file(const char *filename);
char *read_file(int fd);
int my_atoi(const char *str);
int my_strncmp(const char *s1, const char *s2, size_t n);
char *my_strndup(const char *str, size_t n);
char *my_strdup(const char *str);
char *my_strcpy(char *dest, char const *src);
int my_put_nbr(int nb);

#endif /* !UTILS_H_ */
