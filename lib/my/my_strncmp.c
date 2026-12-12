/*
** EPITECH PROJECT, 2026
** my_strncmp
** File description:
** Compares n characters of two strings, and returns 0 if they are equal,
** a positive value if the first string is greater than the second,
** or a negative value if the second string is greater than the first
*/

int my_strncmp(char const *s1, char const *s2, int n)
{
    int i = 0;

    while (i < n && s1[i] != '\0' && s1[i] == s2[i])
        i++;
    if (i == n)
        return (0);
    return (s1[i] - s2[i]);
}
