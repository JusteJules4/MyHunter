/*
** EPITECH PROJECT, 2026
** level_selector
** File description:
** Displays the level selector
*/

#include <stdlib.h>
#include "../include/my.h"

static void round_selector(game_t *game)
{
    if (game->menu.selector_pos.y == 105)
        game->state = (game->selected_gamemode + 1) * 5;
    if (game->menu.selector_pos.y == 155)
        game->state = (game->selected_gamemode + 1) * 5 + 1;
    if (game->menu.selector_pos.y == 205)
        game->state = (game->selected_gamemode + 1) * 5 + 2;
    if (game->menu.selector_pos.y == 255)
        game->state = (game->selected_gamemode + 1) * 5 + 3;
    if (game->menu.selector_pos.y == 305)
        game->state = (game->selected_gamemode + 1) * 5 + 4;
    sfMusic_stop(game->audio.music[MUSIC_TITLE]);
    game->game_stats.current_score = 0;
    restart_game(game);
    game->selected_gamemode = GAMEMODES_COUNT;
    game->menu.selector_pos = (sfVector2f){450, 395};
}

static void gamemode_selector(game_t *game)
{
    if (game->menu.selector_pos.y == 105)
        game->selected_gamemode = CLASSIC_DUCK;
    if (game->menu.selector_pos.y == 155)
        game->selected_gamemode = DOG_REVENGE;
    if (game->menu.selector_pos.y == 205)
        game->selected_gamemode = EXTENDED_CLASSIC;
    if (game->menu.selector_pos.y == 255) {
        game->state = INFINITE;
        game->menu.selector_pos = (sfVector2f){450, 395};
        sfClock_restart(game->infinite_gametime);
        sfMusic_stop(game->audio.music[MUSIC_TITLE]);
        game->game_stats.current_score = 0;
        restart_game(game);
        return;
    }
    game->menu.selector_pos.y = 105;
}

static void key_pressed_handler(game_t *game, sfEvent *event)
{
    int max = game->selected_gamemode == GAMEMODES_COUNT ? 255 : 305;

    if (event->key.code == sfKeyDown && game->menu.selector_pos.y < max)
        game->menu.selector_pos.y += 50;
    if (event->key.code == sfKeyUp && game->menu.selector_pos.y > 105)
        game->menu.selector_pos.y -= 50;
    if (event->key.code == sfKeyEnter) {
        if (game->selected_gamemode == GAMEMODES_COUNT) {
            gamemode_selector(game);
        } else {
            round_selector(game);
        }
    }
    if (event->key.code == sfKeyEscape) {
        game->selected_gamemode = GAMEMODES_COUNT;
        game->state = game->previous_state;
        game->menu.selector_pos = (sfVector2f){450, 395};
    }
}

static void events_handler(game_t *game)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(game->window.render_window, &event)) {
        if (event.type == sfEvtMouseButtonPressed
            && game->selected_gamemode == GAMEMODES_COUNT)
            gamemode_selector(game);
        if (event.type == sfEvtMouseButtonPressed
            && game->selected_gamemode != GAMEMODES_COUNT)
            round_selector(game);
        if (event.type == sfEvtKeyPressed) {
            key_pressed_handler(game, &event);
            sfSprite_setPosition(game->menu.selector_sprite,
                game->menu.selector_pos);
        }
        if (event.type == sfEvtClosed) {
            close_game(game);
        }
    }
}

int rounds_text(game_t *game)
{
    char buffer[17];
    char *str[3] = {"classic", "dog", "extended"};

    for (int i = 0; i < 5; i++) {
        if (mini_sprintf(buffer, "%s round %d",
                str[game->selected_gamemode], i + 1) == -1)
            return (84);
        game->text[i].str = buffer;
        game->text[i].color = sfWhite;
        game->text[i].position = (sfVector2f){450, 100 + (i * 50)};
        game->text[i].size = 25;
        game->text[i].text = get_text(game, &game->text[i]);
        if (!game->text[i].text)
            return (84);
        sfRenderWindow_drawText(game->window.render_window,
            game->text[i].text, NULL);
    }
    return (0);
}

int gamemodes_text(game_t *game)
{
    game->text[0].str = "classic";
    game->text[1].str = "dog revenge";
    game->text[2].str = "extended classic";
    game->text[3].str = "classic infinite";
    for (int i = 0; i < 4; i++) {
        game->text[i].position = (sfVector2f){450, 100 + (i * 50)};
        game->text[i].color = sfWhite;
        game->text[i].size = 25;
        game->text[i].text = get_text(game, &game->text[i]);
        if (!game->text[i].text)
            return (84);
        sfRenderWindow_drawText(game->window.render_window,
            game->text[i].text, NULL);
    }
    return (0);
}

int level_selector(game_t *game)
{
    sfRenderWindow_clear(game->window.render_window, sfBlack);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->menu.selector_sprite, NULL);
    if (game->selected_gamemode == GAMEMODES_COUNT) {
        if (gamemodes_text(game) == 84)
            return (84);
    } else if (rounds_text(game) == 84)
        return (84);
    if (game->previous_state == PAUSE)
        if (paused_text(game) == 84)
            return (84);
    events_handler(game);
    return (0);
}
