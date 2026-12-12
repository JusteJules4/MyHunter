/*
** EPITECH PROJECT, 2026
** game_handler
** File description:
** Handles each scene (screens, rounds)
*/

#include "../include/my.h"

void intro_handler(game_t *game)
{
    if (game->state == ROUND_ONE
        && game->audio.played[SFX_COUNT + MUSIC_GAME_START] == false) {
        sfMusic_play(game->audio.music[MUSIC_GAME_START]);
        game->audio.played[SFX_COUNT + MUSIC_GAME_START] = true;
        game->cutscene.state = LEVEL_START_LONG;
        sfClock_restart(game->cutscene.cutscene_dog.animation_clock);
    }
    if (game->state > ROUND_ONE && game->state <= ROUND_FIVE) {
        if (game->cutscene.dog_state != READY)
            game->cutscene.state = LEVEL_START_SHORT;
    }
}

int screens(game_t *game)
{
    if (game->state == MENU)
        return (menu(game));
    if (game->state == OPTIONS)
        return (options(game));
    if (game->state == LEVEL_SELECTOR)
        return (level_selector(game));
    if (game->state == PAUSE)
        return (pause_screen(game));
    if (game->state == RESULTS)
        return (results(game));
    return (0);
}

int game_handler(game_t *game)
{
    if (game->state <= RESULTS)
        return (screens(game));
    if (game->state >= ROUND_ONE && game->state <= ROUND_FIVE) {
        intro_handler(game);
        return (classic_round(game));
    }
    if (game->state >= DOG_ROUND_ONE && game->state <= DOG_ROUND_FIVE)
        return (dog_revenge(game));
    if (game->state >= EXT_ROUND_ONE && game->state <= EXT_ROUND_FIVE)
        return (classic_round(game));
    if (game->state == INFINITE)
        return (infinite_round(game));
    return (0);
}
