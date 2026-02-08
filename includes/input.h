#ifndef INPUT_H
# define INPUT_H

# include <graph.h>
# include <stdio.h>
# include "algo.h"
# include "events.h"

int gerer_inputs_souris(t_taquin *jeu);		/*Récupère les clics de la souris*/
int gerer_inputs_clavier(t_taquin *jeu);	/*Récupère les touches du clavier*/
int gerer_tous_inputs(t_taquin *jeu);		/*Fonction principale qui gère tous les inputs*/

#endif