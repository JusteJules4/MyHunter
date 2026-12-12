/*
** EPITECH PROJECT, 2026
** stats
** File description:
** Displays stats
*/

#include "../include/my.h"

sfText *get_text(game_t *game, text_t *text)
{
    sfText *new_text = sfText_create(game->font);

    if (!new_text) {
        return (NULL);
    }
    sfText_setString(new_text, text->str);
    sfText_setPosition(new_text, text->position);
    sfText_setFillColor(new_text, text->color);
    sfText_setCharacterSize(new_text, text->size);
    return (new_text);
}

void get_parameters_stats_text(game_t *game)
{
    int offset = game->game_stats.display_perfect ? 30 : 0;
    sfFloatRect bounds;

    for (int i = 0; i < 3; i++) {
        game->text[i].size = 20;
        game->text[i].position = (sfVector2f){640, (30 * i) + offset};
        game->text[i].color = sfWhite;
        game->text[i].text = get_text(game, &game->text[i]);
        bounds = sfText_getLocalBounds(game->text[i].text);
        sfText_setOrigin(game->text[i].text,
            (sfVector2f){bounds.size.x / 2, bounds.size.y / 2});
        if (game->game_stats.display_perfect || i != 0)
            sfRenderWindow_drawText(game->window.render_window,
                game->text[i].text, NULL);
    }
}

int get_current_high_score(game_t *game)
{
    if (game->previous_state >= ROUND_ONE
        && game->previous_state <= ROUND_FIVE)
        return (game->game_stats.high_scores.high_classic);
    if (game->previous_state >= DOG_ROUND_ONE
        && game->previous_state <= DOG_ROUND_FIVE)
        return (game->game_stats.high_scores.high_dog);
    if (game->previous_state >= EXT_ROUND_ONE
        && game->previous_state <= EXT_ROUND_FIVE)
        return (game->game_stats.high_scores.high_ext);
    if (game->previous_state == INFINITE)
        return (game->game_stats.high_scores.high_infinite);
    return (0);
}

int display_score(game_t *game)
{
    char score_buffer[100];
    char high_score_buffer[100];
    int score = game->game_stats.current_score;
    char *sign = "";

    if (score < 0) {
        score = -score;
        sign = "-";
    }
    if (mini_sprintf(score_buffer, "score = %s%d", sign, score) == -1
        || mini_sprintf(high_score_buffer, "high score = %d",
            get_current_high_score(game)) == -1)
        return (84);
    game->text[0].str = "perfect score! +10000";
    game->text[1].str = score_buffer;
    game->text[2].str = high_score_buffer;
    get_parameters_stats_text(game);
    return (0);
}
