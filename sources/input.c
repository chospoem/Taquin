#include "../includes/input.h"

/*Fonction qui récupere les clics de la souris et les renvoies à notre fonction*/
int gerer_inputs_souris(t_taquin *jeu)
{
    int x;
    int y;
    
    /* Vérifie si un clic a été fait */
    if (SourisCliquee())
    {
        /* Récupère les position de la souris */
		SourisPosition();
        x = _X;
        y = _Y;
        
        /* Appelle notre fonction de gestion */
        gerer_clic_souris(jeu, x, y);
		return (1);
    }
	return (0);
}

/*Récupère les touches du clavier*/
int gerer_inputs_clavier(t_taquin *jeu)
{
    KeySym touche;
    
    /*Fonction qui vérifie si la touche est préssée */
    if (ToucheEnAttente())
    {
        touche = Touche();
		if (touche == XK_Escape)
		{
			liberer_taquin(jeu);
			FermerGraphique();
			exit (EXIT_SUCCESS);
		}
        gerer_touche_clavier(jeu, touche);
		if (touche == XK_Right || touche == XK_Left || touche == XK_Up || touche == XK_Down)
			return (1);
    }
	return (0);
}

/*Fonction principzl, qui gères tout les inputs*/
int gerer_tous_inputs(t_taquin *jeu)
{
	if (gerer_inputs_souris(jeu))
		return (1);
	if (gerer_inputs_clavier(jeu))
		return (1);
	return (0);
}
