/*
** EPITECH PROJECT, 2026
** menu
** File description:
** Displays the main menu screen and allows to start the game
*/

#include <stdlib.h>
#include "../include/my.h"

static void option_selector(game_t *game)
{
    if (game->menu.selector_pos.y == 395) {
        game->state = ROUND_ONE;
        sfMusic_stop(game->audio.music[MUSIC_TITLE]);
    }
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

int high_score_text(game_t *game)
{
    sfFloatRect bounds;
    char buffer[100];

    if (mini_sprintf(buffer, "top score  =  %d",
            game->game_stats.high_scores.high_classic) == -1)
        return (84);
    game->text[4].str = buffer;
    game->text[4].position = (sfVector2f){640, 605};
    game->text[4].size = 25;
    game->text[4].color = sfColor_fromRGB(91, 255, 69);
    game->text[4].text = get_text(game, &game->text[4]);
    if (!game->text[4].text)
        return (84);
    bounds = sfText_getLocalBounds(game->text[4].text);
    sfText_setOrigin(game->text[4].text,
        (sfVector2f){bounds.size.x / 2, bounds.size.y / 2});
    sfRenderWindow_drawText(game->window.render_window,
        game->text[4].text, NULL);
    return (0);
}

int menu_text(game_t *game)
{
    game->text[0].str = "start game";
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

int menu(game_t *game)
{
    if (sfMusic_getStatus(game->audio.music[MUSIC_TITLE]) != sfPlaying)
        sfMusic_play(game->audio.music[MUSIC_TITLE]);
    sfRenderWindow_clear(game->window.render_window, sfBlack);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->menu.background_sprite, NULL);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->menu.selector_sprite, NULL);
    if (menu_text(game) == 84 || high_score_text(game) == 84)
        return (84);
    events_handler(game);
    return (0);
}
