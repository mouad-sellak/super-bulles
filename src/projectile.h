#ifndef PROJECTILE_H
#define PROJECTILE_H

#include "types.h"

/* Cree un projectile (allocation dynamique). */
t_projectile *projectile_creer(float x, float y);

/* Insere en tete de liste. */
void projectile_inserer(t_projectile **liste, t_projectile *p);

/* Compte les projectiles encore actifs dans la liste. */
int projectiles_compter_actifs(t_projectile *liste);

/* Met a jour toutes les positions et desactive ceux sortis du haut. */
void projectiles_maj(t_projectile *liste);

/* Supprime les projectiles inactifs et libere la memoire. */
void projectiles_purger(t_projectile **liste);

/* Libere toute la liste. */
void projectiles_liberer(t_projectile **liste);

/* ============ Eclairs ============ */
t_eclair *eclair_creer(float x, float y);
void      eclair_inserer(t_eclair **liste, t_eclair *e);
void      eclairs_maj(t_eclair *liste, int zone_hauteur);
void      eclairs_purger(t_eclair **liste);
void      eclairs_liberer(t_eclair **liste);

/* ============ Bonus tombants ============ */
t_bonus *bonus_creer(float x, float y, int zone_largeur);
void     bonus_inserer(t_bonus **liste, t_bonus *b);
void     bonus_maj(t_bonus *liste, int zone_hauteur);
void     bonus_purger(t_bonus **liste);
void     bonus_liberer(t_bonus **liste);

#endif
