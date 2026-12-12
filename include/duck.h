/*
** EPITECH PROJECT, 2026
** duck
** File description:
** Contains structures for ducks
*/

#ifndef DUCK_H_
    #define DUCK_H_

typedef enum {
    DUCK_NORMAL,
    DUCK_FAST,
    DUCK_UP,
    DUCK_ESCAPED,
    DUCK_SHOT,
    DUCK_DOWN,
    DUCK_DEAD
} duck_state_t;

typedef struct {
    sfSprite *sprite;
    sfTexture *texture;
    sfIntRect rect;
    sfVector2i size;
    sfVector2f scale;
    sfVector2f pos;
    int type;
    int base;
    int hor_direction;
    int vert_direction;
    float speed;
    int frame;
    int strength;
    int points;
    char *points_str;
    sfClock *animation_clock;
    sfClock *movement_clock;
    sfClock *time_on_screen;
    float remaining_time;
    duck_state_t state;
    bool on_board;
} duck_t;

#endif /* DUCK_H_ */
