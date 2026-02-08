#ifndef ALGO_H
# define ALGO_H

/* Definition des constantes de déplacements */
# define HAUT 0
# define DROITE 1
# define BAS 2
# define GAUCHE 3

# include <stdio.h>
# include <stdlib.h>
# include <graph.h>
# include <time.h>

/* Structure pour l'etat du jeu */
typedef struct s_taquin
{
    int **grille;
    int lignes;
    int colonnes;
    int pos_vide_x;
    int pos_vide_y;
    int coups_joues;
    int est_resolu;
	int recommencer;
    char *img_path;
} t_taquin;

t_taquin *creer_taquin(int lignes, int colonnes, char *img_path);		/*Création du Jeu avec un Tableau 2D*/
void liberer_taquin(t_taquin *jeu);										/*Libération de la grille*/
void melanger_taquin(t_taquin *jeu, int nb_mouvements);					/*Mélange les tuiles / vérifie si c'est possible*/
int  deplacement_valide(t_taquin *jeu, int direction);					/*Vérifie si le déplacement est valide*/
void effectuer_deplacement(t_taquin *jeu, int direction, int etat);		/*Effectue le déplacement -> affiche*/
int  verifier_victoire(t_taquin *jeu);									/*Vérifie si le puzzle est résolu*/

#endif