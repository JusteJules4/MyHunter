/*
** EPITECH PROJECT, 2026
** dog_revenge
** File description:
** Manages the dog revenge gamemode (shooting dogs)
*/

#include "../include/my.h"

static void play_bark(game_t *game)
{
    if (game->dog.pos.y > 650 && !game->audio.played[SFX_DOG_BARK]) {
        sfSound_play(game->audio.sounds[SFX_DOG_BARK]);
        game->audio.played[SFX_DOG_BARK] = true;
    }
}

void dog_loop(game_t *game)
{
    if (game->dog.state == DOG_JUMP) {
        play_bark(game);
        dog_jump(game);
    } else
        dog_enemy_up(game);
    sfSprite_setTextureRect(game->dog.sprite, game->dog.rect);
    sfSprite_setTexture(game->dog.sprite, game->dog.texture, NULL);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->dog.sprite, NULL);
}

void dog_update(game_t *game)
{
    if (game->game_stats.enemies_nb < 10) {
        spawn_dog_enemy(game);
        if (game->active_enemy) {
            game->audio.played[SFX_DOG_BARK] = false;
            game->game_stats.enemies_nb += 1;
            game->game_stats.bullets = 1;
        }
    } else {
        game->game_stats.perfect_round =
            game->game_stats.enemies_nb == game->game_stats.enemies_shot;
        game->previous_state = game->state;
        game->state = RESULTS;
        game->cutscene.state = LEVEL_END;
        if (game->game_stats.enemies_shot < game->game_stats.enemies_nb / 2)
            sfMusic_play(game->audio.music[MUSIC_GAME_OVER]);
        else
            sfMusic_play(game->audio.music[MUSIC_LEVEL_CLEAR]);
    }
}

int handle_dog_round(game_t *game)
{
    if (game->active_enemy) {
        if (game->dog.state != DOG_SHOT && game->dog.state != DOG_SHOT_DOWN) {
            dog_loop(game);
        } else {
            dog_shot(game);
        }
    } else {
        dog_update(game);
    }
    sfRenderWindow_drawSprite(game->window.render_window,
        game->background.sprite, NULL);
    if (game->dog.state == DOG_SHOT_DOWN && game->game_stats.enemies_shot > 0)
        sfRenderWindow_drawText(game->window.render_window,
            game->text[5].text, NULL);
    if (hud(game) == 84)
        return (84);
    display_cursor(game);
    return (0);
}

int dog_revenge(game_t *game)
{
    sfEvent event;

    sfRenderWindow_clear(game->window.render_window,
        sfColor_fromRGB(60, 188, 253));
    if (handle_dog_round(game) == 84)
        return (84);
    while (sfRenderWindow_pollEvent(game->window.render_window, &event))
        analyse_game_events(game, event);
    return (0);
}
