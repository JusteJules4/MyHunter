/*
** EPITECH PROJECT, 2026
** classic_round
** File description:
** Manages the classic rounds (shooting ducks)
*/

#include <stdlib.h>
#include <unistd.h>
#include "../include/my.h"

static void play_quack(game_t *game)
{
    if ((11.5f - (game->state - 4) * 1.5) - game->duck.remaining_time > 0.5
        && !game->audio.played[SFX_DUCK_QUACK]) {
        sfSound_play(game->audio.sounds[SFX_DUCK_QUACK]);
        game->audio.played[SFX_DUCK_QUACK] = true;
    }
}

void classic_loop(game_t *game)
{
    sfTime elapsed = sfClock_getElapsedTime(game->duck.time_on_screen);
    int mul = game->state <= ROUND_FIVE ? game->state - 4 : game->state - 14;

    game->duck.remaining_time = 11.5f - mul * 1.5 - sfTime_asSeconds(elapsed);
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

void classic_update(game_t *game)
{
    if (game->game_stats.enemies_nb < 10) {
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
        if (game->game_stats.enemies_shot < game->game_stats.enemies_nb / 2)
            sfMusic_play(game->audio.music[MUSIC_GAME_OVER]);
        else
            sfMusic_play(game->audio.music[MUSIC_LEVEL_CLEAR]);
    }
}

int handle_classic_round(game_t *game)
{
    if (game->active_enemy) {
        if (game->duck.state != DUCK_DEAD && game->duck.state != DUCK_SHOT
            && game->duck.state != DUCK_DOWN)
            classic_loop(game);
        else
            shot_animation(game);
    } else {
        classic_update(game);
    }
    if (game->game_stats.bullets < 2)
        game->genocide = false;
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

void cutscene_handler(game_t *game)
{
    if (game->cutscene.state == LEVEL_START_LONG
        || game->cutscene.state == LEVEL_START_SHORT) {
        level_start(game);
    } else if (game->cutscene.state == DOG) {
        sfSound_stop(game->audio.sounds[SFX_DUCK_CAUGHT]);
        dog_shot_cutscene(game);
    }
}

int classic_round(game_t *game)
{
    sfEvent event;

    sfRenderWindow_clear(game->window.render_window,
        sfColor_fromRGB(60, 188, 253));
    if (game->cutscene.state != NONE)
        cutscene_handler(game);
    else if (handle_classic_round(game) == 84)
        return (84);
    while (sfRenderWindow_pollEvent(game->window.render_window, &event))
        analyse_game_events(game, event);
    return (0);
}
