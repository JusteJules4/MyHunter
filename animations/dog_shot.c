/*
** EPITECH PROJECT, 2026
** dog_shot
** File description:
** Animates the dog when shot
*/

#include "../include/my.h"

static void score_text(game_t *game)
{
    char buffer[5];
    sfFloatRect bounds;

    if (mini_sprintf(buffer, "%d", game->dog.points) == -1)
        return;
    (game->text[5]).str = buffer;
    (game->text[5]).position = game->dog.pos;
    (game->text[5]).color = sfWhite;
    (game->text[5]).size = 20;
    (game->text[5]).text = get_text(game, &game->text[5]);
    bounds = sfText_getLocalBounds(game->text[5].text);
    sfText_setOrigin(game->text[5].text,
        (sfVector2f){bounds.size.x / 2, bounds.size.y / 2});
}

void move_dog_shot(game_t *game)
{
    sfTime move_elapsed = sfClock_getElapsedTime(game->dog.movement_clock);
    int movement = game->dog.type == 1 ? 15 : 10;

    if (game->dog.state == DOG_SHOT && game->dog.pos.y != 455
        && (game->dog.type == 2 || game->cutscene.state == DOG)) {
        game->dog.pos.y = 455;
        sfSprite_setPosition(game->dog.sprite, game->dog.pos);
    }
    if (sfTime_asSeconds(move_elapsed) >= 0.05
        && game->dog.state == DOG_SHOT_DOWN) {
        game->dog.pos.y += movement;
        sfSprite_setPosition(game->dog.sprite, game->dog.pos);
        sfClock_restart(game->dog.movement_clock);
    }
}

void dog_shot_still(game_t *game)
{
    sfTime wait_elapsed = sfClock_getElapsedTime(game->dog.wait_clock);

    restore_flash(game->dog.sprite, game->red_flash);
    if ((sfTime_asSeconds(wait_elapsed) >= 0.5
            && game->dog.state != DOG_SHOT_DOWN)
        || (game->dog.state == DOG_SHOT && game->dog.type == 1)) {
        score_text(game);
        game->game_stats.enemies_shot += 1;
        game->game_stats.current_score += game->dog.points;
        game->dog.state = DOG_SHOT_DOWN;
        sfSound_play(game->audio.sounds[SFX_FALL]);
        sfClock_restart(game->dog.wait_clock);
    }
}

void terminate_animation(game_t *game)
{
    sfClock_restart(game->game_stats.wait_clock);
    game->active_enemy = false;
    sfSound_stop(game->audio.sounds[SFX_FALL]);
    sfSound_play(game->audio.sounds[SFX_DROP]);
    sfSprite_destroy(game->dog.sprite);
    sfTexture_destroy(game->dog.texture);
    sfClock_destroy(game->dog.wait_clock);
    sfClock_destroy(game->dog.movement_clock);
    sfClock_destroy(game->dog.animation_clock);
}

void dog_shot(game_t *game)
{
    if (game->dog.pos.y >= 720) {
        terminate_animation(game);
        return;
    }
    dog_shot_still(game);
    move_dog_shot(game);
    if (game->dog.type == 1) {
        sfSprite_setScale(game->dog.sprite,
            (sfVector2f){sfSprite_getScale(game->dog.sprite).x, -3.5});
        sfSprite_setRotation(game->dog.sprite,
            15 * (sfSprite_getScale(game->dog.sprite).x / 3.5));
    } else {
        game->dog.rect.position.x = 150;
        sfSprite_setTextureRect(game->dog.sprite, game->dog.rect);
    }
    sfRenderWindow_drawSprite(game->window.render_window,
        game->dog.sprite, NULL);
}
