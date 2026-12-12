/*
** EPITECH PROJECT, 2026
** hud
** File description:
** Manages the hud
*/

#include <stdlib.h>
#include <unistd.h>
#include "../include/my.h"

void get_zero_buffer(char *zero_buffer, int score)
{
    int len = 7 - my_nbrlen(score);
    int i = 0;

    if (score < 0) {
        len++;
        zero_buffer[i] = '-';
        i++;
    }
    while (i < len) {
        zero_buffer[i] = '0';
        i++;
    }
    zero_buffer[i] = '\0';
}

int score_hud(game_t *game)
{
    char buffer[8];
    char zero_buffer[8];
    int score = game->game_stats.current_score;
    sfFloatRect bounds;

    get_zero_buffer(zero_buffer, score);
    if (score < 0)
        score = -score;
    if (mini_sprintf(buffer, "%s%d",
            zero_buffer, score) == -1)
        return (84);
    game->hud.score.str = buffer;
    game->hud.score.color = sfWhite;
    game->hud.score.position = (sfVector2f){1150, 647};
    game->hud.score.size = 25;
    game->hud.score.text = get_text(game, &game->hud.score);
    bounds = sfText_getLocalBounds(game->hud.score.text);
    sfText_setOrigin(game->hud.score.text,
        (sfVector2f){bounds.size.x, bounds.size.y});
    return (0);
}

int hud(game_t *game)
{
    if (score_hud(game) == 84)
        return (84);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->hud.sprite, NULL);
    game->hud.cache_rect.size.x = (3 - game->game_stats.bullets) * 23;
    sfSprite_setTextureRect(game->hud.cache_sprite, game->hud.cache_rect);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->hud.cache_sprite, NULL);
    sfRenderWindow_drawText(game->window.render_window,
        game->hud.score.text, NULL);
    return (0);
}

void init_hud_cache(hud_t *hud)
{
    sfFloatRect bounds;

    hud->cache_texture =
        sfTexture_createFromFile("assets/sprites/hud_cache.png", NULL);
    hud->cache_sprite = sfSprite_create(hud->cache_texture);
    bounds = sfSprite_getLocalBounds(hud->cache_sprite);
    sfSprite_setOrigin(hud->cache_sprite,
        (sfVector2f){bounds.size.x / 2, bounds.size.y / 2});
    sfSprite_setPosition(hud->cache_sprite, (sfVector2f){175, 635});
    sfSprite_setScale(hud->cache_sprite, (sfVector2f){-1.5, 1.5});
    hud->cache_rect.position = (sfVector2i){0, 0};
    hud->cache_rect.size = (sfVector2i){69, 24};
    sfSprite_setTextureRect(hud->cache_sprite, hud->cache_rect);
}

void init_hud(hud_t *hud)
{
    sfFloatRect bounds;

    hud->texture =
        sfTexture_createFromFile("assets/sprites/hud.png", NULL);
    hud->sprite = sfSprite_create(hud->texture);
    bounds = sfSprite_getLocalBounds(hud->sprite);
    sfSprite_setOrigin(hud->sprite,
        (sfVector2f){bounds.size.x / 2, bounds.size.y / 2});
    sfSprite_setPosition(hud->sprite, (sfVector2f){640, 650});
    sfSprite_setScale(hud->sprite, (sfVector2f){1.5, 1.5});
    hud->score.text = NULL;
    init_hud_cache(hud);
}
