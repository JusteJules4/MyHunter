/*
** EPITECH PROJECT, 2026
** high_score
** File description:
** Handles the high score from stats.txt
*/

#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include "../include/my.h"

int write_new_score(high_scores_t *high_scores)
{
    int fd = open("stats.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    size_t bytes;
    char buffer[1000] = "";
    char *str[4] = {"classic", "dog", "extended", "infinite"};
    int high_score[4] = {high_scores->high_classic,
        high_scores->high_dog, high_scores->high_ext,
        high_scores->high_infinite};

    if (fd < 0)
        return (84);
    for (int i = 0; i < 4; i++) {
        if (mini_sprintf(buffer, "%s%s high score: %d\n",
                buffer, str[i], high_score[i]) == -1)
            return (84);
    }
    bytes = write(fd, buffer, my_strlen(buffer));
    if (bytes <= 0)
        return (84);
    close(fd);
    return (0);
}

int get_individual_high_score(FILE *fp, char *str)
{
    char *line = NULL;
    char buffer[100];
    size_t n = 0;
    ssize_t bytes = getline(&line, &n, fp);
    int i = 0;
    int j = 0;

    if (bytes <= 0)
        return (0);
    if (my_strncmp(str, line, my_strlen(str)) == 0) {
        i = my_strlen(str);
        while (line[i] != '\0' && line[i] >= '0' && line[i] <= '9') {
            buffer[j] = line[i];
            i++;
            j++;
        }
    }
    buffer[j] = '\0';
    free(line);
    return (my_getnbr(buffer));
}

int get_high_scores(game_stats_t *game_stats, FILE *fp)
{
    game_stats->high_scores.high_classic =
        get_individual_high_score(fp, "classic high score: ");
    game_stats->high_scores.high_dog =
        get_individual_high_score(fp, "dog high score: ");
    game_stats->high_scores.high_ext =
        get_individual_high_score(fp, "extended high score: ");
    game_stats->high_scores.high_infinite =
        get_individual_high_score(fp, "infinite high score: ");
    return (0);
}
