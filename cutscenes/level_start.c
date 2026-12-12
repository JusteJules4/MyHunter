/*
** EPITECH PROJECT, 2026
** level_start
** File description:
** Handles the level starting cutscene, long for round 1, short for the others
*/

#include "../include/my.h"

static void events_handler(game_t *game)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(game->window.render_window, &event)) {
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeySpace) {
            sfMusic_stop(game->audio.music[MUSIC_GAME_START]);
            game->cutscene.state = NONE;
            game->cutscene.dog_state = READY;
        }
        if (event.type == sfEvtClosed)
            close_game(game);
    }
}

static void move_dog_intro(dog_t *dog, int count, int max_count)
{
    sfTime move_elapsed = sfClock_getElapsedTime(dog->movement_clock);

    if (sfTime_asSeconds(move_elapsed) >= 0.1 && count <= max_count) {
        dog->pos.x += 7;
        sfSprite_setPosition(dog->sprite, dog->pos);
        sfClock_restart(dog->movement_clock);
    }
}

static void animate_dog_walk(dog_t *dog, cutscene_t *cutscene,
    sfTime *anim_elapsed, int max_count)
{
    if (sfTime_asSeconds(*anim_elapsed) >= 0.15
        && cutscene->count < max_count) {
        dog->frame = (dog->frame + 1) % 4;
        dog->rect.position.x = dog->size.x * dog->frame;
        sfSprite_setTextureRect(dog->sprite, dog->rect);
        sfClock_restart(dog->animation_clock);
        cutscene->count++;
    }
}

static void animate_dog_stop(dog_t *dog, cutscene_t *cutscene,
    sfTime *anim_elapsed, int max_count)
{
    if (sfTime_asSeconds(*anim_elapsed) >= 0.2
        && cutscene->count >= max_count) {
        dog->frame = (dog->frame + 1) % 2;
        dog->rect.position.x = dog->size.x * (dog->frame + 4);
        sfSprite_setTextureRect(dog->sprite, dog->rect);
        sfClock_restart(dog->animation_clock);
        cutscene->count++;
    }
}

void animate_dog_intro(dog_t *dog, cutscene_t *cutscene, int max_count)
{
    sfTime anim_elapsed = sfClock_getElapsedTime(dog->animation_clock);

    if (cutscene->count > max_count + 5) {
        cutscene->count = 0;
        cutscene->dog_state += 1;
        dog->rect.position.x = 0;
        sfClock_restart(dog->wait_clock);
        sfClock_restart(dog->movement_clock);
    }
    animate_dog_walk(dog, cutscene, &anim_elapsed, max_count);
    animate_dog_stop(dog, cutscene, &anim_elapsed, max_count);
}

void dog_stand_by(dog_t *dog, cutscene_t *cutscene, audio_t *audio)
{
    sfTime wait_elapsed = sfClock_getElapsedTime(dog->wait_clock);

    dog->rect.position.x = 330;
    sfSprite_setTextureRect(dog->sprite, dog->rect);
    if (sfTime_asSeconds(wait_elapsed) >= 0.5) {
        sfSound_play(audio->sounds[SFX_DOG_BARK]);
        cutscene->dog_state = JUMP;
        sfClock_restart(dog->wait_clock);
        sfClock_restart(dog->movement_clock);
        sfClock_restart(dog->animation_clock);
    }
}

void dog_intro_handler(game_t *game)
{
    int max_count;

    if (game->cutscene.state == LEVEL_START_LONG)
        max_count = 17;
    if (game->cutscene.state == LEVEL_START_SHORT)
        max_count = 5;
    if (game->cutscene.dog_state < STAND_BY) {
        animate_dog_intro(&game->cutscene.cutscene_dog,
            &game->cutscene, max_count);
        move_dog_intro(&game->cutscene.cutscene_dog,
            game->cutscene.count, max_count);
    }
    if (game->cutscene.dog_state == STAND_BY)
        dog_stand_by(&game->cutscene.cutscene_dog,
            &game->cutscene, &game->audio);
    if (game->cutscene.dog_state == JUMP) {
        move_dog_jump(&game->cutscene.cutscene_dog, 100);
        animate_dog_jump(&game->cutscene.cutscene_dog);
    }
}

void level_start(game_t *game)
{
    sfTime anim_elapsed =
        sfClock_getElapsedTime(game->cutscene.cutscene_dog.animation_clock);

    if (game->cutscene.dog_state == READY) {
        game->cutscene.state = NONE;
        sfClock_restart(game->game_stats.wait_clock);
        return;
    }
    dog_intro_handler(game);
    if (sfTime_asSeconds(anim_elapsed) >= game->cutscene.cutscene_dog.time)
        game->cutscene.dog_state = READY;
    sfRenderWindow_drawSprite(game->window.render_window,
        game->background.sprite, NULL);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->cutscene.cutscene_dog.sprite, NULL);
    if (sfTime_asSeconds(anim_elapsed)
        >= (game->cutscene.cutscene_dog.time / 2.0f))
        sfRenderWindow_drawSprite(game->window.render_window,
            game->background.sprite, NULL);
    events_handler(game);
}
