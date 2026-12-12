/*
** EPITECH PROJECT, 2026
** restore_flash
** File description:
** Restores the color of a sprite after a red flash
*/

#include "../include/my.h"

void restore_flash(sfSprite *sprite, sfClock *red_flash)
{
    sfTime flash_elapsed = sfClock_getElapsedTime(red_flash);

    if (sfTime_asSeconds(flash_elapsed) >= 0.08) {
        sfSprite_setColor(sprite, sfWhite);
        sfClock_restart(red_flash);
    }
}
