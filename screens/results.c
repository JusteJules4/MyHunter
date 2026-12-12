/*
** EPITECH PROJECT, 2026
** results
** File description:
** Displays the results screen
*/

#include <stdlib.h>
#include <unistd.h>
#include "../include/my.h"

bool is_last_level(game_state_t previous_state)
{
    return (previous_state == ROUND_FIVE
        || previous_state == DOG_ROUND_FIVE
        || previous_state == EXT_ROUND_FIVE
        || previous_state == INFINITE);
}

static void events_handler(game_t *game)
{
    sfEvent event;
    int next_state = game->previous_state + 1;

    if (game->previous_state == ROUND_FIVE || game->previous_state
        == DOG_ROUND_FIVE || game->previous_state == EXT_ROUND_FIVE
        || game->previous_state == INFINITE)
        next_state = MENU;
    while (sfRenderWindow_pollEvent(game->window.render_window, &event)) {
        if (event.type == sfEvtMouseButtonPressed
            && sfMusic_getStatus(
                game->audio.music[MUSIC_SCORE_PERFECT]) != sfPlaying
            && sfMusic_getStatus(
                game->audio.music[MUSIC_GAME_OVER]) != sfPlaying
            && game->cutscene.state == NONE) {
            restart_game(game);
            game->state = next_state;
        }
        if (event.type == sfEvtClosed)
            close_game(game);
    }
}

int handle_results(game_t *game)
{
    if (game->game_stats.perfect_round == true) {
        sfMusic_play(game->audio.music[MUSIC_SCORE_PERFECT]);
        game->audio.played[SFX_COUNT + MUSIC_SCORE_PERFECT] = true;
        game->game_stats.current_score += 10000;
        game->game_stats.perfect_round = false;
        game->game_stats.display_perfect = true;
    } else if (!game->audio.played[SFX_COUNT + MUSIC_SCORE]
        && !game->audio.played[SFX_COUNT + MUSIC_SCORE_PERFECT]) {
        sfMusic_play(game->audio.music[MUSIC_SCORE]);
        game->audio.played[SFX_COUNT + MUSIC_SCORE] = true;
    }
    if (display_score(game) == 84)
        return (84);
    return (0);
}

int change_high_score(game_t *game)
{
    int *high;

    if (game->previous_state == ROUND_FIVE)
        high = &game->game_stats.high_scores.high_classic;
    if (game->previous_state == DOG_ROUND_FIVE)
        high = &game->game_stats.high_scores.high_dog;
    if (game->previous_state == EXT_ROUND_FIVE)
        high = &game->game_stats.high_scores.high_ext;
    if (game->previous_state == INFINITE)
        high = &game->game_stats.high_scores.high_infinite;
    if (*high < game->game_stats.current_score)
        *high = game->game_stats.current_score;
    if (write_new_score(&game->game_stats.high_scores) == 84)
        return (84);
    return (0);
}

int results(game_t *game)
{
    sfRenderWindow_clear(game->window.render_window,
        sfColor_fromRGB(60, 188, 253));
    if (game->cutscene.state == LEVEL_END)
        level_end(game);
    if (game->cutscene.state == NONE)
        if (handle_results(game) == 84)
            return (84);
    if (is_last_level(game->previous_state))
        if (change_high_score(game) == 84)
            return (84);
    sfRenderWindow_drawSprite(game->window.render_window,
        game->background.sprite, NULL);
    events_handler(game);
    return (0);
}
