#ifndef NIVEAU_H
#define NIVEAU_H

#include "types.h"

/* Initialise un niveau (numero 1..NB_NIVEAUX) :
 * cree les bulles initiales, le boss eventuel, configure le temps.
 * zone_largeur / zone_hauteur : taille de la zone de jeu (hors HUD).
 */
void niveau_init(t_niveau *n, int numero, int zone_largeur, int zone_hauteur);

/* Libere toutes les listes dynamiques d'un niveau. */
void niveau_liberer(t_niveau *n);

/* Met a jour le temps restant a partir du compteur de frames courant. */
void niveau_maj_temps(t_niveau *n, long frame_courante);

/* Retourne 1 si toutes les bulles ont ete eliminees (et boss vaincu si present). */
int niveau_termine(const t_niveau *n);

/* Genere aleatoirement des eclairs lances par les bulles
 * (uniquement a partir de NIVEAU_ECLAIRS).
 */
void niveau_generer_eclairs(t_niveau *n);

/* Le boss laisse echapper des bulles a intervalle regulier. */
void niveau_boss_genere_bulles(t_niveau *n, long frame, int zone_largeur,
                               int zone_hauteur);

/* Met a jour le boss (deplacement avec rebonds) selon ses vies restantes. */
void niveau_boss_maj(t_niveau *n, int zone_largeur);

#endif
