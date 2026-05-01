/* ============================================================================
 *  projectile.c - Module gestion dynamique des entites volantes
 *
 *  Ce fichier implemente trois listes chainees independantes :
 *      - projectiles : tirs verticaux du joueur ;
 *      - eclairs     : eclairs lances par certaines bulles (>= niveau 3) ;
 *      - bonus       : caisses-bonus qui tombent quand une bulle "verte"
 *                      est detruite.
 *
 *  Chaque entite a un drapeau "actif" qui permet de marquer sa
 *  desactivation sans la retirer immediatement. Les fonctions xxx_purger()
 *  parcourent la liste et liberent toutes les entites desactivees.
 *
 *  L'utilisation systematique de listes chainees + drapeaux satisfait la
 *  contrainte du sujet : "gestion dynamique de la memoire pour les
 *  elements de taille variable (bulles, projectiles, bonus ...)"
 * ============================================================================ */

#include "projectile.h"
#include <stdlib.h>

/* =========================================================================
 *                          PROJECTILES (tirs joueur)
 * ========================================================================= */

t_projectile *projectile_creer(float x, float y)
{
    t_projectile *p = (t_projectile *)malloc(sizeof(t_projectile));
    if (p == NULL) return NULL;
    p->x = x;
    p->y = y;
    p->actif = 1;
    p->suivant = NULL;
    return p;
}

/* Insertion en tete (cours 3 - listes dynamiques). */
void projectile_inserer(t_projectile **liste, t_projectile *p)
{
    if (p == NULL) return;
    p->suivant = *liste;
    *liste = p;
}

/* Compte les projectiles encore actifs : utile pour limiter le nombre
 * de tirs simultanes a "nb_tirs_max" cote joueur. */
int projectiles_compter_actifs(t_projectile *liste)
{
    int n = 0;
    t_projectile *cur = liste;
    while (cur != NULL) {
        if (cur->actif) n++;
        cur = cur->suivant;
    }
    return n;
}

/* Avance tous les projectiles vers le haut. Au-dessus de l'ecran, ils
 * sont desactives (mais pas encore supprimes : c'est le role de purger). */
void projectiles_maj(t_projectile *liste)
{
    t_projectile *cur = liste;
    while (cur != NULL) {
        if (cur->actif) {
            cur->y -= PROJECTILE_VITESSE;
            if (cur->y < 0) cur->actif = 0;
        }
        cur = cur->suivant;
    }
}

/* Supprime de la liste tous les elements inactifs et libere leur memoire.
 * On utilise un parcours classique avec pointeur "precedent" pour pouvoir
 * detacher un noeud sans casser la chaine. */
void projectiles_purger(t_projectile **liste)
{
    t_projectile *prec = NULL;
    t_projectile *cur  = *liste;
    while (cur != NULL) {
        if (!cur->actif) {
            t_projectile *suppr = cur;
            if (prec == NULL) { *liste = cur->suivant; cur = *liste; }
            else              { prec->suivant = cur->suivant; cur = prec->suivant; }
            free(suppr);
        } else {
            prec = cur;
            cur  = cur->suivant;
        }
    }
}

/* Libere TOUTE la liste (pour la fin de partie). */
void projectiles_liberer(t_projectile **liste)
{
    t_projectile *cur = *liste;
    t_projectile *suiv;
    while (cur != NULL) {
        suiv = cur->suivant;
        free(cur);
        cur = suiv;
    }
    *liste = NULL;
}

/* =========================================================================
 *                                ECLAIRS
 *
 *  Lances par certaines bulles a partir du niveau 3. Tombent verticalement
 *  a vitesse constante. Tuent le joueur s'ils le touchent.
 * ========================================================================= */

t_eclair *eclair_creer(float x, float y)
{
    t_eclair *e = (t_eclair *)malloc(sizeof(t_eclair));
    if (e == NULL) return NULL;
    e->x = x;
    e->y = y;
    e->actif = 1;
    e->suivant = NULL;
    return e;
}

void eclair_inserer(t_eclair **liste, t_eclair *e)
{
    if (e == NULL) return;
    e->suivant = *liste;
    *liste = e;
}

void eclairs_maj(t_eclair *liste, int zone_hauteur)
{
    t_eclair *cur = liste;
    while (cur != NULL) {
        if (cur->actif) {
            cur->y += ECLAIR_VITESSE;
            if (cur->y > zone_hauteur) cur->actif = 0;
        }
        cur = cur->suivant;
    }
}

void eclairs_purger(t_eclair **liste)
{
    t_eclair *prec = NULL;
    t_eclair *cur  = *liste;
    while (cur != NULL) {
        if (!cur->actif) {
            t_eclair *suppr = cur;
            if (prec == NULL) { *liste = cur->suivant; cur = *liste; }
            else              { prec->suivant = cur->suivant; cur = prec->suivant; }
            free(suppr);
        } else {
            prec = cur;
            cur  = cur->suivant;
        }
    }
}

void eclairs_liberer(t_eclair **liste)
{
    t_eclair *cur = *liste;
    t_eclair *suiv;
    while (cur != NULL) {
        suiv = cur->suivant;
        free(cur);
        cur = suiv;
    }
    *liste = NULL;
}

/* =========================================================================
 *                          BONUS TOMBANTS
 *
 *  Generes a la destruction d'une bulle qui a "contient_bonus = 1".
 *  Tombent verticalement, recuperes par contact avec le joueur.
 *  Effet : passe l'arme du joueur en mode "tirs multiples" pour quelques
 *  secondes (cf. joueur_activer_bonus).
 * ========================================================================= */

t_bonus *bonus_creer(float x, float y, int zone_largeur)
{
    t_bonus *b = (t_bonus *)malloc(sizeof(t_bonus));
    if (b == NULL) return NULL;
    b->x = x;
    b->y = y;
    b->taille = (int)(zone_largeur * BONUS_TAILLE_RATIO);
    b->actif = 1;
    b->suivant = NULL;
    return b;
}

void bonus_inserer(t_bonus **liste, t_bonus *b)
{
    if (b == NULL) return;
    b->suivant = *liste;
    *liste = b;
}

void bonus_maj(t_bonus *liste, int zone_hauteur)
{
    t_bonus *cur = liste;
    while (cur != NULL) {
        if (cur->actif) {
            cur->y += BONUS_VITESSE_CHUTE;
            if (cur->y > zone_hauteur) cur->actif = 0;
        }
        cur = cur->suivant;
    }
}

void bonus_purger(t_bonus **liste)
{
    t_bonus *prec = NULL;
    t_bonus *cur  = *liste;
    while (cur != NULL) {
        if (!cur->actif) {
            t_bonus *suppr = cur;
            if (prec == NULL) { *liste = cur->suivant; cur = *liste; }
            else              { prec->suivant = cur->suivant; cur = prec->suivant; }
            free(suppr);
        } else {
            prec = cur;
            cur  = cur->suivant;
        }
    }
}

void bonus_liberer(t_bonus **liste)
{
    t_bonus *cur = *liste;
    t_bonus *suiv;
    while (cur != NULL) {
        suiv = cur->suivant;
        free(cur);
        cur = suiv;
    }
    *liste = NULL;
}
