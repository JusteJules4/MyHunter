/*
** EPITECH PROJECT, 2026
** cursor
** File description:
** Handles the cursor
*/

#include <stdlib.h>
#include "../include/my.h"

void init_mouse_cursor(mouse_cursor_t *cursor)
{
    cursor->rect.size = (sfVector2i){23, 23};
    cursor->rect.position = (sfVector2i){0, 0};
    cursor->texture =
        sfTexture_createFromFile("assets/sprites/mouse_cursor.png", NULL);
    cursor->sprite = sfSprite_create(cursor->texture);
    sfSprite_setTexture(cursor->sprite, cursor->texture, NULL);
    cursor->size = cursor->rect.size;
    sfSprite_setOrigin(cursor->sprite,
        (sfVector2f){cursor->size.x / 2, cursor->size.y / 2});
    sfSprite_setScale(cursor->sprite, (sfVector2f){3.5, 3.5});
    cursor->scale = sfSprite_getScale(cursor->sprite);
    cursor->pos = (sfVector2f){0, 0};
    sfSprite_setTextureRect(cursor->sprite, cursor->rect);
}

void display_cursor(game_t *game)
{
    sfVector2i mouse_pos =
        sfMouse_getPositionRenderWindow(game->window.render_window);
    sfVector2f new_mouse_pos =
        sfRenderWindow_mapPixelToCoords(game->window.render_window,
        mouse_pos, game->window.view);

    game->cursor.pos =
        (sfVector2f){(float)new_mouse_pos.x, (float)new_mouse_pos.y};
    sfSprite_setPosition(game->cursor.sprite, game->cursor.pos);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->cursor.sprite, NULL);
}
