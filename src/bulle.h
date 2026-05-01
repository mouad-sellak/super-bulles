#ifndef BULLE_H
#define BULLE_H

#include "types.h"

/* Cree une bulle (allocation dynamique).
 * taille : 0 = plus grosse, NB_TAILLES_BULLES-1 = plus petite (qui disparaitra
 *          a la prochaine touche).
 * dx : direction horizontale initiale (en general +/- VITESSE_X_INIT).
 * Le rayon est calcule a partir de la taille et de zone_largeur.
 */
t_bulle *bulle_creer(float x, float y, float dx, int taille,
                     int zone_largeur, int contient_bonus);

/* Insere une bulle en tete de la liste chainee. */
void bulle_inserer(t_bulle **liste, t_bulle *b);

/* Retourne le rayon en pixels pour une taille donnee. */
int bulle_rayon_pour_taille(int taille, int zone_largeur);

/* Met a jour la position d'une bulle (gravite + rebonds).
 * zone_hauteur : hauteur jouable.
 */
void bulle_maj(t_bulle *b, int zone_largeur, int zone_hauteur);

/* Met a jour toutes les bulles d'une liste. */
void bulles_maj_liste(t_bulle *liste, int zone_largeur, int zone_hauteur);

/* Compte le nombre de bulles dans une liste. */
int bulles_compter(t_bulle *liste);

/* Detruit la liste entiere et libere la memoire. */
void bulles_liberer(t_bulle **liste);

/* Retire et libere une bulle ciblee de la liste.
 * Si la bulle a une taille < NB_TAILLES_BULLES-1, deux nouvelles bulles
 * de taille superieure sont creees et inserees dans la liste.
 * Retourne 1 si la bulle a ete divisee, 0 si simplement detruite (plus petite).
 */
int bulle_detruire_ou_diviser(t_bulle **liste, t_bulle *cible,
                              int zone_largeur, int zone_hauteur);

#endif
