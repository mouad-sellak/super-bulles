#ifndef MENU_H
#define MENU_H

#include <allegro.h>
#include "constants.h"

/* Affiche le menu principal et retourne l'item choisi
 * (MENU_REGLES, MENU_NOUVELLE, MENU_REPRENDRE, MENU_SCORES, MENU_QUITTER).
 * Navigation : fleches haut/bas + ENTREE, ou clic souris sur un item.
 */
int menu_principal(BITMAP *page);

/* Affiche les regles du jeu. Sort sur une touche. */
void menu_regles(BITMAP *page);

/* Affiche un classement des meilleurs scores (lecture du fichier). */
void menu_afficher_scores(BITMAP *page);

#endif
