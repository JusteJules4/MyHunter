/*
** EPITECH PROJECT, 2026
** my_getnbr
** File description:
** Returns the number sent to the function as a string
*/

int my_getnbr(char const *str)
{
    long result = 0;
    int i = 0;
    int sign = 1;

    while (str[i] == '+' || str[i] == '-') {
        if (str[i] == '-') {
            sign *= -1;
        }
        i++;
    }
    while (str[i] >= '0' && str[i] <= '9') {
        result = result * 10 + str[i] - '0';
        i++;
    }
    result *= sign;
    if (result > 2147483647 || result < -2147483648)
        return (0);
    return ((int)result);
}
