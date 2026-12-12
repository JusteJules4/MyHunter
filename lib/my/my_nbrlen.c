/*
** EPITECH PROJECT, 2026
** my_nbrlen
** File description:
** Returns the length of a number
*/


int my_nbrlen(long n)
{
    int len = 0;

    if (n < 0) {
        n = -n;
        len++;
    }
    if (n >= 10)
        len += my_nbrlen(n / 10);
    len++;
    return (len);
}
