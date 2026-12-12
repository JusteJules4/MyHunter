/*
** EPITECH PROJECT, 2026
** init
** File description:
** Initializes the assets of the game
*/

#include <unistd.h>
#include <time.h>
#include "../include/my.h"

int init_window(window_t *window, options_t *options)
{
    options->window_size = (sfVector2u){1280, 720};
    options->resolution = 1;
    window->size = options->window_size;
    window->video_mode = (sfVideoMode){window->size, 32};
    window->render_window = sfRenderWindow_create(window->video_mode,
        "My Hunter", sfDefaultStyle, sfWindowed, NULL);
    if (window->render_window == NULL)
        return (84);
    options->framerate = 60;
    sfRenderWindow_setFramerateLimit(window->render_window, options->framerate);
    sfRenderWindow_setMouseCursorVisible(window->render_window, false);
    window->view = sfView_createFromRect((sfFloatRect){{0, 0}, {1280, 720}});
    sfRenderWindow_setView(window->render_window, window->view);
    return (0);
}

void init_background(background_t *background)
{
    background->texture =
        sfTexture_createFromFile("assets/sprites/background.png", NULL);
    background->sprite = sfSprite_create(background->texture);
}

int init_game_stats(game_stats_t *game_stats)
{
    FILE *fp = fopen("stats.txt", "r");

    if (!fp) {
        game_stats->high_scores.high_classic = 0;
        game_stats->high_scores.high_dog = 0;
        game_stats->high_scores.high_ext = 0;
        game_stats->high_scores.high_infinite = 0;
    } else {
        get_high_scores(game_stats, fp);
        fclose(fp);
    }
    game_stats->current_score = 0;
    game_stats->enemies_nb = 0;
    game_stats->enemies_shot = 0;
    game_stats->bullets = 3;
    game_stats->perfect_round = true;
    game_stats->display_perfect = false;
    game_stats->wait_clock = sfClock_create();
    return (0);
}

static void init_menu(menu_t *menu)
{
    menu->background_texture =
        sfTexture_createFromFile("assets/sprites/menu.png", NULL);
    menu->background_sprite = sfSprite_create(menu->background_texture);
    menu->selector_texture =
        sfTexture_createFromFile("assets/sprites/menu_selector.png", NULL);
    menu->selector_sprite = sfSprite_create(menu->selector_texture);
    menu->selector_pos = (sfVector2f){450, 395};
    sfSprite_setPosition(menu->selector_sprite, menu->selector_pos);
}

int init_game(game_t *game)
{
    game->options.selected = OPTIONS_COUNT;
    game->font = sfFont_createFromFile("assets/fonts/duck_hunt_text.ttf");
    if (!game->font)
        return (84);
    game->state = MENU;
    game->selected_gamemode = GAMEMODES_COUNT;
    game->genocide = true;
    game->active_enemy = false;
    game->infinite_gametime = sfClock_create();
    game->red_flash = sfClock_create();
    for (int i = 0; i < 5; i++)
        game->text[i].text = NULL;
    return (0);
}

int init(game_t *game)
{
    if (init_window(&game->window, &game->options) == 84)
        return (84);
    init_intro_cutscene(game);
    init_dog(&game->dog);
    init_background(&game->background);
    init_hud(&game->hud);
    init_mouse_cursor(&game->cursor);
    if (init_game_stats(&game->game_stats) == 84)
        return (84);
    init_menu(&game->menu);
    if (init_audio(&game->audio, &game->options) == 84)
        return (84);
    if (init_game(game) == 84)
        return (84);
    return (0);
}
