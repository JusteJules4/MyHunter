/*
** EPITECH PROJECT, 2026
** my_putstr
** File description:
** Displays the characters of a string
*/

#include "../../include/my.h"

int my_putstr(char const *str)
{
    int i = 0;

    while (str[i] != '\0') {
        my_putchar(str[i]);
        i++;
    }
    return (i);
}
