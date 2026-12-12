/*
** EPITECH PROJECT, 2026
** my_putnbr
** File description:
** Displays the number given as a parameter
*/

#include "../../include/my.h"

static void print(int n)
{
    if (n < 0) {
        my_putchar('-');
        n = -n;
    }
    if (n / 10)
        print(n / 10);
    my_putchar(n % 10 + '0');
}

int my_putnbr(int nb)
{
    print(nb);
    return (0);
}
