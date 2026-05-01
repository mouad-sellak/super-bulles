/* ============================================================================
 *  bulle.c - Implementation du module bulle (couche metier)
 *
 *  Une bulle est caracterisee par :
 *      - sa position (x, y) qui represente le CENTRE
 *      - son vecteur de vitesse (dx, dy) en pixels/frame
 *      - sa "taille" (palier discret 0..NB_TAILLES_BULLES-1) qui determine
 *        son rayon
 *      - un drapeau "contient_bonus" pour les bulles speciales
 *
 *  Les bulles sont chainees via le pointeur "suivant". Cela permet une
 *  gestion totalement dynamique : on en ajoute / supprime sans avoir
 *  besoin d'un tableau de taille fixe (cours 3 - structures dynamiques).
 *
 *  Physique : a chaque frame on applique la gravite (dy += g), on met
 *  a jour la position, puis on rebondit sur les bords. Le rebond au sol
 *  utilise la formule v = sqrt(2*g*h) qui permet de fixer une hauteur de
 *  rebond constante par taille de bulle (effet "balle qui rebondit").
 * ============================================================================ */

#include "bulle.h"
#include <stdlib.h>
#include <math.h>

/* ----------------------------------------------------------------------------
 *  bulle_rayon_pour_taille
 *
 *  Renvoie le rayon en pixels d'une bulle selon sa taille.
 *  Taille 0  = la plus grosse (BULLE_RAYON_MAX_RATIO * zone_largeur).
 *  Chaque palier de taille reduit le rayon d'un facteur 0.6.
 *  On impose un minimum de 6 pixels pour que la bulle reste visible.
 * ---------------------------------------------------------------------------- */
int bulle_rayon_pour_taille(int taille, int zone_largeur)
{
    int rmax = (int)(zone_largeur * BULLE_RAYON_MAX_RATIO);
    int r = rmax;
    int i;
    for (i = 0; i < taille; i++) r = r * 6 / 10;   /* facteur 0.6 par etage */
    if (r < 6) r = 6;
    return r;
}

/* ----------------------------------------------------------------------------
 *  bulle_creer
 *
 *  Allocation dynamique d'une bulle (cf. cours 3). Le pointeur "suivant"
 *  est initialise a NULL : c'est l'appelant (bulle_inserer) qui chainera.
 *  Retourne NULL en cas d'echec d'allocation.
 * ---------------------------------------------------------------------------- */
t_bulle *bulle_creer(float x, float y, float dx, int taille,
                     int zone_largeur, int contient_bonus)
{
    t_bulle *b = (t_bulle *)malloc(sizeof(t_bulle));
    if (b == NULL) return NULL;
    b->x = x;
    b->y = y;
    b->dx = dx;
    b->dy = 0.0f;                          /* on demarre sans vitesse verticale */
    b->taille = taille;
    b->rayon = bulle_rayon_pour_taille(taille, zone_largeur);
    b->contient_bonus = contient_bonus;
    b->suivant = NULL;
    return b;
}

/* ----------------------------------------------------------------------------
 *  bulle_inserer
 *
 *  Insertion en tete de liste (operation en O(1) - tres rapide). L'ordre
 *  d'apparition des bulles n'a pas d'importance, donc on peut se passer
 *  d'une insertion en queue.
 * ---------------------------------------------------------------------------- */
void bulle_inserer(t_bulle **liste, t_bulle *b)
{
    if (b == NULL) return;
    b->suivant = *liste;
    *liste = b;
}

/* ----------------------------------------------------------------------------
 *  bulle_maj
 *
 *  Calcule la nouvelle position d'une bulle pour la frame courante.
 *  Etapes :
 *    1. Application de la gravite a dy.
 *    2. Mise a jour de x et y.
 *    3. Rebond sur le bord gauche/droit (inversion de dx).
 *    4. Rebond sur le sol (formule v = sqrt(2 g h) pour une hauteur
 *       de rebond fixee, qui diminue legerement avec la taille pour
 *       que les petites bulles bondissent plus bas).
 *    5. Rebond sur le plafond (rare mais possible).
 * ---------------------------------------------------------------------------- */
