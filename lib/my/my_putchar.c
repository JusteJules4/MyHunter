/*
** EPITECH PROJECT, 2026
** my_putchar
** File description:
** Displays a character given
*/

#include <unistd.h>

void my_putchar(char c)
{
    write(1, &c, 1);
}
