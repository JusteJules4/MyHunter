/*
** EPITECH PROJECT, 2026
** stats
** File description:
** Displays stats for the ducks
*/

#include <CSFML/Graphics.h>
#include "../include/my.h"

int game_data(game_t *game)
{
    sfText *round;
    sfText *current_score;
    sfText *max_score;
    sfText *enemies_nb;
    sfText *bullets;
    char *round_str;
    char *current_score_str;
    char *max_score_str;
    char *ducks_nb_str;
    char *bullets_str;

    round_str = get_str("round = ", game->state - 3);
    current_score_str = get_str("score = ", game->game_stats.current_score);
    max_score_str = get_str("high score = ", game->game_stats.max_score);
    ducks_nb_str = get_str("ducks shot = ", game->game_stats.enemies_shot);
    bullets_str = get_str("bullets = ", game->game_stats.bullets);
    round = get_text(game, round_str, 10, 'l');
    current_score = get_text(game, current_score_str, 40, 'l');
    max_score = get_text(game, max_score_str, 70, 'l');
    enemies_nb = get_text(game, ducks_nb_str, 100, 'l');
    bullets = get_text(game, bullets_str, 130, 'l');
    if (!round || !current_score || !max_score || !enemies_nb || !bullets)
        return (84);
    sfText_setCharacterSize(round, 20);
    sfText_setCharacterSize(current_score, 20);
    sfText_setCharacterSize(max_score, 20);
    sfText_setCharacterSize(enemies_nb, 20);
    sfText_setCharacterSize(bullets, 20);
    sfRenderWindow_drawText(game->window.render_window, round, NULL);
    sfRenderWindow_drawText(game->window.render_window, current_score, NULL);
    sfRenderWindow_drawText(game->window.render_window, max_score, NULL);
    sfRenderWindow_drawText(game->window.render_window, enemies_nb, NULL);
    sfRenderWindow_drawText(game->window.render_window, bullets, NULL);
    return (0);
}

void print_duck_stats(game_t *game)
{
    my_putstr("-------------\n");
    my_putstr("spawned duck:\n");
    my_putstr("- state: ");
    if (game->duck.state == DUCK_NORMAL)
        my_putstr("DUCK_NORMAL\n");
    else if (game->duck.state == DUCK_FAST)
        my_putstr("DUCK_FAST\n");
    else
        my_putstr("NULL\n");
    my_putstr("- color: ");
    if (game->duck.type == 1)
        my_putstr("black\n");
    if (game->duck.type == 2)
        my_putstr("blue\n");
    if (game->duck.type == 3)
        my_putstr("red\n");
    my_putstr("- speed: ");
    my_putnbr(game->duck.speed);
    my_putchar('.');
    my_putnbr((game->duck.speed - (int)game->duck.speed) * 10000);
    my_putchar('\n');
    my_putstr("- x position: ");
    my_putnbr(game->duck.pos.x);
    my_putchar('\n');
    my_putstr("- points: ");
    my_putnbr(game->duck.points);
    my_putchar('\n');
}