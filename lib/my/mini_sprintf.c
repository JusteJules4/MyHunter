/*
** EPITECH PROJECT, 2026
** mini_sprintf
** File description:
** Reproduces the sprintf function with %s and %d
*/

#include <stdarg.h>
#include "../../include/my.h"

void add_nbr_to_buffer(char *buffer, int *l, int n)
{
    int i = my_nbrlen(n) - 1;
    int total = my_nbrlen(n);

    if (n == 0) {
        buffer[*l] = '0';
        (*l)++;
        return;
    }
    if (n < 0) {
        buffer[*l] = '-';
        (*l)++;
        n = -n;
        total--;
    }
    while (n > 0) {
        buffer[(*l) + i] = n % 10 + '0';
        n /= 10;
        i--;
    }
    (*l) += total;
}

void add_str_to_buffer(char *buffer, int *l, char *str)
{
    int i = 0;

    while (str[i] != '\0') {
        buffer[*l] = str[i];
        (*l)++;
        i++;
    }
}

void find_format(const char specifier, va_list list, char *buffer, int *l)
{
    switch (specifier) {
        case 'd':
            add_nbr_to_buffer(buffer, l, va_arg(list, int));
            break;
        case 's':
            add_str_to_buffer(buffer, l, va_arg(list, char *));
            break;
        case '%':
            buffer[*l] = '%';
            (*l)++;
            break;
        default:
            buffer[*l] = '%';
            (*l)++;
            buffer[*l] = specifier;
            (*l)++;
            break;
    }
}

int mini_sprintf(char *buffer, const char *format, ...)
{
    va_list list;
    int l = 0;

    if (!format || !buffer)
        return (-1);
    va_start(list, format);
    for (int i = 0; format[i] != '\0'; i++) {
        if (format[i] == '%') {
            i++;
            find_format(format[i], list, buffer, &l);
        } else {
            buffer[l] = format[i];
            l++;
        }
    }
    buffer[l] = '\0';
    va_end(list);
    return (0);
}
