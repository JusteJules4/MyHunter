/*
** EPITECH PROJECT, 2026
** game_events
** File description:
** Manages game events (shoot on enemies, pause, close)
*/

#include "../include/my.h"

static bool is_targeted(sfVector2f *mouse_pos,
    sfVector2f *enemy_pos, sfVector2f *enemy_size)
{
    return (mouse_pos->x >= enemy_pos->x - enemy_size->x
        && mouse_pos->x <= enemy_pos->x + enemy_size->x
        && mouse_pos->y >= enemy_pos->y - enemy_size->y
        && mouse_pos->y <= enemy_pos->y + enemy_size->y);
}

static void shoot_dog_cutscene(game_t *game, sfVector2f *mouse_pos)
{
    sfVector2f dog_scale = (sfVector2f){
        (game->dog.size.x * game->dog.scale.x) / 2,
        (game->dog.size.y * game->dog.scale.y) / 2};

    if (is_targeted(mouse_pos, &game->dog.pos, &dog_scale)
        && (game->duck.state == DUCK_DEAD
            || game->duck.state == DUCK_ESCAPED)) {
        sfClock_restart(game->dog.movement_clock);
        sfClock_restart(game->dog.wait_clock);
        game->dog.state = DOG_SHOT;
        game->cutscene.state = DOG;
        sfSprite_setColor(game->dog.sprite, sfColor_fromRGB(230, 92, 92));
        sfClock_restart(game->red_flash);
    }
}

static void shoot_dog(game_t *game, sfVector2f *mouse_pos)
{
    sfVector2f dog_scale = (sfVector2f){
        (game->dog.size.x * game->dog.scale.x) / 2,
        (game->dog.size.y * game->dog.scale.y) / 2};

    if (is_targeted(mouse_pos, &game->dog.pos, &dog_scale)) {
        sfClock_restart(game->dog.movement_clock);
        sfClock_restart(game->dog.wait_clock);
        game->dog.state = DOG_SHOT;
        sfSprite_setColor(game->dog.sprite, sfColor_fromRGB(230, 92, 92));
        sfClock_restart(game->red_flash);
    }
}

static void shoot_duck(game_t *game, sfVector2f *mouse_pos)
{
    sfVector2f duck_scale = (sfVector2f){
        (game->duck.size.x * game->duck.scale.x) / 2,
        (game->duck.size.y * game->duck.scale.y) / 2};

    if (is_targeted(mouse_pos, &game->duck.pos,
            &duck_scale) && mouse_pos->y < 535) {
        if (game->duck.strength == 1) {
            sfClock_restart(game->duck.animation_clock);
            sfSound_stop(game->audio.sounds[SFX_DUCK_FLAP]);
            game->duck.state = DUCK_SHOT;
        }
        sfSprite_setColor(game->duck.sprite, sfColor_fromRGB(230, 92, 92));
        sfClock_restart(game->red_flash);
        game->duck.strength -= 1;
        game->game_stats.current_score += game->duck.points;
    }
}

void shoot_handler(game_t *game, sfVector2f *mouse_pos)
{
    if (!(game->state >= DOG_ROUND_ONE && game->state <= DOG_ROUND_FIVE))
        shoot_duck(game, mouse_pos);
    if (game->state >= ROUND_ONE && game->state <= ROUND_FIVE
        && mouse_pos->y < 535)
        shoot_dog_cutscene(game, mouse_pos);
    if (game->state >= DOG_ROUND_ONE && game->state <= DOG_ROUND_FIVE
        && mouse_pos->y < 535)
        shoot_dog(game, mouse_pos);
    game->game_stats.bullets -= 1;
    sfSound_play(game->audio.sounds[SFX_ZAPPER_GUN]);
    sfRenderWindow_clear(game->window.render_window, sfWhite);
}

void manage_mouse_click(game_t *game, sfMouseButtonEvent *event)
{
    sfVector2f mouse_pos =
        sfRenderWindow_mapPixelToCoords(game->window.render_window,
        event->position, game->window.view);

    if (!game->active_enemy)
        return;
    if (game->state >= ROUND_ONE && game->state <= ROUND_FIVE) {
        if (game->duck.state == DUCK_SHOT || game->duck.state == DUCK_DOWN
            || game->duck.state == DUCK_UP)
            return;
    }
    if (game->state >= DOG_ROUND_ONE && game->state <= DOG_ROUND_FIVE)
        if (game->dog.state == DOG_SHOT || game->dog.state == DOG_SHOT_DOWN)
            return;
    if ((game->state >= EXT_ROUND_ONE && game->state <= EXT_ROUND_FIVE)
        || game->state == INFINITE)
        if (game->duck.state != DUCK_NORMAL && game->duck.state != DUCK_FAST)
            return;
    if (game->game_stats.bullets > 0)
        shoot_handler(game, &mouse_pos);
}

void analyse_game_events(game_t *game, sfEvent event)
{
    sfMouseButtonEvent mouse_event = event.mouseButton;

    if (event.type == sfEvtMouseButtonPressed)
        manage_mouse_click(game, &mouse_event);
    if (event.type == sfEvtKeyPressed && event.key.code == sfKeyEscape) {
        game->paused_state = game->state;
        game->state = PAUSE;
        sfSound_setPitch(game->audio.sounds[SFX_PAUSE], 1);
        sfSound_play(game->audio.sounds[SFX_PAUSE]);
        handle_sounds(&game->audio, false);
    }
    if (event.type == sfEvtClosed)
        close_game(game);
}
