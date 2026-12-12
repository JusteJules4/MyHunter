##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Compiles the library
##

SRC	=	my_putchar.c \
		my_putstr.c \
		my_strlen.c \
		my_putnbr.c \
		my_getnbr.c \
		my_nbrlen.c \
		my_strncmp.c \
		mini_sprintf.c

OBJ	=	$(SRC:.c=.o)

NAME	=	libmy.a

all:	$(NAME)

$(NAME):	$(OBJ)
	ar rc -o $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re:	fclean all

.PHONY: all clean fclean re
