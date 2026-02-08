#ifndef MENU_H
# define MENU_H
# define HAVE_XPM

# include <stdio.h>
# include <stdlib.h>
# include <graph.h>
# include <string.h>
# include <time.h>

typedef struct s_menu
{
	int menu_X;			/*taille fenetre menu*/
	int menu_Y;
	int pos_left_X;		/*position bouton gauche*/
	int pos_left_Y;
	int pos_right_X;	/*position bouton droit*/
	int pos_right_Y;
	int pos_V_X;		/*position bouton valider*/
	int pos_V_Y;
	int play_X;			/*position bouton play*/
	int play_Y;
}	t_menu;

typedef struct s_data	/*choix de l'utilisateur*/
{
    int lignes;
    int colonnes;
    char *img_path;
} t_data;

int     menu(t_data *data);								/*en qq sorte le main de mon menu*/
int     premier_affichage_menu(t_menu menu);			/* Premier affichage du menu */
int     afficher_choix_im(t_menu menu, t_data *data);	/* Affichage de l'écran du choix de l'image */
int 	afficher_choix_li(t_menu menu, t_data *data);	/* Affichage de l'écran du choix du nombre de lignes */
int 	afficher_choix_col(t_menu menu, t_data *data);	/* Affichage de l'écran du choix du nombre de colonnes */
int     choisir_images(t_data *data, t_menu menu);		/* Choix de l'image - renvoie 1 si Echap a été pressé */
int     choisir_taille(t_data *data, t_menu menu);		/* Choix du nombre de lignes/colonnes - renvoie le nombre*/
int     check_souris(t_menu menu, int so);				/* Vérification dde la position de la souris par rapport aux boutons */
t_menu  ini_menu(t_menu menu);							/* Initialisation des positions des éléments du menu */
int	    recommencer_partie(void);						/* Demande si l'utilisateur veut recommencer une partie */
void	attendre_ms(int ms);							/* Attendre un certain nombre de millisecondes - remplacement de usleep*/

#endif