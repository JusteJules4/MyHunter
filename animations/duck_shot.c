/*
** EPITECH PROJECT, 2026
** duck_shot
** File description:
** Animates a duck when shot
*/

#include "../include/my.h"

static void score_text(game_t *game)
{
    sfFloatRect bounds;

    (game->text[5]).str = game->duck.points_str;
    (game->text[5]).position = game->duck.pos;
    (game->text[5]).color = sfWhite;
    (game->text[5]).size = 20;
    (game->text[5]).text = get_text(game, &game->text[5]);
    bounds = sfText_getLocalBounds(game->text[5].text);
    sfText_setOrigin(game->text[5].text,
        (sfVector2f){bounds.size.x / 2, bounds.size.y / 2});
}

static void duck_shot_still(game_t *game)
{
    sfTime anim_elapsed = sfClock_getElapsedTime(game->duck.animation_clock);

    game->duck.rect.position.x = 324;
    sfSprite_setTextureRect(game->duck.sprite, game->duck.rect);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->duck.sprite, NULL);
    if (sfTime_asSeconds(anim_elapsed) >= 0.5) {
        sfClock_restart(game->duck.animation_clock);
        score_text(game);
        game->game_stats.enemies_shot += 1;
        game->duck.state = DUCK_DOWN;
        sfSound_play(game->audio.sounds[SFX_FALL]);
    }
    restore_flash(game->duck.sprite, game->red_flash);
}

void move_duck_death(duck_t *duck)
{
    sfTime elapsed = sfClock_getElapsedTime(duck->animation_clock);

    if (sfTime_asSeconds(elapsed) > 0.05) {
        duck->frame = (duck->frame + 1) % 2;
        duck->rect.position.x = 360 + (duck->size.x * duck->frame);
        duck->pos.y += 20;
        sfSprite_setPosition(duck->sprite, duck->pos);
        sfSprite_setTextureRect(duck->sprite, duck->rect);
        sfClock_restart(duck->animation_clock);
    }
}

int get_position(int position)
{
    if (position < 300)
        return (300);
    if (position > 650 && position < 800)
        return (650);
    if (position > 800 && position < 950)
        return (950);
    if (position > 1200)
        return (1200);
    return (position);
}

void move_dog_victory(game_t *game)
{
    sfTime move_elapsed = sfClock_getElapsedTime(game->dog.movement_clock);

    game->dog.rect.position = (sfVector2i){100, 0};
    sfSprite_setTextureRect(game->dog.sprite, game->dog.rect);
    if (game->dog.pos.y <= 455) {
        game->dog.state = DOG_WAIT;
        game->dog.pos.y = 456;
        sfClock_restart(game->dog.wait_clock);
    }
    if (sfTime_asSeconds(move_elapsed) > 0.05) {
        move_dog(game, 20);
        if (game->dog.state == DOG_UP && game->dog.pos.y == 600)
            sfSound_play(game->audio.sounds[SFX_DUCK_CAUGHT]);
        sfClock_restart(game->dog.movement_clock);
    }
    sfRenderWindow_drawSprite(game->window.render_window,
        game->dog.sprite, NULL);
}

int handle_duck_shot(game_t *game)
{
    if (game->duck.state == DUCK_SHOT) {
        duck_shot_still(game);
        return (0);
    }
    if (game->duck.state != DUCK_DEAD) {
        if (game->duck.pos.y <= 720) {
            move_duck_death(&game->duck);
            sfRenderWindow_drawSprite(game->window.render_window,
                game->duck.sprite, NULL);
            return (0);
        } else {
            sfSound_stop(game->audio.sounds[SFX_FALL]);
            sfSound_play(game->audio.sounds[SFX_DROP]);
            game->duck.state = DUCK_DEAD;
        }
    }
    return (1);
}

void shot_animation(game_t *game)
{
    if (handle_duck_shot(game) == 0)
        return;
    if (game->dog.pos.y <= 720) {
        move_dog_victory(game);
        return;
    }
    if (game->duck.type == 5)
        game->game_stats.perfect_round = false;
    sfSprite_destroy(game->duck.sprite);
    sfTexture_destroy(game->duck.texture);
    sfClock_destroy(game->duck.animation_clock);
    sfClock_destroy(game->duck.movement_clock);
    sfClock_destroy(game->duck.time_on_screen);
    sfText_destroy(game->text[5].text);
    sfClock_restart(game->game_stats.wait_clock);
    game->active_enemy = false;
}
