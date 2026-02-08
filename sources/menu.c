#include "../includes/menu.h"

void attendre_ms(int ms)
{
    clock_t start = clock();
    while (((clock() - start) * 1000 / CLOCKS_PER_SEC) < ms);
}

int	recommencer_partie(void)
{
	KeySym to = 0;
	int    so = 0;
	t_menu menu;

	EffacerEcran(CouleurParNom("pink"));
	ChargerImageFond("./images/kawaiiii.xpm");

	ChargerImage("./images/assets/fini.xpm", (Maxx() / 4) - 260, 10, 0, 0, 520, 130);
	ChargerImage("./images/assets/rejouer_btn.xpm", (Maxx() / 4) - 100, (Maxy() / 4) - 55, 0, 0, 200, 110);
	ChargerImage("./images/assets/fin.xpm", (Maxx() / 2.5) - 65, (Maxy() / 2.5) - 65, 0, 0, 130, 130);

	menu = ini_menu(menu);

	while (to != XK_Escape && check_souris(menu, so) != 6 && check_souris(menu, so) != 7)
	{
		if ((so = SourisCliquee()))
			SourisPosition();
		if (ToucheEnAttente())      
			to = Touche();
		if (to == XK_Return || check_souris(menu, so) == 6)
			return (2);
	}
	return (0);
}

t_menu	ini_menu(t_menu menu)
{
	menu.menu_X = (Maxx() / 2);
	menu.menu_Y = (Maxy() / 2);
	menu.pos_left_X = 70;
	menu.pos_left_Y = (menu.menu_Y / 2);
	menu.pos_right_X = (menu.menu_X - 140);
	menu.pos_right_Y = (menu.menu_Y / 2);
	menu.pos_V_X = (menu.menu_X / 1.4);
	menu.pos_V_Y = (menu.menu_Y / 1.3);
	menu.play_X = (menu.menu_X / 2) - 100;
	menu.play_Y = (menu.menu_Y / 2) - 55;
	return (menu);
}

int check_souris(t_menu menu, int so)
{
	if (so == 0)
		return (0);
	if ((_X >= menu.pos_left_X && _X <= menu.pos_left_X + 70) && (_Y >= menu.pos_left_Y && _Y <= menu.pos_left_Y + 100))
		return (3); /*bouton gauche*/
	else if ((_X >= menu.pos_right_X && _X <= menu.pos_right_X + 70) && (_Y >= menu.pos_right_Y && _Y <= menu.pos_right_Y + 100))
		return (4); /*bouton droit*/
	else if ((_X >= menu.pos_V_X && _X <= menu.pos_V_X + 100) && (_Y >= menu.pos_V_Y && _Y <= menu.pos_V_Y + 100))
		return (5); /*bouton valider*/
	else if ((_X >= menu.play_X && _X <= menu.play_X + 200) && (_Y >= menu.play_Y && _Y <= menu.play_Y + 110))
		return (6); /*bouton play*/
	else if ((_X >= ((Maxx() / 2.5) - 65) && _X <= (((Maxx() / 2.5) - 65) + 130)) && (_Y >= ((Maxy() / 2.5) - 65) && _Y <= (((Maxy() / 2.5) - 65) + 130)))
		return (7); /*bouton quitter*/
	return (0);
}


int	choisir_taille(t_data *data, t_menu menu)	/* Choix du nombre de lignes/colonnes - renvoie le nombre choisi ou 9 si Echap a été rpessé*/
{
	char  *lignes[6];
	int    i = 0;
	KeySym to = 0;
	int    so = 0;

	lignes[0] = "./images/assets/trois.xpm";
	lignes[1] = "./images/assets/quatre.xpm";
	lignes[2] = "./images/assets/cinq.xpm";
	lignes[3] = "./images/assets/six.xpm";
	lignes[4] = "./images/assets/sept.xpm";
	lignes[5] = "./images/assets/huit.xpm";

	ChargerImage("./images/save.xpm", (menu.menu_X / 2) - 130, (menu.menu_Y / 2) - 130, 0, 0, 260, 260);
	ChargerImage(lignes[0], (menu.menu_X / 2) - 58.5, (menu.menu_Y / 2) - 85, 0, 0, 117, 170);

	while (1)
	{
    	if ((so = SourisCliquee()))
        	SourisPosition(); 
    	if (ToucheEnAttente())
			to = Touche();

		if ((to == XK_Left || check_souris(menu, so) == 3) && (i + 3) != 3)
		{
			i--;
			to = 0;
			ChargerImage("./images/save.xpm", (menu.menu_X / 2) - 130, (menu.menu_Y / 2) - 130, 0, 0, 260, 260);
		}
		if ((to == XK_Right || check_souris(menu, so) == 4) && (i + 3) != 8)
		{
			i++;
			to = 0;
			ChargerImage("./images/save.xpm", (menu.menu_X / 2) - 130, (menu.menu_Y / 2) - 130, 0, 0, 260, 260);
		}
		ChargerImage(lignes[i], (menu.menu_X / 2) - 58.5, (menu.menu_Y / 2) - 85, 0, 0, 117, 170);
		if (to == XK_Return || check_souris(menu, so) == 5)
			return (i + 3);
		if (to == XK_Escape)
			return (9);
    	attendre_ms(160);
	}
	return (i + 3);
}