void bulle_maj(t_bulle *b, int zone_largeur, int zone_hauteur)
{
    /* 1) Gravite : composante verticale qui augmente chaque frame. */
    b->dy += (float)GRAVITE;

    /* 2) Application de la vitesse a la position. */
    b->x  += b->dx;
    b->y  += b->dy;

    /* 3) Rebond gauche / droit. */
    if (b->x - b->rayon < 0) {
        b->x = (float)b->rayon;
        b->dx = -b->dx;
    }
    if (b->x + b->rayon > zone_largeur) {
        b->x = (float)(zone_largeur - b->rayon);
        b->dx = -b->dx;
    }

    /* 4) Rebond sur le sol : on calcule la vitesse de remontee a partir
     *    d'une hauteur de rebond cible. Cela rend les bonds reguliers
     *    quelle que soit la vitesse a laquelle on arrive en bas. */
    if (b->y + b->rayon > zone_hauteur) {
        b->y = (float)(zone_hauteur - b->rayon);
        float h_cible = zone_hauteur * (float)BOND_HAUTEUR_RATIO;
        h_cible *= (1.0f - 0.18f * b->taille);  /* petites = bondissent moins */
        if (h_cible < 30) h_cible = 30;
        b->dy = -(float)sqrt(2.0 * GRAVITE * h_cible);
    }

    /* 5) Plafond : on inverse simplement dy. */
    if (b->y - b->rayon < 0) {
        b->y = (float)b->rayon;
        b->dy = -b->dy;
    }
}

/* ----------------------------------------------------------------------------
 *  bulles_maj_liste
 *
 *  Parcours iteratif de la liste chainee : applique bulle_maj a chacune.
 * ---------------------------------------------------------------------------- */
void bulles_maj_liste(t_bulle *liste, int zone_largeur, int zone_hauteur)
{
    t_bulle *cur = liste;
    while (cur != NULL) {
        bulle_maj(cur, zone_largeur, zone_hauteur);
        cur = cur->suivant;
    }
}

/* ----------------------------------------------------------------------------
 *  bulles_compter
 *
 *  Comptage simple - utile pour savoir si le niveau est termine
 *  (toutes les bulles eliminees).
 * ---------------------------------------------------------------------------- */
int bulles_compter(t_bulle *liste)
{
    int n = 0;
    t_bulle *cur = liste;
    while (cur != NULL) { n++; cur = cur->suivant; }
    return n;
}

/* ----------------------------------------------------------------------------
 *  bulles_liberer
 *
 *  Libere TOUTE la liste (ne pas oublier de mettre *liste a NULL apres).
 *  Indispensable pour eviter les fuites memoire en fin de niveau.
 * ---------------------------------------------------------------------------- */
void bulles_liberer(t_bulle **liste)
{
    t_bulle *cur = *liste;
    t_bulle *suiv;
    while (cur != NULL) {
        suiv = cur->suivant;
        free(cur);
        cur = suiv;
    }
    *liste = NULL;
}

/* ----------------------------------------------------------------------------
 *  bulle_detruire_ou_diviser
 *
 *  Une bulle qui se fait toucher par un projectile :
 *    - si elle a deja la taille minimale, elle disparait completement ;
 *    - sinon elle se divise en 2 bulles plus petites qui partent en
 *      directions opposees, avec une impulsion vers le haut.
 *
 *  Retourne 1 si la bulle a ete divisee, 0 si elle a juste ete detruite.
 *  La memoire de la bulle d'origine est liberee dans tous les cas.
 * ---------------------------------------------------------------------------- */
int bulle_detruire_ou_diviser(t_bulle **liste, t_bulle *cible,
                              int zone_largeur, int zone_hauteur)
{
    /* Etape 1 : retrait de la bulle "cible" de la liste chainee. */
    t_bulle *prec = NULL;
    t_bulle *cur  = *liste;
    while (cur != NULL && cur != cible) {
        prec = cur;
        cur  = cur->suivant;
    }
    if (cur == NULL) return 0;             /* securite : cible introuvable */
    if (prec == NULL) *liste = cur->suivant;
    else              prec->suivant = cur->suivant;

    int divisee = 0;
    if (cible->taille < NB_TAILLES_BULLES - 1) {
        /* Etape 2 : creation de deux bulles plus petites.
         * On donne une vitesse horizontale opposee (effet "explosion") et
         * une vitesse verticale negative (les filles partent vers le haut). */
        float vy_init = -(float)sqrt(2.0 * GRAVITE * zone_hauteur * 0.30);
        t_bulle *b1 = bulle_creer(cible->x, cible->y,
                                  -fabsf(cible->dx) - 1.0f,
                                  cible->taille + 1, zone_largeur, 0);
        t_bulle *b2 = bulle_creer(cible->x, cible->y,
                                  +fabsf(cible->dx) + 1.0f,
                                  cible->taille + 1, zone_largeur, 0);
        if (b1) { b1->dy = vy_init; bulle_inserer(liste, b1); }
        if (b2) { b2->dy = vy_init; bulle_inserer(liste, b2); }
        divisee = 1;
    }
    /* Etape 3 : on libere systematiquement la bulle d'origine. */
    free(cible);
    return divisee;
}
