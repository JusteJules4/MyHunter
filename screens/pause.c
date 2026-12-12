/*
** EPITECH PROJECT, 2026
** pause
** File description:
** Displays the pause menu
*/

#include <stdlib.h>
#include "../include/my.h"

void resume_game(game_t *game)
{
    if (game->active_enemy
        && !(game->state >= DOG_ROUND_ONE && game->state <= DOG_ROUND_FIVE))
        sfClock_restart(game->duck.time_on_screen);
    game->state = game->paused_state;
    sfSound_setPitch(game->audio.sounds[SFX_PAUSE], 0.8);
    sfSound_play(game->audio.sounds[SFX_PAUSE]);
    handle_sounds(&game->audio, true);
    game->menu.selector_pos.y = 395;
}

static void option_selector(game_t *game)
{
    if (game->menu.selector_pos.y == 395)
        resume_game(game);
    if (game->menu.selector_pos.y == 445) {
        game->previous_state = game->state;
        game->state = OPTIONS;
        game->menu.selector_pos = (sfVector2f){100, 105};
    }
    if (game->menu.selector_pos.y == 495) {
        game->previous_state = game->state;
        game->state = LEVEL_SELECTOR;
        game->menu.selector_pos = (sfVector2f){370, 105};
    }
    if (game->menu.selector_pos.y == 545)
        close_game(game);
}

static void key_pressed_handler(game_t *game, sfEvent *event)
{
    if (event->key.code == sfKeyDown && game->menu.selector_pos.y < 545)
        game->menu.selector_pos.y += 50;
    if (event->key.code == sfKeyUp && game->menu.selector_pos.y > 395)
        game->menu.selector_pos.y -= 50;
    if (event->key.code == sfKeyEnter)
        option_selector(game);
    if (event->key.code == sfKeyEscape)
        resume_game(game);
}

static void events_handler(game_t *game)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(game->window.render_window, &event)) {
        if (event.type == sfEvtMouseButtonPressed)
            option_selector(game);
        if (event.type == sfEvtKeyPressed) {
            key_pressed_handler(game, &event);
            sfSprite_setPosition(game->menu.selector_sprite,
                game->menu.selector_pos);
        }
        if (event.type == sfEvtClosed)
            close_game(game);
    }
}

int paused_text(game_t *game)
{
    game->text[4].str = "paused";
    game->text[4].color = sfWhite;
    game->text[4].position = (sfVector2f){10, 10};
    game->text[4].size = 25;
    game->text[4].text = get_text(game, &game->text[4]);
    if (!game->text[4].text)
        return (84);
    sfRenderWindow_drawText(game->window.render_window,
        game->text[4].text, NULL);
    return (0);
}

int select_text(game_t *game)
{
    game->text[0].str = "resume";
    game->text[1].str = "options";
    game->text[2].str = "levels";
    game->text[3].str = "quit";
    for (int i = 0; i < 4; i++) {
        game->text[i].position = (sfVector2f){525, 390 + (i * 50)};
        game->text[i].size = 25;
        game->text[i].color = sfColor_fromRGB(246, 167, 75);
        game->text[i].text = get_text(game, &game->text[i]);
        if (!game->text[i].text)
            return (84);
        sfRenderWindow_drawText(game->window.render_window,
            game->text[i].text, NULL);
    }
    return (0);
}

int pause_screen(game_t *game)
{
    sfRenderWindow_clear(game->window.render_window, sfBlack);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->menu.background_sprite, NULL);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->menu.selector_sprite, NULL);
    if (select_text(game) == 84 || paused_text(game) == 84)
        return (84);
    events_handler(game);
    return (0);
}
