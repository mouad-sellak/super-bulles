#ifndef IHM_H
#define IHM_H

#include <allegro.h>

/* Lit l'etat du clavier et retourne le dx demande pour le joueur :
 * -1 (gauche), 0 (immobile), +1 (droite).
 */
int ihm_lire_dx_joueur(void);

/* Retourne 1 si la touche de tir est pressee maintenant. */
int ihm_lire_tir(void);

/* Retourne 1 si une touche de pause / retour menu est demandee. */
int ihm_lire_quitter(void);

/* Saisie de pseudo via le clavier. Affiche au fur et a mesure.
 * page : double buffer, zone_w/zone_h : taille zone d'affichage.
 * Remplit `pseudo` (taille au moins PSEUDO_MAX+1).
 * Retourne 1 si saisi, 0 si abandon (Echap).
 */
int ihm_saisir_pseudo(BITMAP *page, char *pseudo, int zone_w, int zone_h);

/* Retourne 1 si l'utilisateur a clique dans le rectangle donne. */
int ihm_souris_dans_rect(int x, int y, int w, int h);

/* Attend qu'aucune touche ne soit pressee (anti-rebond). */
void ihm_attendre_relacher_touches(void);

#endif