int	choisir_images(t_data *data, t_menu menu) /* Choix de l'image - renvoie 1 si Echap a été pressé */
{
	char  *images[3];
	int    i = 0;
	KeySym to = 0;
	int    so = 0;

	ChargerImage("./images/assets/choix_im.xpm", (menu.menu_X / 2) - 260, 10, 0, 0, 520, 130);
	ChargerImage("./images/assets/LeftButton.xpm", menu.pos_left_X, menu.pos_left_Y, 0, 0, 73, 100);
	ChargerImage("./images/assets/RightButton.xpm", menu.pos_right_X, menu.pos_right_Y, 0, 0, 73, 100);
	ChargerImage("./images/assets/checkk.xpm", menu.pos_V_X, menu.pos_V_Y, 0, 0, 100, 100);

	images[0] = "./images/menu/menu_miffy.xpm";
	images[1] = "./images/menu/menu_cinna.xpm";
	images[2] = "./images/menu/menu_pocha.xpm";
	ChargerImage(images[0], (menu.menu_X / 2) - 130, (menu.menu_Y / 2) - 130, 0, 0, 260, 260);/*2 derniers = taille de l'image*/
	data->img_path = images[i];

	while (1)
	{
    	if ((so = SourisCliquee()))
        	SourisPosition(); 
    	if (ToucheEnAttente())
			to = Touche();

		if (to == XK_Left || check_souris(menu, so) == 3)
		{
			if (i == 0)
				i = 2;
			else
				i--;
			data->img_path = images[i];
			to = 0;
		}
		if (to == XK_Right || check_souris(menu, so) == 4)
		{
			if (i == 2)
				i = 0;
			else
				i++;
			data->img_path = images[i];
			to = 0;
		}
		ChargerImage(images[i], (menu.menu_X / 2) - 130, (menu.menu_Y / 2) - 130, 0, 0, 260, 260);
		if (to == XK_Return || check_souris(menu, so) == 5)
			return (0);
		if (to == XK_Escape)
			return (1);
    	attendre_ms(160); 
	}
}

int afficher_choix_col(t_menu menu, t_data *data)
{
	ChargerImage("./images/assets/choix_col.xpm", (menu.menu_X / 2) - 260, 10, 0, 0, 520, 130);
	data->colonnes = choisir_taille(data, menu);
	if (data->colonnes == 9)
		return (0);
	return (1);
}

int afficher_choix_li(t_menu menu, t_data *data)
{
	ChargerImage("./images/assets/choix_li.xpm", (menu.menu_X / 2) - 260, 10, 0, 0, 520, 130);
	data->lignes = choisir_taille(data, menu);
	if (data->lignes == 9)
		return (0);
	return (1);
}

int afficher_choix_im(t_menu menu, t_data *data) /* Affichage du choix de l'image - renvoie 0 si Echap été pressé */
{
	ChargerImage("./images/assets/choix_im.xpm", (menu.menu_X / 2) - 260, 10, 0, 0, 520, 130);
	ChargerImage("./images/assets/LeftButton.xpm", menu.pos_left_X, menu.pos_left_Y, 0, 0, 73, 100);
	ChargerImage("./images/assets/RightButton.xpm", menu.pos_right_X, menu.pos_right_Y, 0, 0, 73, 100);
	ChargerImage("./images/assets/checkk.xpm", menu.pos_V_X, menu.pos_V_Y, 0, 0, 100, 100);

	if (choisir_images(data, menu) == 1)
		return (0);	
	if (strcmp(data->img_path, "./images/menu/menu_miffy.xpm") == 0)
		data->img_path = "./images/jeu/miffy.xpm";
	else if (strcmp(data->img_path, "./images/menu/menu_pocha.xpm") == 0)
		data->img_path = "./images/jeu/pocha.xpm";
	else if (strcmp(data->img_path, "./images/menu/menu_cinna.xpm") == 0)
		data->img_path = "./images/jeu/cinna.xpm";
	return (1);
}

int	premier_affichage_menu(t_menu menu) /* Premier affichage du menu */
{
	KeySym to = 0;
	int    so = 0;

	ChargerImage("./images/assets/jouer.xpm", menu.play_X, menu.play_Y, 0, 0, 200, 110);
	ChargerImage("./images/assets/bienvenue.xpm", (menu.menu_X / 2) - 260, 10, 0, 0, 520, 130);

	while (to != XK_Escape && to != XK_Return && to != XK_space && (check_souris(menu, so) != 6))
	{
		if ((so = SourisCliquee()))
			SourisPosition();
		if (ToucheEnAttente())
			to = Touche();
	}
	if (to == XK_Escape)
		return (0);
	return (2);
}

int	menu(t_data *data)    /*menu dans lequel l'utilisateur choisit l'image en cliquant dessus puis peut monter ou descendre le taille des lignes puis colonnes*/
{
	t_menu menu;

	menu = ini_menu(menu);
	ChargerImageFond("./images/kawaiiii.xpm");
	SauverImage("./images/save.xpm", (menu.menu_X / 2) - 130 ,(menu.menu_Y / 2) - 130, 260, 260); /*sauvegarde de l'image du menu*/

	if (premier_affichage_menu(menu) == 0) /*premeir "écran" du menu*/
		return (1);

	ChargerImage("./images/save.xpm", (menu.menu_X / 2) - 130 ,(menu.menu_Y / 2) - 130, 0, 0, 260, 260); /*restauration de l'image du menu*/
	
	if (afficher_choix_im(menu, data) == 0) /*permet de choisir l'image*/
		return (1);
	
	if (afficher_choix_li(menu, data) == 0) /*permet de choisir le nombre de lignes*/
		return (1);

	if (afficher_choix_col(menu, data) == 0) /*permet de choisir le nombre de colonnes*/
		return (1);

	return (0);
}