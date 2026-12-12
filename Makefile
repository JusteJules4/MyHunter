##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Compiles the My_Hunter program
##

SRC	=	animations/restore_flash.c \
		animations/duck_fly.c \
		animations/duck_shot.c \
		animations/duck_escape.c \
		animations/dog_up.c \
		animations/dog_jump.c \
		animations/dog_shot.c \
		animations/cursor.c \
		cutscenes/level_start.c \
		cutscenes/level_end.c \
		cutscenes/dog.c \
		init/init_intro_cutscene.c \
		init/init_duck.c \
		init/init_special_duck.c \
		init/init_dog.c \
		init/init_dog_enemy.c \
		init/init.c \
		screens/pause.c \
		screens/level_selector.c \
		screens/options.c \
		screens/menu.c \
		screens/results.c \
		gamemodes/classic_round.c \
		gamemodes/dog_revenge.c \
		gamemodes/classic_infinite.c \
		src/hud.c \
		src/stats.c \
		src/audio.c \
		src/high_score.c \
		src/game_events.c \
		src/restart_game.c \
		src/game_handler.c \
		src/close_game.c \
		src/main.c \

OBJ	=	$(SRC:.c=.o)

NAME	=	my_hunter

all:	$(NAME)

$(NAME):	$(OBJ)
	make -C lib/my/
	clang -o $(NAME) $(OBJ) -lmy -Llib/my -Iinclude/ -lcsfml-graphics -lcsfml-system -lcsfml-audio

clean:
	make -C lib/my clean
	rm -f $(OBJ)

fclean: clean
	make -C lib/my fclean
	rm -f $(NAME)

re:	fclean all

.PHONY: all clean fclean re
