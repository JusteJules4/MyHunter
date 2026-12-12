/*
** EPITECH PROJECT, 2026
** dog
** File description:
** Handles the cutscene for the dog when shot
*/

#include "../include/my.h"

void start_dog_revenge(game_t *game)
{
    game->state = DOG_ROUND_ONE;
    game->cutscene.state = NONE;
    game->active_enemy = false;
    game->game_stats.current_score = 0;
    game->game_stats.enemies_nb = 0;
    game->game_stats.enemies_shot = 0;
    game->game_stats.perfect_round = true;
    sfClock_restart(game->game_stats.wait_clock);
}

static void events_handler(game_t *game)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(game->window.render_window, &event)) {
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeySpace) {
            sfSound_stop(game->audio.sounds[SFX_ZAPPER_GUN]);
            start_dog_revenge(game);
            game->dog.pos.y = 720;
        }
        if (event.type == sfEvtClosed)
            close_game(game);
    }
}

void dog_shot_cutscene(game_t *game)
{
    sfTime wait_elapsed = sfClock_getElapsedTime(game->dog.wait_clock);

    if (game->dog.pos.y >= 720) {
        start_dog_revenge(game);
        return;
    }
    move_dog_shot(game);
    restore_flash(game->dog.sprite, game->red_flash);
    if (sfTime_asSeconds(wait_elapsed) >= 3.0) {
        game->dog.state = DOG_SHOT_DOWN;
        sfClock_restart(game->dog.wait_clock);
    }
    game->dog.rect.position.x = 150;
    sfSprite_setTextureRect(game->dog.sprite, game->dog.rect);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->dog.sprite, NULL);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->background.sprite, NULL);
    events_handler(game);
}
