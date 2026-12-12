/*
** EPITECH PROJECT, 2026
** my
** File description:
** Contains the prototypes of all the functions for the My Hunter project
*/

#ifndef MY_H_
    #define MY_H_

    #include <stdio.h>
    #include <CSFML/Graphics.h>
    #include <CSFML/Audio.h>
    #include "game.h"

void my_putchar(char c);
int my_putstr(char const *str);
int my_strlen(char const *str);
int my_putnbr(int nb);
int my_getnbr(char const *str);
int my_nbrlen(long n);
int my_strncmp(char const *s1, char const *s2, int n);
int mini_sprintf(char *buffer, const char *format, ...);
int get_position(int position);
void restore_flash(sfSprite *sprite, sfClock *red_flash);
void animate_duck(game_t *game);
void move_duck(game_t *game);
void move_dog(game_t *game, int y_value_down);
void animate_dog(game_t *game);
void move_dog_jump(dog_t *dog, int x_movement);
void animate_dog_jump(dog_t *dog);
void dog_enemy_up(game_t *game);
void dog_jump(game_t *game);
void move_dog_shot(game_t *game);
void dog_shot(game_t *game);
void escape_animation(game_t *game);
void shot_animation(game_t *game);
void level_start(game_t *game);
void level_end(game_t *game);
void dog_shot_cutscene(game_t *game);
int display_score(game_t *game);
sfText *get_text(game_t *game, text_t *text);
void display_cursor(game_t *game);
void spawn_duck(game_t *game);
void init_special_duck(game_t *game);
void init_dog(dog_t *dog);
void spawn_dog_enemy(game_t *game);
void init_intro_cutscene(game_t *game);
void init_mouse_cursor(mouse_cursor_t *cursor);
int init_audio(audio_t *audio, options_t *options);
int init(game_t *game);
void init_hud(hud_t *hud);
int paused_text(game_t *game);
int pause_screen(game_t *game);
int level_selector(game_t *game);
int options(game_t *game);
int menu(game_t *game);
int results(game_t *game);
int get_high_scores(game_stats_t *game_stats, FILE *fp);
int write_new_score(high_scores_t *high_scores);
void handle_sounds(audio_t *audio, bool play);
void restart_game(game_t *game);
void analyse_game_events(game_t *game, sfEvent event);
int hud(game_t *game);
int classic_round(game_t *game);
int dog_revenge(game_t *game);
int infinite_round(game_t *game);
int game_handler(game_t *game);
void close_game(game_t *game);

#endif /* MY_H_ */
