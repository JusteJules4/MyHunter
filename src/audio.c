/*
** EPITECH PROJECT, 2026
** audio
** File description:
** Manages the audio: initialisation, play, pause
*/

#include "../include/my.h"

static void get_duck_buffers(audio_t *audio)
{
    audio->buffers[SFX_DUCK_QUACK] =
        sfSoundBuffer_createFromFile("assets/sfx/duck_quack.wav");
    audio->buffers[SFX_DUCK_FLAP] =
        sfSoundBuffer_createFromFile("assets/sfx/duck_flap.wav");
    audio->buffers[SFX_DUCK_CAUGHT] =
        sfSoundBuffer_createFromFile("assets/sfx/duck_caught.wav");
}

static void get_buffers(audio_t *audio)
{
    get_duck_buffers(audio);
    audio->buffers[SFX_DOG_BARK] =
        sfSoundBuffer_createFromFile("assets/sfx/dog_bark.wav");
    audio->buffers[SFX_FALL] =
        sfSoundBuffer_createFromFile("assets/sfx/fall.wav");
    audio->buffers[SFX_DROP] =
        sfSoundBuffer_createFromFile("assets/sfx/drop.wav");
    audio->buffers[SFX_PAUSE] =
        sfSoundBuffer_createFromFile("assets/sfx/pause.wav");
    audio->buffers[SFX_ZAPPER_GUN] =
        sfSoundBuffer_createFromFile("assets/sfx/zapper_gun.wav");
    audio->buffers[SFX_MISSED] =
        sfSoundBuffer_createFromFile("assets/sfx/missed.wav");
}

static void get_music(audio_t *audio)
{
    audio->music[MUSIC_TITLE] =
        sfMusic_createFromFile("assets/music/title.wav");
    audio->music[MUSIC_GAME_START] =
        sfMusic_createFromFile("assets/music/game_start.wav");
    audio->music[MUSIC_LEVEL_CLEAR] =
        sfMusic_createFromFile("assets/music/clear.wav");
    audio->music[MUSIC_GAME_OVER] =
        sfMusic_createFromFile("assets/music/game_over.wav");
    audio->music[MUSIC_SCORE] =
        sfMusic_createFromFile("assets/music/score.wav");
    audio->music[MUSIC_SCORE_PERFECT] =
        sfMusic_createFromFile("assets/music/score_perfect.wav");
}

int init_audio(audio_t *audio, options_t *options)
{
    get_music(audio);
    get_buffers(audio);
    for (int i = 0; i < SFX_COUNT; i++) {
        if (!audio->buffers[i])
            return (84);
        audio->sounds[i] = sfSound_create(audio->buffers[i]);
        if (!audio->sounds[i])
            return (84);
        sfSound_setVolume(audio->sounds[i], 75);
    }
    for (int i = 0; i < SFX_COUNT + MUSIC_COUNT; i++)
        audio->played[i] = false;
    sfSound_setLooping(audio->sounds[SFX_DUCK_FLAP], true);
    sfMusic_setVolume(audio->music[MUSIC_GAME_START], 50);
    sfMusic_setLooping(audio->music[MUSIC_TITLE], true);
    options->sfx_volume = 100;
    options->music_volume = 100;
    return (0);
}

void handle_sounds(audio_t *audio, bool play)
{
    sfSoundStatus status = play ? sfPaused : sfPlaying;

    for (int i = 0; i < SFX_COUNT; i++) {
        if (i == SFX_PAUSE || sfSound_getStatus(audio->sounds[i]) != status)
            continue;
        if (play)
            sfSound_play(audio->sounds[i]);
        else
            sfSound_pause(audio->sounds[i]);
    }
    for (int i = 0; i < MUSIC_COUNT; i++) {
        if (sfMusic_getStatus(audio->music[i]) != status)
            continue;
        if (play)
            sfMusic_play(audio->music[i]);
        else
            sfMusic_pause(audio->music[i]);
    }
}
