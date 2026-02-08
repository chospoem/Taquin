#include "../includes/algo.h"
#include "../includes/display.h"

/*Création du Jeu avec un Tableau 2D*/
t_taquin *creer_taquin(int lignes, int colonnes, char *img_path)
{
    t_taquin *jeu;
    int i;
    int j;
    int count;

    jeu = (t_taquin *)malloc(sizeof(t_taquin));
    if (jeu == NULL)
    	return (NULL);

    jeu->lignes = lignes;
    jeu->colonnes = colonnes;
    jeu->img_path = img_path;
    jeu->coups_joues = 0;
    jeu->est_resolu = 0;
	jeu->recommencer = 0;
    jeu->grille = (int **)malloc(lignes * sizeof(int *));
    if (jeu->grille == NULL)
    {
        free(jeu);
        return (NULL);
    }

    count = 1;
    i = 0;
    while (i < lignes)
    {
        jeu->grille[i] = (int *)malloc(colonnes * sizeof(int));
        if (jeu->grille[i] == NULL)
        {
            while (i > 0)
            {
                i--;
                free(jeu->grille[i]);
            }
            free(jeu->grille);
            free(jeu);
            return (NULL);
        }
        j = 0;
        while (j < colonnes)
        {
            if (i == 0 && j == 0)
            {
                jeu->grille[i][j] = 0;
                jeu->pos_vide_x = j;
                jeu->pos_vide_y = i;
            }
            else
            {
                jeu->grille[i][j] = count;
                count++;
            }
            j++;
        }
        i++;
    }
    return (jeu);
}

/*Fonction qui libère la mémoire*/
void liberer_taquin(t_taquin *jeu)
{
    int  i;
	int  fichiers = (jeu->lignes * jeu->colonnes);
	char tile_name[128];

    if (jeu == NULL)
		return ;
	
	while (fichiers > 0)
	{
		sprintf(tile_name, "./images/tuiles/tuile%d.xpm", fichiers);
		remove(tile_name);
		fichiers--;
	}

    if (jeu->grille != NULL)
    {
        i = 0;
        while (i < jeu->lignes)
        {
            free(jeu->grille[i]);
            i++;
        }
        free(jeu->grille);
    }
    free(jeu);
}

/*Fonction qui vérifie si le déplacement est valide*/
int deplacement_valide(t_taquin *jeu, int direction)
{
    if (jeu == NULL)
        return (0);

    if (direction == HAUT)
        return (jeu->pos_vide_y > 0);
    else if (direction == DROITE)
        return (jeu->pos_vide_x < jeu->colonnes - 1);
    else if (direction == BAS)
        return (jeu->pos_vide_y < jeu->lignes - 1);
    else if (direction == GAUCHE)
        return (jeu->pos_vide_x > 0);
    else
        return (0);
}

void effectuer_deplacement(t_taquin *jeu, int direction, int etat)
{
    int tmp;
    int new_x = jeu->pos_vide_x;
    int new_y = jeu->pos_vide_y;

    int old_x = jeu->pos_vide_x;
    int old_y = jeu->pos_vide_y;

    if (!deplacement_valide(jeu, direction))
        return;

    if (direction == HAUT)
        new_y--;
    else if (direction == DROITE)
        new_x++;
    else if (direction == BAS)
        new_y++;
    else if (direction == GAUCHE)
        new_x--;

    tmp = jeu->grille[new_y][new_x];								/* on échange les valeurs dans la grille */
    jeu->grille[new_y][new_x] = 0;
    jeu->grille[old_y][old_x] = tmp;

    jeu->pos_vide_x = new_x;										/* on met à jour la pos de la tuile vide*/
    jeu->pos_vide_y = new_y;

    jeu->coups_joues++;

	if (etat == 1)
    	afficher_deplacement(jeu, old_x, old_y, new_x, new_y);		/*si on n'est pas en train de mélanger, on affiche le déplacement à chaque input valide*/

    if (verifier_victoire(jeu))
        jeu->est_resolu = 1;
}


/*Fonction qui vérifie la victoire*/
int verifier_victoire(t_taquin *jeu)
{
    int i;
    int j;
    int count;

    if (jeu == NULL)
        return (0);

    count = 1;
    i = 0;
    while (i < jeu->lignes)
    {
        j = 0;
        while (j < jeu->colonnes)
        {
            /* La case vide attendue est en (0,0) */
            if (i == 0 && j == 0)
            {
                if (jeu->grille[i][j] != 0)
                    return (0);
            }
            else
            {
                if (jeu->grille[i][j] != count)
                    return (0);
                count++;
            }
            j++;
        }
        i++;
    }
    return (1);
}

/* Melange et vérifie si possible de terminer et si le jeu n'est pas déjà fini */
void melanger_taquin(t_taquin *jeu, int nb_mouvements)
{
    int i;
    int direction;

    if (jeu == NULL)
        return;

    srand((unsigned int)time(NULL));

    i = 0;
	while (verifier_victoire(jeu))
	{
		while (i < nb_mouvements)
    	{
        	do
         	{
            	direction = rand() % 4;
        	} while (!deplacement_valide(jeu, direction));

        	effectuer_deplacement(jeu, direction, 0);
        	i++;
    	}
	}

    jeu->coups_joues = 0;
    jeu->est_resolu = 0;
}
