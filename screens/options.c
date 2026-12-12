/*
** EPITECH PROJECT, 2026
** level_selector
** File description:
** Displays the level selector
*/

#include <stdlib.h>
#include "../include/my.h"

void save_changes(game_t *game)
{
    game->window.size = game->options.window_size;
    sfRenderWindow_setSize(game->window.render_window, game->window.size);
    sfRenderWindow_setFramerateLimit(game->window.render_window,
        game->options.framerate);
    for (int i = 0; i < SFX_COUNT; i++)
        sfSound_setVolume(game->audio.sounds[i],
            75 * (game->options.sfx_volume / 100.0f));
    for (int i = 0; i < MUSIC_COUNT; i++)
        sfMusic_setVolume(game->audio.music[i], game->options.music_volume);
    game->options.selected = OPTIONS_COUNT;
    game->menu.selector_pos.x += 200;
}

void adjust_parameter(options_t *options, int i)
{
    sfVector2u resolutions[3] = {{800, 600}, {1280, 720}, {1920, 1080}};

    if (options->selected == WINDOW_SIZE
        && options->resolution + (i / 5) <= 2
        && options->resolution + (i / 5) >= 0) {
        options->resolution += (i / 5);
        options->window_size = resolutions[options->resolution];
    }
    if (options->selected == FRAMERATE
        && options->framerate + i <= 60
        && options->framerate + i >= 10)
        options->framerate += i;
    if (options->selected == SFX_VOLUME
        && options->sfx_volume + i >= 0
        && options->sfx_volume + i <= 100)
        options->sfx_volume += i;
    if (options->selected == MUSIC_VOLUME
        && options->music_volume + i >= 0
        && options->music_volume + i <= 100)
        options->music_volume += i;
}

static void modify_options(game_t *game, sfEvent *event)
{
    int i = 5;

    if (event->key.code == sfKeyDown)
        i *= -1;
    adjust_parameter(&game->options, i);
}

static void option_selector(game_t *game)
{
    if (game->menu.selector_pos.y == 105)
        game->options.selected = WINDOW_SIZE;
    if (game->menu.selector_pos.y == 155)
        game->options.selected = FRAMERATE;
    if (game->menu.selector_pos.y == 205)
        game->options.selected = SFX_VOLUME;
    if (game->menu.selector_pos.y == 255)
        game->options.selected = MUSIC_VOLUME;
    game->menu.selector_pos.x -= 200;
}

static void key_pressed_handler(game_t *game, sfEvent *event)
{
    if (game->options.selected == OPTIONS_COUNT) {
        if (event->key.code == sfKeyDown && game->menu.selector_pos.y < 255)
            game->menu.selector_pos.y += 50;
        if (event->key.code == sfKeyUp && game->menu.selector_pos.y > 105)
            game->menu.selector_pos.y -= 50;
        if (event->key.code == sfKeyEnter)
            option_selector(game);
    } else {
        if (event->key.code == sfKeyUp || event->key.code == sfKeyDown)
            modify_options(game, event);
        if (event->key.code == sfKeyEnter)
            save_changes(game);
    }
    if (event->key.code == sfKeyEscape) {
        game->options.selected = OPTIONS_COUNT;
        game->state = game->previous_state;
        game->menu.selector_pos = (sfVector2f){450, 395};
    }
}

static void events_handler(game_t *game)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(game->window.render_window, &event)) {
        if (event.type == sfEvtKeyPressed) {
            key_pressed_handler(game, &event);
            sfSprite_setPosition(game->menu.selector_sprite,
                game->menu.selector_pos);
        }
        if (event.type == sfEvtClosed)
            close_game(game);
    }
}

int get_parameters_options_text(game_t *game)
{
    for (int i = 0; i < 4; i++) {
        if (game->options.selected == i)
            game->text[i].color = sfColor_fromRGB(255, 221, 158);
        else
            game->text[i].color = sfColor_fromRGB(246, 167, 75);
        game->text[i].position = (sfVector2f){175, 100 + (i * 50)};
        game->text[i].size = 25;
        game->text[i].text = get_text(game, &game->text[i]);
        if (!game->text[i].text)
            return (84);
        sfRenderWindow_drawText(game->window.render_window,
            game->text[i].text, NULL);
    }
    return (0);
}

int options_text(game_t *game)
{
    char size_buffer[25];
    char framerate_buffer[25];
    char sfx_buffer[25];
    char music_buffer[25];

    if (mini_sprintf(size_buffer, "window size\t\t%dx%d",
            game->options.window_size.x, game->options.window_size.y) == -1
        || mini_sprintf(framerate_buffer, "framerate\t\t%d",
            game->options.framerate) == -1
        || mini_sprintf(sfx_buffer, "sfx volume\t\t%d",
            (int)game->options.sfx_volume) == -1
        || mini_sprintf(music_buffer, "music volume\t\t%d",
            (int)game->options.music_volume) == -1)
        return (84);
    game->text[0].str = size_buffer;
    game->text[1].str = framerate_buffer;
    game->text[2].str = sfx_buffer;
    game->text[3].str = music_buffer;
    return (get_parameters_options_text(game));
}

int options(game_t *game)
{
    sfRenderWindow_clear(game->window.render_window, sfBlack);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->menu.selector_sprite, NULL);
    if (options_text(game) == 84)
        return (84);
    if (game->previous_state == PAUSE)
        if (paused_text(game) == 84)
            return (84);
    events_handler(game);
    return (0);
}
