/*Fonction main*/

#include "../includes/algo.h"
#include "../includes/menu.h"
#include "../includes/display.h"


int main(void)
{
	t_data    data;
	t_taquin *taquin;
	t_image   image;
	int       restart = 1;

	if (InitialiserGraphique() == 0)											/*on initialise le graphique + check si ça fonctionne*/
		return (EXIT_FAILURE);

	if (restart == 1)
		CreerFenetre((Maxx() / 4), (Maxy() / 4), (Maxx() / 2), (Maxy() / 2));

	while (restart > 0)
	{
		if (menu(&data) == 1)													/*lance le menu et remplit la structure data avec les choix de l'utilisateur*/
		{
			return (EXIT_SUCCESS);
			FermerGraphique();
		}

		taquin = creer_taquin(data.lignes, data.colonnes, data.img_path);		/*one crée le taquin en fonction des choix de l'utilisateur*/
		if (taquin == NULL)														/*protège  le malloc*/
		{
			printf("taquin is NULL\n");
			FermerGraphique();
			return (EXIT_FAILURE);
		}
		image = ini_image(taquin->img_path, &image);							/*initialisation des infos l'image en fonction du choix de l'utilisateur*/
		decouper_image_en_tuiles(&image, taquin->img_path, taquin->lignes, \
								 taquin->colonnes);								/*découpage de l'image en tuiles*/
								 
		melanger_taquin(taquin, 200);											/*on mélange le taquin*/
		afficher_taquin(taquin);												/*on affiche le taquin en temps réel*/

		restart = recommencer_partie();											/*on demande à l'utilisateur s'il veut recommencer une partie*/
	}

    FermerGraphique();
    liberer_taquin(taquin);

	return (EXIT_SUCCESS);
}