/*
** EPITECH PROJECT, 2026
** my_hunter
** File description:
** Main function for the my_hunter project
*/

#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include "../include/my.h"

static void events_handler(game_t *game)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(game->window.render_window, &event))
        if (event.type == sfEvtClosed)
            close_game(game);
}

void display_help(void)
{
    my_putstr("\nWelcome in My Hunter!\n");
    my_putstr("In this game, you'll have to shoot ");
    my_putstr("innocent ducks to earn the most points!\n");
    my_putstr("There are many secrets in the game, try to find them all!\n\n");
    my_putstr("- Commands:\n");
    my_putstr("  • [arrow up], [arrow down]\tnavigate in menus\n");
    my_putstr("  • [enter]\t\t\tconfirm selection\n");
    my_putstr("  • [mouse click]\t\tshoot enemies\n");
    my_putstr("  • [space]\t\t\tskip cutscene\n\n");
    my_putstr("- Gamemodes:\n");
    my_putstr("  • Classic:\t\tshoot the most ducks\n");
    my_putstr("  • Dog Revenge:\tshoot the most dogs ");
    my_putstr("(there's a secret way to enter it)\n");
    my_putstr("  • Extended Classic:\tClassic, but with more duck types\n");
    my_putstr("  • Infinite:\t\tshoot the most ducks in infinite mode ");
    my_putstr("(until you miss one)\n\n");
    my_putstr("Enjoy!\n\n");
}

int arguments_handler(int ac, char **av)
{
    if (ac > 2) {
        write(2, "incorrect argument\n", 19);
        return (84);
    }
    if (my_strncmp(av[1], "-h", my_strlen(av[1])) != 0) {
        write(2, "incorrect argument\n", 19);
        return (84);
    }
    display_help();
    return (0);
}

int main(int ac, char **av)
{
    game_t game = {0};

    if (ac > 1)
        return (arguments_handler(ac, av));
    srand(time(NULL));
    if (init(&game) == 84) {
        close_game(&game);
        return (84);
    }
    while (sfRenderWindow_isOpen(game.window.render_window)) {
        if (game_handler(&game) == 84) {
            close_game(&game);
            return (84);
        }
        events_handler(&game);
        sfRenderWindow_display(game.window.render_window);
    }
    sfRenderWindow_destroy(game.window.render_window);
    return (0);
}
