#ifndef PARTIE_H
#define PARTIE_H

#include "types.h"

/* Initialise une nouvelle partie a partir d'un pseudo et d'un numero
 * de niveau de depart (1 pour une nouvelle partie, ou un niveau charge).
 */
void partie_init(t_partie *p, const char *pseudo, int niveau_depart,
                 int zone_largeur, int zone_hauteur);

/* Libere toutes les ressources dynamiques (bulles, projectiles ...). */
void partie_liberer(t_partie *p);

/* Boucle d'une frame de jeu : applique la logique metier complete
 * (mouvements, collisions, generation eclairs/bulles boss).
 * dx_joueur : -1, 0 ou +1, fourni par l'IHM.
 * tirer     : 1 si le joueur veut tirer ce tour-ci.
 * frame     : numero de frame courant.
 * Retourne :
 *   0 = niveau en cours
 *   1 = niveau gagne (toutes bulles eliminees, boss vaincu)
 *  -1 = niveau perdu (joueur touche ou temps ecoule)
 */
int partie_maj(t_partie *p, int dx_joueur, int tirer, long frame,
               int zone_largeur, int zone_hauteur);

/* Passe au niveau suivant. Retourne 1 s'il existe, 0 si la partie est gagnee. */
int partie_niveau_suivant(t_partie *p, int zone_largeur, int zone_hauteur);

#endif
