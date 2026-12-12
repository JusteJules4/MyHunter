/*
** EPITECH PROJECT, 2026
** dog
** File description:
** Contains structures for dogs
*/

#ifndef DOG_H_
    #define DOG_H_

typedef enum {
    DOG_UP,
    DOG_WAIT,
    DOG_DOWN,
    DOG_JUMP,
    DOG_SHOT,
    DOG_SHOT_DOWN
} dog_state_t;

typedef struct {
    sfSprite *sprite;
    sfTexture *texture;
    sfIntRect rect;
    sfVector2i size;
    sfVector2f scale;
    sfVector2f pos;
    sfVector2f base;
    dog_state_t state;
    int frame;
    int type;
    int jump_height;
    int direction;
    int points;
    float time;
    sfClock *animation_clock;
    sfClock *wait_clock;
    sfClock *movement_clock;
} dog_t;

#endif /* DOG_H_ */
