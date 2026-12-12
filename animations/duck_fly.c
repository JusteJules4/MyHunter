/*
** EPITECH PROJECT, 2026
** duck_fly
** File description:
** Animates a duck in a flying state
*/

#include "../include/my.h"

void collision_handler(game_t *game)
{
    if ((game->duck.pos.x >= 1280 -
            ((game->duck.size.x * game->duck.scale.x) / 2)
            || game->duck.pos.x <= 0 +
            ((game->duck.size.x * game->duck.scale.x) / 2))
        && game->game_stats.bullets > 0) {
        game->duck.hor_direction *= -1;
        sfSprite_setScale(game->duck.sprite, (sfVector2f){
                sfSprite_getScale(game->duck.sprite).x * -1,
                game->duck.scale.y});
    }
    if ((game->duck.pos.y >= 475 || game->duck.pos.y <= game->duck.size.y)
        && game->game_stats.bullets > 0 && game->duck.on_board)
        game->duck.vert_direction *= -1;
}

void move_duck(game_t *game)
{
    sfTime elapsed = sfClock_getElapsedTime(game->duck.movement_clock);
    sfVector2f movement;

    if (game->duck.pos.y < 475)
        game->duck.on_board = true;
    if (sfTime_asSeconds(elapsed) >= 0.05) {
        collision_handler(game);
        movement.x = game->duck.hor_direction * game->duck.speed * 5;
        if (game->duck.state == DUCK_FAST)
            movement.y = game->duck.vert_direction * game->duck.speed * 3;
        else
            movement.y = game->duck.vert_direction * game->duck.speed * 1.5;
        game->duck.pos.x += movement.x;
        if (game->duck.speed < 0)
            game->duck.pos.y += movement.y;
        else
            game->duck.pos.y -= movement.y;
        sfSprite_setPosition(game->duck.sprite, game->duck.pos);
        sfClock_restart(game->duck.movement_clock);
    }
}

void animate_duck(game_t *game)
{
    sfTime anim_elapsed = sfClock_getElapsedTime(game->duck.animation_clock);
    float animation_time;

    if (game->duck.state == DUCK_FAST)
        animation_time = 0.07;
    else if (game->duck.type != 4)
        animation_time = 0.1;
    else
        animation_time = 0.25;
    if (sfTime_asSeconds(anim_elapsed) >= animation_time) {
        if (sfSound_getStatus(game->audio.sounds[SFX_DUCK_FLAP]) != sfPlaying)
            sfSound_play(game->audio.sounds[SFX_DUCK_FLAP]);
        game->duck.rect.position.x = game->duck.base
            + (game->duck.size.x * game->duck.frame);
        game->duck.frame = (game->duck.frame + 1) % 3;
        sfClock_restart(game->duck.animation_clock);
    }
    restore_flash(game->duck.sprite, game->red_flash);
}
