#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "types.h"

/* Lit le fichier de sauvegarde et remplit le tableau (max nb_max).
 * Retourne le nombre d'entrees lues.
 */
int sauvegarde_lire_toutes(t_sauvegarde *tab, int nb_max);

/* Sauvegarde la partie courante (ajoute ou met a jour l'entree par pseudo).
 * Retourne 1 si OK, 0 si erreur d'ecriture.
 */
int sauvegarde_enregistrer(const char *pseudo, int dernier_niveau, int score);

/* Recherche une sauvegarde par pseudo. Retourne 1 si trouvee.
 * Remplit *niveau et *score si non NULL.
 */
int sauvegarde_charger_pseudo(const char *pseudo, int *niveau, int *score);

/* ===== Classement de scores (extension) ===== */
/* Lit le fichier des scores et remplit le tableau trie (decroissant). */
int score_charger_classement(t_score *tab, int nb_max);

/* Ajoute un score et reecrit le classement trie. Retourne 1 si OK. */
int score_ajouter(const char *pseudo, int score);

#endif
