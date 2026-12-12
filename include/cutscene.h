/*
** EPITECH PROJECT, 2026
** cutscene
** File description:
** Contains structures for the intro cutscene
*/

#ifndef CUTSCENE_H_
    #define CUTSCENE_H_

typedef enum {
    WALK_1,
    WALK_2,
    STAND_BY,
    JUMP,
    READY
} cutscene_dog_state_t;

typedef enum {
    LEVEL_START_LONG,
    LEVEL_START_SHORT,
    LEVEL_END,
    DOG,
    NONE
} cutscene_state_t;

typedef struct {
    dog_t cutscene_dog;
    unsigned int count;
    cutscene_dog_state_t dog_state;
    cutscene_state_t state;
} cutscene_t;

#endif /* CUTSCENE_H_ */
