/*
** EPITECH PROJECT, 2026
** init_dog
** File description:
** Initializes the dog for the classic gamemode
*/

#include "../include/my.h"

void init_dog(dog_t *dog)
{
    dog->rect.size = (sfVector2i){50, 50};
    dog->rect.position = (sfVector2i){0, 0};
    dog->texture = sfTexture_createFromFile("assets/sprites/dog.png", NULL);
    dog->sprite = sfSprite_create(dog->texture);
    sfSprite_setTextureRect(dog->sprite, dog->rect);
    sfSprite_setTexture(dog->sprite, dog->texture, NULL);
    dog->size = dog->rect.size;
    sfSprite_setScale(dog->sprite, (sfVector2f){3.5, 3.5});
    dog->scale = sfSprite_getScale(dog->sprite);
    sfSprite_setOrigin(dog->sprite,
        (sfVector2f){dog->size.x / 2, dog->size.y / 2});
    dog->pos = (sfVector2f){0, 720};
    dog->frame = 0;
    dog->animation_clock = sfClock_create();
    dog->wait_clock = sfClock_create();
    dog->movement_clock = sfClock_create();
    dog->state = DOG_UP;
}
