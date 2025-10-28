##
## EPITECH PROJECT, 2025
## day12
## File description:
## day12
##

SRC =	info_file.c

OBJ =	$(SRC:.c=.o)

NAME =	info_file

all: $(OBJ) library
	epiclang -o $(NAME) $(OBJ) lib/my/libmy.a

library:
	$(MAKE) -C lib/my/ all

clean:
	rm -f $(OBJ)
	$(MAKE) -C lib/my/ clean

fclean: clean
	rm -f $(NAME)
	rm -f $(TEST)

re: fclean all