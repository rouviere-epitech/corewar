/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-corewar-2
** File description:
** my_put_nbr
*/

#include <unistd.h>

int my_put_nbr(int nb)
{
    char digit = 0;

    if (nb < 0) {
        if (write(1, "-", 1) < 0)
            return -1;
        nb = -nb;
    }
    if (nb >= 10) {
        if (my_put_nbr(nb / 10) == -1)
            return -1;
    }
    digit = (nb % 10) + '0';
    if (write(1, &digit, 1) < 0)
        return -1;
    return 0;
}
