#include "../includes/events.h"

/* Convertit les coordonnées de l'écran en coordonnées de la grille */
void gerer_clic_souris(t_taquin *jeu, int x, int y)
{
    int case_x;
    int case_y;
    int largeur_case = Maxx() / 2 / jeu->colonnes;
    int hauteur_case = Maxy() / 2 / jeu->lignes;

    if (jeu == NULL || jeu->est_resolu)
        return;

    case_x = x / largeur_case;						/* Conversion coordonnées écran en coordonnées grille */
    case_y = y / hauteur_case;

    if (case_x == jeu->pos_vide_x)					/* Vérifie si case adjacente à la case vide */
    {
        if (case_y == jeu->pos_vide_y - 1)
            effectuer_deplacement(jeu, HAUT, 1);
        else if (case_y == jeu->pos_vide_y + 1)
            effectuer_deplacement(jeu, BAS, 1);
    }
    else if (case_y == jeu->pos_vide_y)
    {
        if (case_x == jeu->pos_vide_x - 1)
            effectuer_deplacement(jeu, GAUCHE, 1);
        else if (case_x == jeu->pos_vide_x + 1)
            effectuer_deplacement(jeu, DROITE, 1);
    }
}

/* Gestion des touches clavier */
void gerer_touche_clavier(t_taquin *jeu, int touche)
{
    if (jeu == NULL || jeu->est_resolu)
        return;

    if (touche == XK_Up)
        effectuer_deplacement(jeu, HAUT, 1);
    else if (touche == XK_Down)
		effectuer_deplacement(jeu, BAS, 1);
    else if (touche == XK_Left)
        effectuer_deplacement(jeu, GAUCHE, 1);
    else if (touche == XK_Right)
        effectuer_deplacement(jeu, DROITE, 1);
} 