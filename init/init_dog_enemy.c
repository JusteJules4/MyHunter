/*
** EPITECH PROJECT, 2026
** init_dog_enemy
** File description:
** Initializes dogs for the dog revenge gamemode
*/

#include <time.h>
#include <stdlib.h>
#include "../include/my.h"

static void dog_points(game_t *game)
{
    if (game->dog.state == DOG_UP)
        game->dog.points = 500;
    else
        game->dog.points = 1000;
}

static void dog_type(game_t *game)
{
    int random_type = 1 + (rand() % 10);
    int probs[5] = {4, 6, 8, 9, 9};

    if (random_type <= probs[game->state - 10]) {
        game->dog.type = 1;
        game->dog.state = DOG_JUMP;
        game->dog.rect.size = (sfVector2i){55, 55};
        game->dog.rect.position = (sfVector2i){385, 0};
        game->dog.texture =
            sfTexture_createFromFile("assets/sprites/dog_intro.png", NULL);
        game->dog.jump_height = (rand() % 300) + 350;
    } else {
        game->dog.type = 2;
        game->dog.state = DOG_UP;
        game->dog.rect.size = (sfVector2i){50, 50};
        game->dog.rect.position = (sfVector2i){0, 0};
        game->dog.texture =
            sfTexture_createFromFile("assets/sprites/dog.png", NULL);
    }
}

static void dog_position(game_t *game)
{
    game->dog.direction = 1;
    game->dog.pos = (sfVector2f){100 + (rand() % 1000), 700};
    if (game->dog.type == 1 && game->dog.pos.x > 640) {
        game->dog.direction = -1;
        sfSprite_setScale(game->dog.sprite, (sfVector2f){-3.5, 3.5});
    }
}

void init_dog_enemy(game_t *game)
{
    dog_type(game);
    game->dog.sprite = sfSprite_create(game->dog.texture);
    game->dog.size = game->dog.rect.size;
    sfSprite_setOrigin(game->dog.sprite,
        (sfVector2f){game->dog.size.x / 2, game->dog.size.y / 2});
    sfSprite_setScale(game->dog.sprite, (sfVector2f){3.5, 3.5});
    game->dog.scale = sfSprite_getScale(game->dog.sprite);
    dog_position(game);
    game->dog.base = game->dog.pos;
    sfSprite_setPosition(game->dog.sprite, game->dog.pos);
    dog_points(game);
    game->dog.time = 2.0 - (float)(game->state - 10) / 4.0f;
    game->dog.frame = 0;
    game->dog.animation_clock = sfClock_create();
    game->dog.movement_clock = sfClock_create();
    game->dog.wait_clock = sfClock_create();
}

void spawn_dog_enemy(game_t *game)
{
    sfTime elapsed = sfClock_getElapsedTime(game->game_stats.wait_clock);
    float wait = ((float)rand() / ((float)RAND_MAX / 2) + 1.0);

    if (sfTime_asSeconds(elapsed) >= wait) {
        init_dog_enemy(game);
        sfClock_restart(game->game_stats.wait_clock);
        game->active_enemy = true;
    }
}
