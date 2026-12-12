/*
** EPITECH PROJECT, 2026
** init_duck
** File description:
** Initializes ducks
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
    } else {
        game->duck.points = 1500 + bonus;
        game->duck.points_str = points[2];
    }
}

static void duck_points_handler(game_t *game)
{
    char *points_start[3] = {"500", "1000", "1500"};
    char *points_end[3] = {"800", "1300", "1800"};

    if (game->state == ROUND_FOUR || game->state == ROUND_FIVE
        || game->game_stats.enemies_nb > 10)
        duck_points(game, points_end, 300);
    else
        duck_points(game, points_start, 0);
}

static void duck_orientation(game_t *game)
{
    int random_orient = 1 + (rand() % 10);
    int probs[5] = {4, 6, 8, 9, 9};
    int i = game->state <= ROUND_FIVE ? game->state - 5 : 2;

    if (random_orient <= probs[i]) {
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
        sfSprite_setScale(game->duck.sprite, (sfVector2f){-3, 3});
        game->duck.pos = (sfVector2f){800 + (rand() % 300), 600};
    } else
        game->duck.pos = (sfVector2f){150 + (rand() % 400), 600};
}

static void duck_speed(game_t *game)
{
    float min = 5.0;
    float max = 6.5;

    if (game->duck.type == 2) {
        min = 6.5;
        max = 8.0;
    }
    if (game->duck.type == 3) {
        min = 8.0;
        max = 9.5;
    }
    if (game->state == INFINITE) {
        game->duck.speed = min + ((float)rand() / RAND_MAX) * (max - min)
            + (game->game_stats.enemies_shot / 5);
        if (game->duck.speed > 15.0)
            game->duck.speed = 15.0;
    } else
        game->duck.speed = min +
            ((float)rand() / RAND_MAX) * (max - min) + ((game->state - 4) / 2);
}

static void duck_type(game_t *game)
{
    int random_type = 1 + (rand() % 100);
    int probs[5][3] = {{65, 35, 0}, {50, 30, 20},
        {35, 40, 35}, {20, 40, 40}, {10, 45, 45}};
    int i = game->state <= ROUND_FIVE ? game->state - 5 : 3;

    game->duck.strength = 1;
    if (random_type <= probs[i][0]) {
        game->duck.type = 1;
        game->duck.texture =
            sfTexture_createFromFile("assets/sprites/duck_black.png", NULL);
    } else if (random_type <= probs[i][0] + probs[i][1]) {
        game->duck.type = 2;
        game->duck.texture =
            sfTexture_createFromFile("assets/sprites/duck_blue.png", NULL);
    } else {
        game->duck.type = 3;
        game->duck.texture =
            sfTexture_createFromFile("assets/sprites/duck_red.png", NULL);
    }
}

void init_classic_duck(game_t *game)
{
    duck_type(game);
    game->duck.rect.size = (sfVector2i){36, 36};
    game->duck.rect.position = (sfVector2i){108, 0};
    game->duck.sprite = sfSprite_create(game->duck.texture);
    game->duck.size = game->duck.rect.size;
    sfSprite_setOrigin(game->duck.sprite,
        (sfVector2f){game->duck.size.x / 2, game->duck.size.y / 2});
    sfSprite_setScale(game->duck.sprite, (sfVector2f){3, 3});
    game->duck.scale = sfSprite_getScale(game->duck.sprite);
    duck_speed(game);
    duck_position(game);
    sfSprite_setPosition(game->duck.sprite, game->duck.pos);
    duck_orientation(game);
    duck_points_handler(game);
    game->duck.frame = 0;
    game->duck.animation_clock = sfClock_create();
    game->duck.movement_clock = sfClock_create();
    game->duck.time_on_screen = sfClock_create();
    game->duck.remaining_time = 11.5f;
    game->duck.on_board = false;
}

void spawn_duck(game_t *game)
{
    sfTime elapsed = sfClock_getElapsedTime(game->game_stats.wait_clock);
    float wait = ((float)rand() / ((float)RAND_MAX / 2) + 1.0);

    if (sfTime_asSeconds(elapsed) >= wait) {
        if (game->state >= ROUND_ONE
            && game->state <= ROUND_FIVE || game->state == INFINITE)
            init_classic_duck(game);
        else {
            init_special_duck(game);
        }
        sfClock_restart(game->game_stats.wait_clock);
        game->active_enemy = true;
    }
}
