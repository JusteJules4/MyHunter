/*
** EPITECH PROJECT, 2026
** game
** File description:
** Contains structures for the elements of the game
*/

#ifndef GAME_H_
    #define GAME_H_

    #include "duck.h"
    #include "dog.h"
    #include "audio.h"
    #include "cutscene.h"

typedef struct {
    sfText *text;
    char *str;
    sfVector2f position;
    int size;
    sfColor color;
} text_t;

typedef struct {
    sfRenderWindow *render_window;
    sfVideoMode video_mode;
    sfVector2u size;
    sfView *view;
} window_t;

typedef struct {
    sfSprite *sprite;
    sfTexture *texture;
} background_t;

typedef struct {
    sfSprite *sprite;
    sfTexture *texture;
    sfIntRect rect;
    sfVector2i size;
    sfVector2f scale;
    sfVector2f pos;
} mouse_cursor_t;

typedef struct {
    int high_classic;
    int high_dog;
    int high_ext;
    int high_infinite;
} high_scores_t;

typedef struct {
    int current_score;
    high_scores_t high_scores;
    int enemies_nb;
    int enemies_shot;
    int bullets;
    bool perfect_round;
    bool display_perfect;
    sfClock *wait_clock;
} game_stats_t;

typedef struct {
    sfTexture *background_texture;
    sfSprite *background_sprite;
    sfTexture *selector_texture;
    sfSprite *selector_sprite;
    sfVector2f selector_pos;
} menu_t;

typedef enum {
    WINDOW_SIZE,
    FRAMERATE,
    SFX_VOLUME,
    MUSIC_VOLUME,
    OPTIONS_COUNT
} selected_option_t;

typedef struct {
    sfVector2u window_size;
    unsigned int resolution;
    unsigned int framerate;
    float sfx_volume;
    float music_volume;
    selected_option_t selected;
} options_t;

typedef enum {
    CLASSIC_DUCK,
    DOG_REVENGE,
    EXTENDED_CLASSIC,
    CLASSIC_INFINITE,
    GAMEMODES_COUNT
} selected_gamemode_t;

typedef struct {
    sfTexture *texture;
    sfSprite *sprite;
    sfTexture *cache_texture;
    sfSprite *cache_sprite;
    sfIntRect cache_rect;
    text_t score;
} hud_t;

typedef enum {
    MENU,
    OPTIONS,
    LEVEL_SELECTOR,
    PAUSE,
    RESULTS,
    ROUND_ONE,
    ROUND_TWO,
    ROUND_THREE,
    ROUND_FOUR,
    ROUND_FIVE,
    DOG_ROUND_ONE,
    DOG_ROUND_TWO,
    DOG_ROUND_THREE,
    DOG_ROUND_FOUR,
    DOG_ROUND_FIVE,
    EXT_ROUND_ONE,
    EXT_ROUND_TWO,
    EXT_ROUND_THREE,
    EXT_ROUND_FOUR,
    EXT_ROUND_FIVE,
    INFINITE
} game_state_t;

typedef struct {
    options_t options;
    window_t window;
    duck_t duck;
    dog_t dog;
    text_t text[6];
    audio_t audio;
    background_t background;
    hud_t hud;
    mouse_cursor_t cursor;
    game_stats_t game_stats;
    selected_gamemode_t selected_gamemode;
    menu_t menu;
    sfFont *font;
    game_state_t previous_state;
    game_state_t paused_state;
    game_state_t state;
    cutscene_t cutscene;
    bool genocide;
    bool active_enemy;
    sfClock *infinite_gametime;
    sfClock *red_flash;
} game_t;

#endif /* GAME_H_ */
