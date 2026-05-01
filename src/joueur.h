#ifndef JOUEUR_H
#define JOUEUR_H

/* ============================================================================
 *  joueur.h - Interface du module "joueur" (couche metier)
 *
 *  Le joueur est un simple personnage rectangulaire au bas de la zone de jeu.
 *  Il ne se deplace qu'horizontalement et peut tirer vers le haut.
 *  Aucune dependance vis-a-vis de la couche graphique : ce fichier ne
 *  manipule que les coordonnees, les vies et le bonus d'arme courant.
 * ============================================================================ */

#include "types.h"

/* Initialisation complete d'un joueur (position, vies, arme). A utiliser
 * au demarrage d'une nouvelle partie. */
void joueur_init(t_joueur *j, int zone_largeur, int zone_hauteur);

/* Replace le joueur au centre bas (changement de niveau) en gardant
 * son nombre de vies. */
void joueur_replacer(t_joueur *j, int zone_largeur, int zone_hauteur);

/* Deplacement horizontal : dx vaut -1 (gauche), 0 (immobile) ou +1 (droite).
 * Le personnage est bloque sur les bords de la zone de jeu. */
void joueur_deplacer(t_joueur *j, int dx, int zone_largeur);

/* Decrement le compteur de bonus a chaque frame. Si le bonus expire,
 * on ramene le nombre de tirs simultanes a la valeur par defaut. */
void joueur_maj_bonus(t_joueur *j);

/* Active un bonus d'arme (tirs multiples) pour BONUS_DUREE_FRAMES frames. */
void joueur_activer_bonus(t_joueur *j);

#endif
