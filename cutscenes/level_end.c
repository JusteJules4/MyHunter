/*
** EPITECH PROJECT, 2026
** level_end
** File description:
** Handles the level ending cutscene
*/

#include "../include/my.h"

void level_end(game_t *game)
{
    if (sfMusic_getStatus(
            game->audio.music[MUSIC_LEVEL_CLEAR]) != sfPlaying
        && sfMusic_getStatus(
            game->audio.music[MUSIC_GAME_OVER]) != sfPlaying)
        game->cutscene.state = NONE;
}
