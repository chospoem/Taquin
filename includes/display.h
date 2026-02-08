#ifndef DISPLAY_H
# define DISPLAY_H
# define HAVE_XPM

# include <stdio.h>
# include <stdlib.h>
# include <graph.h>
# include <string.h>
# include "input.h"
# include "algo.h"

typedef struct s_image {
	int image_X;
	int image_Y;
} t_image;

typedef struct s_display {
	int last_movedX;
	int last_movedY;
	int next_movedX;
	int next_movedY;
} t_display;

t_image ini_image(char *img_path, t_image *image);		/*Initialisation des infos de l'image en fonction du choix de l'utilisateur*/
void    decouper_image_en_tuiles(t_image *image, \
		char *img_path, int lignes, int colonnes);		/*Découpage de l'image en tuiles*/
void    afficher_jeu(t_taquin *jeu);					/*Affichage du taquin*/
void    afficher_deplacement(t_taquin *jeu, int old_x, \
		int old_y, int new_x, int new_y);				/*Affichage du déplacement d'une tuile*/
void    afficher_taquin(t_taquin *taquin);				/*Affichage du taquin en temps réel*/

#endif