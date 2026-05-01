/* ============================================================================
 *  niveau.c - Module "niveau" (couche metier)
 *
 *  Un niveau represente une "scene" de jeu : ensemble des bulles a
 *  detruire, projectiles, eclairs, bonus, et le boss du dernier niveau.
 *
 *  Cycle de vie d'un niveau :
 *      1. niveau_init  : cree les bulles initiales et le boss eventuel.
 *      2. a chaque frame : niveau_maj_temps, bulles_maj_liste,
 *                          niveau_generer_eclairs, niveau_boss_*, etc.
 *      3. niveau_termine : test de fin de niveau.
 *      4. niveau_liberer : libere toute la memoire dynamique.
 *
 *  La difficulte croissante est ici : nombre de bulles, vitesse initiale,
 *  presence d'eclairs (>=3), presence du boss (==4).
 * ============================================================================ */

#include "niveau.h"
#include "bulle.h"
#include "projectile.h"
#include <stdlib.h>
#include <math.h>

/* ----------------------------------------------------------------------------
 *  niveau_init
 *
 *  Construit l'etat de depart d'un niveau :
 *      - le temps imparti diminue avec le numero de niveau
 *        (95s au niveau 1, 85, 75, 65, ... avec un plancher a 40s) ;
 *      - le nombre de bulles augmente (3 au niveau 1, 4, 5, 6) ;
 *      - les bulles partent en sens alterne, leur vitesse augmente avec
 *        le numero de niveau ;
 *      - 1 bulle sur 2 est marquee "contient_bonus" a partir du niveau 2 ;
 *      - le boss est cree uniquement au niveau NIVEAU_BOSS (=4).
 * ---------------------------------------------------------------------------- */
void niveau_init(t_niveau *n, int numero, int zone_largeur, int zone_hauteur)
{
    n->numero        = numero;
    n->temps_initial = TEMPS_NIVEAU_INIT - (numero - 1) * 10;
    if (n->temps_initial < 40) n->temps_initial = 40;
    /* Au depart, on a aussi le decompte 3..2..1 a afficher avant le jeu. */
    n->temps_restant = n->temps_initial + DECOMPTE_DEPART;
    n->frame_debut   = 0;       /* sera initialise au premier appel a partie_maj */
    n->decompte_actif = 1;

    /* Initialisation des listes dynamiques (vides au depart). */
    n->bulles      = NULL;
    n->projectiles = NULL;
    n->eclairs     = NULL;
    n->bonus       = NULL;
    n->boss        = NULL;

    /* Generation des bulles initiales. */
    int nb_bulles = 2 + numero;            /* 3, 4, 5, 6 */
    int taille_dep = 0;                    /* taille la plus grosse */
    n->nb_bulles_initiales = nb_bulles;

    int i;
    for (i = 0; i < nb_bulles; i++) {
        /* Repartition uniforme sur la largeur. */
        float x  = (float)((zone_largeur / (nb_bulles + 1)) * (i + 1));
        float y  = (float)(zone_hauteur / 4);
        /* Direction alternee : pair = vers la droite, impair = vers la gauche. */
        float dx = (i % 2 == 0) ? VITESSE_X_INIT : -VITESSE_X_INIT;
        /* Acceleration progressive entre les niveaux. */
        dx *= (1.0f + 0.15f * (numero - 1));
        /* La toute premiere bulle de chaque niveau >=2 contient un bonus. */
        int  bonus = (i == 0 && numero >= 2);
        t_bulle *b = bulle_creer(x, y, dx, taille_dep, zone_largeur, bonus);
        bulle_inserer(&n->bulles, b);
    }

    /* Boss : un seul, au dernier niveau. */
    if (numero == NIVEAU_BOSS) {
        n->boss = (t_boss *)malloc(sizeof(t_boss));
        if (n->boss != NULL) {
            n->boss->largeur = (int)(zone_largeur * BOSS_LARGEUR_RATIO);
            n->boss->hauteur = (int)(zone_hauteur * BOSS_HAUTEUR_RATIO);
            n->boss->x = (zone_largeur - n->boss->largeur) / 2.0f;
            n->boss->y = 30.0f;
            n->boss->dx = BOSS_VITESSE_INIT;
            n->boss->dy = 0;
            n->boss->vies = BOSS_VIES;
            n->boss->vies_max = BOSS_VIES;
            n->boss->actif = 1;
        }
    }
}

/* ----------------------------------------------------------------------------
 *  niveau_liberer
 *
 *  Libere toutes les listes chainees + le boss eventuel.
 *  Indispensable pour eviter les fuites memoire entre niveaux.
 * ---------------------------------------------------------------------------- */
void niveau_liberer(t_niveau *n)
{
    bulles_liberer(&n->bulles);
    projectiles_liberer(&n->projectiles);
    eclairs_liberer(&n->eclairs);
    bonus_liberer(&n->bonus);
    if (n->boss != NULL) {
        free(n->boss);
        n->boss = NULL;
    }
}

