/*
** EPITECH PROJECT, 2026
** init_intro_cutscene
** File description:
** Initializes the intro cutscene
*/

#include "../include/my.h"

void init_cutscene_dog(dog_t *dog)
{
    dog->rect = (sfIntRect){{0, 0}, {55, 55}};
    dog->texture =
        sfTexture_createFromFile("assets/sprites/dog_intro.png", NULL);
    dog->sprite = sfSprite_create(dog->texture);
    sfSprite_setTextureRect(dog->sprite, dog->rect);
    dog->size = dog->rect.size;
    sfSprite_setScale(dog->sprite, (sfVector2f){3.5, 3.5});
    dog->scale = sfSprite_getScale(dog->sprite);
    sfSprite_setOrigin(dog->sprite,
        (sfVector2f){dog->size.x / 2, dog->size.y / 2});
    dog->pos = (sfVector2f){130, 565};
    sfSprite_setPosition(dog->sprite, dog->pos);
    dog->base = (sfVector2f){500, 565};
    dog->time = 1.5;
    dog->jump_height = 250;
    dog->direction = 1;
    dog->frame = 0;
    dog->animation_clock = sfClock_create();
    dog->wait_clock = sfClock_create();
    dog->movement_clock = sfClock_create();
}

void init_intro_cutscene(game_t *game)
{
    init_cutscene_dog(&game->cutscene.cutscene_dog);
    game->cutscene.count = 0;
    game->cutscene.dog_state = WALK_1;
    game->cutscene.state = NONE;
}
