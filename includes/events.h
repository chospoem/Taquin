#ifndef EVENTS_H
# define EVENTS_H

# include <graph.h>
# include <stdio.h>
# include "algo.h"

void gerer_clic_souris(t_taquin *jeu, int x, int y);		/* Deplace en fonction de l'input souris */
void gerer_touche_clavier(t_taquin *jeu, int touche);		/* Deplace en fonction de l'input souris */

#endif
