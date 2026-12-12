/*
** EPITECH PROJECT, 2026
** dog_up
** File description:
** Animates a dog going up then down
*/

#include "../include/my.h"


void move_dog_jump(dog_t *dog, int x_movement)
{
    float elapsed = sfTime_asSeconds(
        sfClock_getElapsedTime(dog->animation_clock));
    float duration = dog->time;
    float height = dog->jump_height;
    float progress = elapsed / duration;

    if (progress > 1)
        progress = 1;
    dog->pos.x = dog->base.x + x_movement * elapsed * dog->direction;
    dog->pos.y = dog->base.y - 4 * height * progress * (1 - progress);
    sfSprite_setPosition(dog->sprite, dog->pos);
}

void animate_dog_jump(dog_t *dog)
{
    sfTime anim_elapsed = sfClock_getElapsedTime(dog->animation_clock);

    if (sfTime_asSeconds(anim_elapsed) < (dog->time / 2.0f))
        dog->rect.position.x = 385;
    else
        dog->rect.position.x = 440;
    sfSprite_setTextureRect(dog->sprite, dog->rect);
}

void dog_jump(game_t *game)
{
    sfTime anim_elapsed = sfClock_getElapsedTime(game->dog.animation_clock);

    if (sfTime_asSeconds(anim_elapsed) >= game->dog.time) {
        sfClock_restart(game->game_stats.wait_clock);
        game->active_enemy = false;
        return;
    }
    move_dog_jump(&game->dog, 400);
    animate_dog_jump(&game->dog);
}
