/*
** EPITECH PROJECT, 2026
** close_game
** File description:
** Closes the window and destroys the sprites
*/

#include "../include/my.h"

void destroy_audio(audio_t *audio)
{
    for (int i = 0; i < SFX_COUNT; i++) {
        sfSound_destroy(audio->sounds[i]);
        sfSoundBuffer_destroy(audio->buffers[i]);
    }
    for (int i = 0; i < MUSIC_COUNT; i++)
        sfMusic_destroy(audio->music[i]);
}

static void destroy_cutscene(cutscene_t *cutscene)
{
    sfSprite_destroy(cutscene->cutscene_dog.sprite);
    sfTexture_destroy(cutscene->cutscene_dog.texture);
    sfClock_destroy(cutscene->cutscene_dog.animation_clock);
    sfClock_destroy(cutscene->cutscene_dog.movement_clock);
    sfClock_destroy(cutscene->cutscene_dog.wait_clock);
}

void destroy_hud(hud_t *hud)
{
    sfSprite_destroy(hud->sprite);
    sfTexture_destroy(hud->texture);
    sfSprite_destroy(hud->cache_sprite);
    sfTexture_destroy(hud->cache_texture);
    if (hud->score.text)
        sfText_destroy(hud->score.text);
}

void destroy_menu(menu_t *menu)
{
    sfSprite_destroy(menu->background_sprite);
    sfTexture_destroy(menu->background_texture);
    sfSprite_destroy(menu->selector_sprite);
    sfTexture_destroy(menu->selector_texture);
}

static void destroy_duck(duck_t *duck)
{
    sfSprite_destroy(duck->sprite);
    sfTexture_destroy(duck->texture);
    sfClock_destroy(duck->animation_clock);
    sfClock_destroy(duck->movement_clock);
    sfClock_destroy(duck->time_on_screen);
}

static void destroy_dog(dog_t *dog)
{
    sfSprite_destroy(dog->sprite);
    sfTexture_destroy(dog->texture);
    sfClock_destroy(dog->animation_clock);
    sfClock_destroy(dog->movement_clock);
    sfClock_destroy(dog->wait_clock);
}

void destroy_enemies(game_t *game, duck_t *duck, dog_t *dog)
{
    if (!(game->previous_state >= DOG_ROUND_ONE
            && game->previous_state <= DOG_ROUND_FIVE
            && game->paused_state >= DOG_ROUND_ONE
            && game->paused_state <= DOG_ROUND_FIVE
            && game->state >= DOG_ROUND_ONE
            && game->state <= DOG_ROUND_FIVE))
        if (game->active_enemy)
            destroy_duck(duck);
    destroy_dog(dog);
}

void close_game(game_t *game)
{
    destroy_enemies(game, &game->duck, &game->dog);
    destroy_audio(&game->audio);
    destroy_cutscene(&game->cutscene);
    destroy_menu(&game->menu);
    destroy_hud(&game->hud);
    sfSprite_destroy(game->background.sprite);
    sfTexture_destroy(game->background.texture);
    sfSprite_destroy(game->cursor.sprite);
    sfTexture_destroy(game->cursor.texture);
    sfClock_destroy(game->game_stats.wait_clock);
    sfClock_destroy(game->infinite_gametime);
    sfClock_destroy(game->red_flash);
    sfFont_destroy(game->font);
    for (int i = 0; i < 6; i++)
        if (game->text[i].text)
            sfText_destroy(game->text[i].text);
    sfView_destroy(game->window.view);
    sfRenderWindow_close(game->window.render_window);
}
