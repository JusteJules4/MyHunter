/*
** EPITECH PROJECT, 2026
** restart_game
** File description:
** Restarts the game for a different round
*/

#include "../include/my.h"

void restart_cutscene(game_t *game, cutscene_t *cutscene)
{
    cutscene->dog_state =
        game->state == ROUND_ONE ? WALK_1 : WALK_2;
    cutscene->count = 0;
    cutscene->cutscene_dog.rect.position = (sfVector2i){0, 0};
    cutscene->cutscene_dog.pos =
        game->state == ROUND_ONE ?
        (sfVector2f){130, 565} : (sfVector2f){450, 565};
    sfSprite_setPosition(cutscene->cutscene_dog.sprite,
        cutscene->cutscene_dog.pos);
    sfSprite_setTextureRect(cutscene->cutscene_dog.sprite,
        cutscene->cutscene_dog.rect);
    sfClock_restart(cutscene->cutscene_dog.animation_clock);
    sfClock_restart(cutscene->cutscene_dog.movement_clock);
    sfClock_restart(cutscene->cutscene_dog.wait_clock);
}

void restart_dog(dog_t *dog)
{
    dog->pos = (sfVector2f){0, 720};
    dog->texture =
        sfTexture_createFromFile("assets/sprites/dog.png", NULL);
    sfSprite_setTexture(dog->sprite, dog->texture, false);
    dog->rect.size = (sfVector2i){50, 50};
    dog->size = dog->rect.size;
    sfSprite_setTextureRect(dog->sprite, dog->rect);
    sfSprite_setRotation(dog->sprite, 0);
    sfSprite_setScale(dog->sprite, (sfVector2f){3.5, 3.5});
}

void restart_game(game_t *game)
{
    game->game_stats.enemies_nb = 0;
    game->game_stats.enemies_shot = 0;
    game->game_stats.perfect_round = true;
    game->game_stats.display_perfect = false;
    game->active_enemy = false;
    restart_dog(&game->dog);
    for (int i = 0; i < SFX_COUNT; i++) {
        game->audio.played[i] = false;
        sfSound_stop(game->audio.sounds[i]);
    }
    sfClock_restart(game->game_stats.wait_clock);
    if (game->state >= ROUND_ONE && game->state <= ROUND_FIVE)
        restart_cutscene(game, &game->cutscene);
}
