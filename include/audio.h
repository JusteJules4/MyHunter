/*
** EPITECH PROJECT, 2026
** audio
** File description:
** Contains structures for audio
*/

#ifndef AUDIO_H_
    #define AUDIO_H_

typedef enum {
    SFX_DOG_BARK,
    SFX_PAUSE,
    SFX_ZAPPER_GUN,
    SFX_DUCK_QUACK,
    SFX_DUCK_FLAP,
    SFX_DUCK_CAUGHT,
    SFX_FALL,
    SFX_DROP,
    SFX_MISSED,
    SFX_COUNT
} sfx_type_t;

typedef enum {
    MUSIC_TITLE,
    MUSIC_GAME_START,
    MUSIC_LEVEL_CLEAR,
    MUSIC_GAME_OVER,
    MUSIC_SCORE,
    MUSIC_SCORE_PERFECT,
    MUSIC_COUNT
} music_type_t;

typedef struct {
    sfMusic *music[MUSIC_COUNT];
    sfSoundBuffer *buffers[SFX_COUNT];
    sfSound *sounds[SFX_COUNT];
    bool played[SFX_COUNT + MUSIC_COUNT];
} audio_t;

#endif /* AUDIO_H_ */
