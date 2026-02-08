#ifndef TAQUIN_H
# define TAQUIN_H

# include <stdio.h>
# include <stdlib.h>
# include <graph.h>
# include <time.h>

/* Definition des constantes de déplacements */
# define HAUT 0
# define DROITE 1
# define BAS 2
# define GAUCHE 3

/* Structure pour la configuration du jeu par le menu*/
/*typedef struct s_data
{
    int lignes;
    int colonnes;
    char *img_path;
} t_data;*/


/* Structure pour l'etat du jeu */
/*typedef struct s_taquin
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
} t_taquin;*/


/*t_taquin *creer_taquin(int lignes, int colonnes, char *img_path);
void liberer_taquin(t_taquin *jeu);
void melanger_taquin(t_taquin *jeu, int nb_mouvements);
int deplacement_valide(t_taquin *jeu, int direction);
void effectuer_deplacement(t_taquin *jeu, int direction);
int verifier_victoire(t_taquin *jeu);
void afficher_console(t_taquin *jeu);


void gerer_clic_souris(t_taquin *jeu, int x, int y);
void gerer_touche_clavier(t_taquin *jeu, int touche);
int gerer_inputs_souris(t_taquin *jeu);
int gerer_inputs_clavier(t_taquin *jeu);
int gerer_tous_inputs(t_taquin *jeu);*/

#endif