/* ----------------------------------------------------------------------------
 *  niveau_maj_temps
 *
 *  Met a jour le temps restant a partir du nombre de frames ecoulees.
 *  Phase 1 (decompte) : on affiche 3, 2, 1 puis on bascule en jeu reel
 *                       et on reinitialise frame_debut pour repartir du temps
 *                       cible (TEMPS_NIVEAU_INIT - bonus de difficulte).
 *  Phase 2 (jeu)      : on calcule simplement le temps restant.
 * ---------------------------------------------------------------------------- */
void niveau_maj_temps(t_niveau *n, long frame_courante)
{
    long secondes_ecoulees = (frame_courante - n->frame_debut) / FPS;
    if (n->decompte_actif) {
        if (secondes_ecoulees >= DECOMPTE_DEPART) {
            n->decompte_actif = 0;
            n->frame_debut = frame_courante;
            n->temps_restant = n->temps_initial;
        } else {
            n->temps_restant = DECOMPTE_DEPART - (int)secondes_ecoulees;
        }
    } else {
        n->temps_restant = n->temps_initial - (int)secondes_ecoulees;
        if (n->temps_restant < 0) n->temps_restant = 0;
    }
}

/* ----------------------------------------------------------------------------
 *  niveau_termine
 *
 *  Le niveau est gagne si :
 *      - la liste de bulles est vide
 *      - ET le boss (si present) est inactif (0 vies)
 * ---------------------------------------------------------------------------- */
int niveau_termine(const t_niveau *n)
{
    if (n->bulles != NULL) return 0;
    if (n->boss != NULL && n->boss->actif) return 0;
    return 1;
}

/* ----------------------------------------------------------------------------
 *  niveau_generer_eclairs
 *
 *  A partir du niveau NIVEAU_ECLAIRS (3), chaque bulle a une probabilite
 *  de 1 / ECLAIR_PROBA par frame de lacher un eclair. L'eclair part du
 *  bas de la bulle (position y + rayon).
 * ---------------------------------------------------------------------------- */
void niveau_generer_eclairs(t_niveau *n)
{
    if (n->numero < NIVEAU_ECLAIRS) return;
    t_bulle *cur = n->bulles;
    while (cur != NULL) {
        if (rand() % ECLAIR_PROBA == 0) {
            t_eclair *e = eclair_creer(cur->x, cur->y + cur->rayon);
            eclair_inserer(&n->eclairs, e);
        }
        cur = cur->suivant;
    }
}

/* ----------------------------------------------------------------------------
 *  niveau_boss_genere_bulles
 *
 *  Toutes les 3 secondes (FPS * 3 frames), le boss laisse echapper une
 *  bulle de taille moyenne qui apparait sous lui. Cela force le joueur
 *  a gerer en parallele le boss et les bulles supplementaires.
 * ---------------------------------------------------------------------------- */
void niveau_boss_genere_bulles(t_niveau *n, long frame, int zone_largeur,
                               int zone_hauteur)
{
    if (n->boss == NULL || !n->boss->actif) return;
    if ((frame % (FPS * 3)) == 0) {
        float x = n->boss->x + n->boss->largeur / 2.0f;
        float y = n->boss->y + n->boss->hauteur;
        float dx = (rand() % 2 == 0) ? VITESSE_X_INIT : -VITESSE_X_INIT;
        t_bulle *b = bulle_creer(x, y, dx,
                                 NB_TAILLES_BULLES - 2,
                                 zone_largeur, 0);
        bulle_inserer(&n->bulles, b);
        (void)zone_hauteur;
    }
}

/* ----------------------------------------------------------------------------
 *  niveau_boss_maj
 *
 *  Deplace horizontalement le boss avec rebonds sur les bords.
 *  Sa vitesse augmente proportionnellement aux degats subis :
 *      facteur = 1 + 1.5 * (1 - vies/vies_max)
 *  Ce qui donne x1 a pleine vie et x2.5 a 0 vie (juste avant la mort).
 * ---------------------------------------------------------------------------- */
void niveau_boss_maj(t_niveau *n, int zone_largeur)
{
    if (n->boss == NULL || !n->boss->actif) return;
    float facteur = 1.0f + 1.5f * (1.0f - (float)n->boss->vies /
                                          (float)n->boss->vies_max);
    n->boss->x += n->boss->dx * facteur;
    if (n->boss->x < 0) {
        n->boss->x = 0;
        n->boss->dx = -n->boss->dx;
    }
    if (n->boss->x + n->boss->largeur > zone_largeur) {
        n->boss->x = (float)(zone_largeur - n->boss->largeur);
        n->boss->dx = -n->boss->dx;
    }
}
