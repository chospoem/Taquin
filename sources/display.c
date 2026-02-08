# include "../includes/display.h"
# include "../includes/menu.h"

t_image ini_image(char *img_path, t_image *image)
{
	if (strcmp(img_path, "./images/jeu/miffy.xpm") == 0)
		{
			image->image_X = 736;
			image->image_Y = 691;
		}
	else if (strcmp(img_path, "./images/jeu/pocha.xpm") == 0)
		{
			image->image_X = 458;
			image->image_Y = 460;
		}
	else if (strcmp(img_path, "./images/jeu/cinna.xpm") == 0)
		{
			image->image_X = 736;
			image->image_Y = 736;
		}
	return (*image);
}

void decouper_image_en_tuiles(t_image *image, char *img_path, int lignes, int colonnes)
{
    int largeur = Maxx() / 2;
    int hauteur = Maxy() / 2;  
    int tileW = largeur / colonnes;
    int tileH = hauteur / lignes;
	int i = 0, j = 0;

    char tile_name[128];
    int index = 0;

    EffacerEcran(CouleurParNom("pink"));
	ChargerImageFond("./images/kawaiiii.xpm");

    ChargerImage(img_path, (Maxx() / 4) - (image->image_X / 2), (Maxy() / 4) - (image->image_Y / 2), \
					0, 0, image->image_X, image->image_Y);

	while (i < lignes)
	{
		j = 0;
		while (j < colonnes)
		{
			if (i == 0 && j == 0)
				j++;

            index++;
            sprintf(tile_name, "./images/tuiles/tuile%d.xpm", index);
            SauverImage(tile_name, j * tileW, i * tileH, tileW, tileH);
			j++;
        }
		i++;
	}
}

void afficher_deplacement(t_taquin *jeu, int old_x, int old_y, int new_x, int new_y)
{
    int largeur = Maxx() / 2;
    int hauteur = Maxy() / 2;  
    int tileW = largeur / jeu->colonnes;
    int tileH = hauteur / jeu->lignes;

    char tile_name[128];

    sprintf(tile_name, "./images/tuiles/tuile%d.xpm", jeu->grille[old_y][old_x]);					/* Redessiner l’ancienne case vide avec la tuile qui s'y déplace */
    ChargerImage(tile_name, old_x * tileW, old_y * tileH, 0, 0, tileW, tileH);

    ChargerImage("./images/tuiles/tuile0.xpm",	new_x * tileW, new_y * tileH, 0, 0, tileW, tileH);	/* Dessiner la nouvelle case vide */

	sprintf(tile_name, "Coups joues : %d", jeu->coups_joues);										/* Afficher le compteur de coups */
	EcrireTexte((new_x * tileW) + 20, (new_y * tileH) + 20, tile_name, 2);
}

void afficher_jeu(t_taquin *jeu)
{
    int largeur = Maxx() / 2;
    int hauteur = Maxy() / 2;
    int tileW = largeur / jeu->colonnes;
    int tileH = hauteur / jeu->lignes;
	int i = 0, j = 0;

    char tile_name[128];

	EffacerEcran(CouleurParNom("pink"));

	while (i < jeu->lignes)
	{
		j = 0;
		while (j < jeu->colonnes)
		{
			if (jeu->grille[i][j] == 0)
			{
				ChargerImage("./images/tuiles/tuile0.xpm", j * tileW, i * tileH, 0, 0, tileW, tileH);
				j++;
			}

			sprintf(tile_name, "./images/tuiles/tuile%d.xpm", jeu->grille[i][j]);
			ChargerImage(tile_name, j * tileW, i * tileH, 0, 0, tileW, tileH);
			j++;
		}
		i++;
	}
}

void	afficher_taquin(t_taquin *taquin)
{

	afficher_jeu(taquin);			/*Affiche le jeu une première fois - prend du temps si bcp de tuiles*/

	while (!taquin->est_resolu)
		gerer_tous_inputs(taquin);	/* Boucle principale d'événements : on attent l'input et des qu'un déplazcement valide est commis, on affiche les deux tuiles échangées */
}
