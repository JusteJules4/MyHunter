/*
** EPITECH PROJECT, 2026
** classic_infinite
** File description:
** Manages a classic game (shooting ducks) in infinite mode
*/

#include <stdlib.h>
#include <unistd.h>
#include "../include/my.h"

static void play_quack(game_t *game)
{
    if (8.0f - game->duck.remaining_time > 0.5
        && !game->audio.played[SFX_DUCK_QUACK]) {
        sfSound_play(game->audio.sounds[SFX_DUCK_QUACK]);
        game->audio.played[SFX_DUCK_QUACK] = true;
    }
}

void infinite_loop(game_t *game)
{
    sfTime elapsed = sfClock_getElapsedTime(game->duck.time_on_screen);

    game->duck.remaining_time = 8.0f - sfTime_asSeconds(elapsed);
    if (game->game_stats.bullets > 0 && game->duck.remaining_time > 0) {
        play_quack(game);
        animate_duck(game);
        move_duck(game);
    } else {
        escape_animation(game);
        if (!game->active_enemy)
            return;
    }
    sfSprite_setTextureRect(game->duck.sprite, game->duck.rect);
    sfSprite_setTexture(game->duck.sprite, game->duck.texture, NULL);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->duck.sprite, NULL);
}

void infinite_update(game_t *game)
{
    if (game->game_stats.perfect_round) {
        spawn_duck(game);
        if (game->active_enemy) {
            game->audio.played[SFX_DUCK_QUACK] = false;
            game->duck.remaining_time = 11.5f - (game->state - 4) * 1.5;
            game->game_stats.enemies_nb += 1;
            game->game_stats.bullets = 3;
            game->dog.pos = (sfVector2f){0, 720};
            game->dog.state = DOG_UP;
        }
    } else {
        game->previous_state = game->state;
        game->state = RESULTS;
        game->cutscene.state = LEVEL_END;
        sfMusic_play(game->audio.music[MUSIC_LEVEL_CLEAR]);
    }
}

int handle_infinite_round(game_t *game)
{
    if (game->active_enemy) {
        if (game->duck.state != DUCK_DEAD && game->duck.state != DUCK_SHOT
            && game->duck.state != DUCK_DOWN)
            infinite_loop(game);
        else
            shot_animation(game);
    } else {
        infinite_update(game);
    }
    sfRenderWindow_drawSprite(game->window.render_window,
        game->background.sprite, NULL);
    if (game->duck.state == DUCK_DOWN)
        sfRenderWindow_drawText(game->window.render_window,
            game->text[5].text, NULL);
    if (hud(game) == 84)
        return (84);
    display_cursor(game);
    return (0);
}

int infinite_round(game_t *game)
{
    sfEvent event;

    sfRenderWindow_clear(game->window.render_window,
        sfColor_fromRGB(60, 188, 253));
    if (handle_infinite_round(game) == 84)
        return (84);
    while (sfRenderWindow_pollEvent(game->window.render_window, &event))
        analyse_game_events(game, event);
    return (0);
}
