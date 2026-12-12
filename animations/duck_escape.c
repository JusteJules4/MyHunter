/*
** EPITECH PROJECT, 2026
** duck_fly
** File description:
** Animates a duck in a flying state
*/

#include "../include/my.h"

void dog_up(game_t *game)
{
    sfTime anim_elapsed = sfClock_getElapsedTime(game->dog.animation_clock);
    sfTime move_elapsed = sfClock_getElapsedTime(game->dog.movement_clock);

    if (game->dog.pos.y <= 455) {
        game->dog.state = DOG_WAIT;
        game->dog.pos.y = 456;
        sfClock_restart(game->dog.wait_clock);
    }
    if (sfTime_asSeconds(move_elapsed) > 0.05) {
        move_dog(game, 20);
        if (game->dog.state == DOG_UP && game->dog.pos.y == 600)
            sfSound_play(game->audio.sounds[SFX_MISSED]);
        sfClock_restart(game->dog.movement_clock);
    }
    if (sfTime_asSeconds(anim_elapsed) > 0.1) {
        animate_dog(game);
        sfClock_restart(game->dog.animation_clock);
    }
    sfRenderWindow_drawSprite(game->window.render_window,
        game->dog.sprite, NULL);
}

void duck_up(game_t *game)
{
    sfTime anim_elapsed = sfClock_getElapsedTime(game->duck.animation_clock);
    sfTime move_elapsed = sfClock_getElapsedTime(game->duck.movement_clock);

    game->duck.state = DUCK_UP;
    if (sfTime_asSeconds(anim_elapsed) >= 0.1) {
        game->duck.rect.position.x = 216
            + (game->duck.size.x * game->duck.frame);
        game->duck.frame = (game->duck.frame + 1) % 3;
        sfClock_restart(game->duck.animation_clock);
    }
    if (sfTime_asSeconds(move_elapsed) > 0.05) {
        game->duck.pos.y -= 20;
        sfSprite_setPosition(game->duck.sprite, game->duck.pos);
        sfClock_restart(game->duck.movement_clock);
    }
    restore_flash(game->duck.sprite, game->red_flash);
}

void escape_animation(game_t *game)
{
    if (game->duck.pos.y >= 0 - (game->duck.size.y * game->duck.scale.y)) {
        duck_up(game);
        return;
    }
    if (game->duck.pos.y < 0 - (game->duck.size.y * game->duck.scale.y)
        && game->duck.state != DUCK_ESCAPED) {
        sfSound_stop(game->audio.sounds[SFX_DUCK_FLAP]);
        game->duck.state = DUCK_ESCAPED;
    }
    if (game->dog.pos.y < 721)
        dog_up(game);
    else {
        if (game->duck.type != 5)
            game->game_stats.perfect_round = false;
        game->genocide = false;
        sfSprite_destroy(game->duck.sprite);
        sfTexture_destroy(game->duck.texture);
        sfClock_restart(game->game_stats.wait_clock);
        game->active_enemy = false;
    }
}
