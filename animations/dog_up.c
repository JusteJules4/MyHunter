/*
** EPITECH PROJECT, 2026
** dog_up
** File description:
** Animates a dog going up then down
*/

#include "../include/my.h"

static void wait_dog(game_t *game)
{
    sfTime wait_elapsed = sfClock_getElapsedTime(game->dog.wait_clock);
    float wait;

    if (game->state >= DOG_ROUND_ONE && game->state <= DOG_ROUND_FIVE)
        wait = 0.35 - ((game->state - 10) * 0.05);
    else
        wait = 0.5;
    if (sfTime_asSeconds(wait_elapsed) > wait) {
        game->dog.state = DOG_DOWN;
        sfClock_restart(game->dog.wait_clock);
    }
}

void move_dog(game_t *game, int y_value_down)
{
    if (!(game->state >= DOG_ROUND_ONE && game->state <= DOG_ROUND_FIVE))
        game->dog.pos.x = get_position(game->duck.pos.x);
    if (game->dog.state == DOG_UP)
        game->dog.pos.y -= 15;
    else if (game->dog.state == DOG_WAIT) {
        wait_dog(game);
    } else
        game->dog.pos.y += y_value_down;
    sfSprite_setPosition(game->dog.sprite, game->dog.pos);
}

void animate_dog(game_t *game)
{
    sfTime anim_elapsed = sfClock_getElapsedTime(game->dog.animation_clock);

    if (sfTime_asSeconds(anim_elapsed) > 0.1) {
        game->dog.rect.position.x = game->dog.size.x * game->dog.frame;
        game->dog.frame = (game->dog.frame + 1) % 2;
        sfSprite_setTextureRect(game->dog.sprite, game->dog.rect);
        sfClock_restart(game->dog.animation_clock);
    }
}

void dog_enemy_up(game_t *game)
{
    sfTime move_elapsed = sfClock_getElapsedTime(game->dog.movement_clock);

    if (game->dog.pos.y >= 720) {
        sfClock_restart(game->game_stats.wait_clock);
        game->active_enemy = false;
        return;
    }
    if (game->dog.pos.y <= 455) {
        game->dog.state = DOG_WAIT;
        game->dog.pos.y = 456;
        sfClock_restart(game->dog.wait_clock);
    }
    if (sfTime_asSeconds(move_elapsed) > 0.05) {
        move_dog(game, 20);
        sfClock_restart(game->dog.movement_clock);
    }
    animate_dog(game);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->dog.sprite, NULL);
}
