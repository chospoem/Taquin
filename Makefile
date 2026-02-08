# Variablzs
BUT = Taquin

SRC = sources/main.c sources/menu.c sources/display.c sources/algo.c sources/input.c sources/events.c

OBJ = $(SRC:.c=.o)

CC = gcc

CFLAGS = -Wall -ansi -pedantic

# Règle par défaut
all : $(BUT)

# Lien de l'exécutable
$(BUT): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(BUT) -lgraph

# Compilation des fichiers .c en .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Exéctuer l'éxécutable
run : $(BUT)
	./$(BUT)

# Nettoyage des fichiers objets
clean:
	rm -f $(OBJ)

# Nettoyage complet (fichiers objets et exécutable)
fclean: clean
	rm -rf $(BUT)

# Recompiler
re: fclean all

# Déclarations des règles en phony
.PHONY: all run clean fclean re