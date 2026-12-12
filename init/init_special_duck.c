/*
** EPITECH PROJECT, 2026
** init_special_duck
** File description:
** Initializes special ducks for the extended gamemode
*/

#include <time.h>
#include <stdlib.h>
#include "../include/my.h"

static void duck_points(game_t *game, char **points, int bonus)
{
    if (game->duck.type == 1
        || (game->duck.type == 2 && game->duck.state == DUCK_NORMAL)) {
        game->duck.points = 500 + bonus;
        game->duck.points_str = points[0];
    } else if (game->duck.type == 2) {
        game->duck.points = 1000 + bonus;
        game->duck.points_str = points[1];
    }
    if (game->duck.type == 3) {
        game->duck.points = 1500 + bonus;
        game->duck.points_str = points[2];
    }
    if (game->duck.type == 4) {
        game->duck.points = 250 + (bonus / 3);
        game->duck.points_str = points[3];
    }
    if (game->duck.type == 5) {
        game->duck.points = -200 - bonus;
        game->duck.points_str = points[4];
    }
}

static void duck_points_handler(game_t *game)
{
    char *points_start[5] = {"500", "1000", "1500", "250", "-200"};
    char *points_end[5] = {"800", "1300", "1800", "350", "-500"};

    if (game->state == EXT_ROUND_FOUR || game->state == EXT_ROUND_FIVE)
        duck_points(game, points_end, 300);
    else
        duck_points(game, points_start, 0);
}

static void duck_orientation(game_t *game)
{
    int random_orient = 1 + (rand() % 10);
    int probs[5] = {4, 6, 8, 9, 9};

    if ((random_orient <= probs[game->state - 15] && game->duck.type != 4)
        || game->duck.type == 5) {
        game->duck.state = DUCK_FAST;
        game->duck.rect.position = (sfVector2i){0, 0};
        game->duck.base = 0;
        game->duck.speed *= 1.15;
    } else {
        game->duck.state = DUCK_NORMAL;
        game->duck.base = 108;
    }
}

static void duck_position(game_t *game)
{
    int random_dir = 1 + (rand() % 10);

    game->duck.hor_direction = 1;
    game->duck.vert_direction = 1;
    if (random_dir <= 6) {
        game->duck.hor_direction = -1;
        sfSprite_setScale(game->duck.sprite,
            (sfVector2f){game->duck.scale.x * -1, game->duck.scale.y});
        game->duck.pos = (sfVector2f){800 + (rand() % 300), 600};
    } else
        game->duck.pos = (sfVector2f){150 + (rand() % 400), 600};
}

static void duck_speed(game_t *game)
{
    float min = 5.0;
    float max;

    if (game->duck.type == 2)
        min = 6.5;
    if (game->duck.type == 3)
        min = 8.0;
    if (game->duck.type == 4)
        min = 3.5;
    if (game->duck.type == 5)
        min = 9.5;
    max = min + 1.5;
    game->duck.speed = min +
        ((float)rand() / RAND_MAX) * (max - min) + ((game->state - 14) / 2);
}

static void duck_texture_file(game_t *game)
{
    if (game->duck.type == 1)
        game->duck.texture =
            sfTexture_createFromFile("assets/sprites/duck_black.png", NULL);
    if (game->duck.type == 2)
        game->duck.texture =
            sfTexture_createFromFile("assets/sprites/duck_blue.png", NULL);
    if (game->duck.type == 3)
        game->duck.texture =
            sfTexture_createFromFile("assets/sprites/duck_red.png", NULL);
    if (game->duck.type == 4)
        game->duck.texture =
            sfTexture_createFromFile("assets/sprites/duck_metal.png", NULL);
    if (game->duck.type == 5)
        game->duck.texture =
            sfTexture_createFromFile("assets/sprites/duck_evil.png", NULL);
}

int get_probs(game_state_t state, int n)
{
    int probs[5][5] = {{25, 25, 25, 15, 10}, {20, 20, 25, 20, 15},
        {15, 20, 25, 25, 15}, {10, 10, 30, 25, 15}, {10, 10, 30, 25, 15}};
    int prob = 0;

    for (int i = 0; i < n; i++)
        prob += probs[state - 15][i];
    return (prob);
}

static void duck_type(game_t *game)
{
    int random_type = 1 + (rand() % 100);

    for (int i = 1; i < 6; i++) {
        if (random_type <= get_probs(game->state, i)) {
            game->duck.type = i;
            return;
        }
    }
}

void special_duck_attributes(game_t *game)
{
    if (game->duck.type == 4) {
        sfSprite_setScale(game->duck.sprite, (sfVector2f){4, 4});
        game->duck.strength = 3;
    } else {
        sfSprite_setScale(game->duck.sprite, (sfVector2f){3, 3});
        game->duck.strength = 1;
    }
    game->duck.scale = sfSprite_getScale(game->duck.sprite);
    duck_speed(game);
    duck_position(game);
    sfSprite_setPosition(game->duck.sprite, game->duck.pos);
    duck_orientation(game);
    duck_points_handler(game);
}

void init_special_duck(game_t *game)
{
    duck_type(game);
    game->duck.rect.size = (sfVector2i){36, 36};
    game->duck.rect.position = (sfVector2i){108, 0};
    duck_texture_file(game);
    game->duck.sprite = sfSprite_create(game->duck.texture);
    game->duck.size = game->duck.rect.size;
    sfSprite_setOrigin(game->duck.sprite,
        (sfVector2f){game->duck.size.x / 2, game->duck.size.y / 2});
    special_duck_attributes(game);
    game->duck.frame = 0;
    game->duck.animation_clock = sfClock_create();
    game->duck.movement_clock = sfClock_create();
    game->duck.time_on_screen = sfClock_create();
    game->duck.remaining_time = 11.5f;
    game->duck.on_board = false;
}
