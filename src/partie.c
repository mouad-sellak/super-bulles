/* ============================================================================
 *  partie.c - Module "partie" (couche metier - chef d'orchestre)
 *
 *  Une partie regroupe :
 *      - le pseudo du joueur,
 *      - le numero de niveau courant et le score cumule,
 *      - l'etat du joueur (t_joueur),
 *      - l'etat du niveau courant (t_niveau).
 *
 *  partie_maj() est LE coeur de la couche metier : elle est appelee a
 *  chaque frame par main.c et applique dans l'ordre :
 *      1. mise a jour du temps,
 *      2. deplacement / tir du joueur,
 *      3. mise a jour des entites (bulles, projectiles, eclairs, bonus, boss),
 *      4. detection des collisions,
 *      5. test des conditions de fin de niveau.
 *
 *  Aucune fonction Allegro ici : on peut compiler ce fichier seul, sans
 *  librairie graphique - ce qui prouve la separation stricte demandee
 *  par le sujet.
 * ============================================================================ */

#include "partie.h"
#include "joueur.h"
#include "bulle.h"
#include "projectile.h"
#include "niveau.h"
#include "collisions.h"
#include <string.h>

/* ----------------------------------------------------------------------------
 *  partie_init : prepare une partie en debut de jeu OU lors d'une reprise.
 *  - clamp niveau_depart entre 1 et NB_NIVEAUX,
 *  - copie pseudo (avec terminaison), score = 0,
 *  - initialise joueur et niveau.
 * ---------------------------------------------------------------------------- */
void partie_init(t_partie *p, const char *pseudo, int niveau_depart,
                 int zone_largeur, int zone_hauteur)
{
    strncpy(p->pseudo, pseudo, PSEUDO_MAX);
    p->pseudo[PSEUDO_MAX] = '\0';
    if (niveau_depart < 1) niveau_depart = 1;
    if (niveau_depart > NB_NIVEAUX) niveau_depart = NB_NIVEAUX;
    p->niveau_courant = niveau_depart;
    p->score = 0;
    joueur_init(&p->joueur, zone_largeur, zone_hauteur);
    niveau_init(&p->niveau, niveau_depart, zone_largeur, zone_hauteur);
}

void partie_liberer(t_partie *p)
{
    niveau_liberer(&p->niveau);
}

/* ----------------------------------------------------------------------------
 *  Helpers internes (static) : factorisent les blocs de partie_maj().
 * ---------------------------------------------------------------------------- */

/* Pour chaque projectile actif, on cherche s'il touche une bulle.
 * Si oui : on detruit le projectile, on attribue des points au joueur,
 * et on divise/detruit la bulle. Si la bulle contenait un bonus, on
 * cree une caisse-bonus qui tombe a l'emplacement de la bulle. */
static void traiter_collisions_projectiles_bulles(t_partie *p,
                                                  int zone_largeur,
                                                  int zone_hauteur)
{
    t_projectile *proj = p->niveau.projectiles;
    while (proj != NULL) {
        if (proj->actif) {
            t_bulle *b = p->niveau.bulles;
            while (b != NULL) {
                if (collision_projectile_bulle(proj, b)) {
                    proj->actif = 0;
                    /* Points : plus la bulle est petite, plus de points
                     * (on encourage a finir les divisions). */
                    p->score += (b->taille + 1) * 50;
                    if (b->contient_bonus) {
                        t_bonus *bn = bonus_creer(b->x, b->y, zone_largeur);
                        bonus_inserer(&p->niveau.bonus, bn);
                    }
                    bulle_detruire_ou_diviser(&p->niveau.bulles, b,
                                              zone_largeur, zone_hauteur);
                    break;     /* on sort de la boucle bulles ; b est libere */
                }
                b = b->suivant;
            }
        }
        proj = proj->suivant;
    }
}

/* Le joueur est-il en collision avec UNE bulle ? (rect-cercle) */
static int joueur_touche_par_bulle(const t_partie *p)
{
    t_bulle *b = p->niveau.bulles;
    while (b != NULL) {
        if (collision_rect_cercle(p->joueur.x, p->joueur.y,
                                  p->joueur.largeur, p->joueur.hauteur,
                                  b->x, b->y, b->rayon))
            return 1;
        b = b->suivant;
    }
    return 0;
}

/* Le joueur a-t-il ete foudroye par un eclair ? */
static int joueur_touche_par_eclair(const t_partie *p)
{
    t_eclair *e = p->niveau.eclairs;
    while (e != NULL) {
        if (e->actif) {
            if (collision_rect_cercle(p->joueur.x, p->joueur.y,
                                      p->joueur.largeur, p->joueur.hauteur,
                                      e->x, e->y, ECLAIR_LARGEUR))
                return 1;
        }
        e = e->suivant;
    }
    return 0;
}

/* Le boss est-il sur le joueur ? */
static int joueur_touche_par_boss(const t_partie *p)
{
    if (p->niveau.boss == NULL || !p->niveau.boss->actif) return 0;
    return collision_rect_rect(p->joueur.x, p->joueur.y,
                               p->joueur.largeur, p->joueur.hauteur,
                               p->niveau.boss->x, p->niveau.boss->y,
                               p->niveau.boss->largeur,
                               p->niveau.boss->hauteur);
}

/* Tirs sur le boss : chaque touche enleve 1 vie et donne 100 points.
 * Si vies <= 0 le boss devient inactif et on bonus de 1000 pts. */
static void traiter_collisions_projectiles_boss(t_partie *p)
{
    if (p->niveau.boss == NULL || !p->niveau.boss->actif) return;
    t_projectile *proj = p->niveau.projectiles;
    while (proj != NULL) {
        if (proj->actif &&
            collision_rect_rect(proj->x - PROJECTILE_LARGEUR / 2.0f, proj->y,
                                PROJECTILE_LARGEUR, 18,
                                p->niveau.boss->x, p->niveau.boss->y,
                                p->niveau.boss->largeur,
                                p->niveau.boss->hauteur)) {
            proj->actif = 0;
            p->niveau.boss->vies--;
            p->score += 100;
            if (p->niveau.boss->vies <= 0) {
                p->niveau.boss->actif = 0;
                p->score += 1000;
            }
        }
        proj = proj->suivant;
    }
}

/* Le joueur passe-t-il sur un bonus ? Si oui : on l'active. */
static void traiter_ramassage_bonus(t_partie *p)
{
    t_bonus *bn = p->niveau.bonus;
    while (bn != NULL) {
        if (bn->actif &&
            collision_rect_rect(p->joueur.x, p->joueur.y,
                                p->joueur.largeur, p->joueur.hauteur,
                                bn->x - bn->taille / 2.0f, bn->y - bn->taille / 2.0f,
                                bn->taille, bn->taille)) {
            bn->actif = 0;
            joueur_activer_bonus(&p->joueur);
            p->score += 200;
        }
        bn = bn->suivant;
    }
}

/* Cree un nouveau projectile si on n'est pas au max autorise. */
static void joueur_tirer(t_partie *p)
{
    if (projectiles_compter_actifs(p->niveau.projectiles) >=
        p->joueur.nb_tirs_max)
        return;
    float x_tir = p->joueur.x + p->joueur.largeur / 2.0f;
    float y_tir = p->joueur.y;
    t_projectile *pr = projectile_creer(x_tir, y_tir);
    projectile_inserer(&p->niveau.projectiles, pr);
}

/* ----------------------------------------------------------------------------
 *  partie_maj : LA grosse fonction appelee a chaque frame.
 *
 *  Parametres :
 *      dx_joueur : -1, 0 ou +1 (lu par la couche IHM)
 *      tirer     : 1 si le joueur veut tirer ce tour
 *      frame     : compteur de frames courant (croissant)
 *
 *  Retourne :
 *       0 : niveau toujours en cours
 *       1 : niveau gagne
 *      -1 : niveau perdu (joueur touche ou temps ecoule)
 * ---------------------------------------------------------------------------- */
int partie_maj(t_partie *p, int dx_joueur, int tirer, long frame,
               int zone_largeur, int zone_hauteur)
{
    /* Premiere frame : on memorise le numero pour calculer le temps ecoule. */
    if (p->niveau.frame_debut == 0) p->niveau.frame_debut = frame;

    niveau_maj_temps(&p->niveau, frame);
    if (p->niveau.decompte_actif) {
        /* Le joueur ne peut ni bouger ni tirer pendant le decompte. */
        return 0;
    }

    /* 1) Joueur */
    joueur_deplacer(&p->joueur, dx_joueur, zone_largeur);
    joueur_maj_bonus(&p->joueur);
    if (tirer) joueur_tirer(p);

    /* 2) Mises a jour des entites */
    bulles_maj_liste(p->niveau.bulles, zone_largeur, zone_hauteur);
    projectiles_maj(p->niveau.projectiles);
    eclairs_maj(p->niveau.eclairs, zone_hauteur);
    bonus_maj(p->niveau.bonus, zone_hauteur);
    niveau_boss_maj(&p->niveau, zone_largeur);
    niveau_boss_genere_bulles(&p->niveau, frame, zone_largeur, zone_hauteur);
    niveau_generer_eclairs(&p->niveau);

    /* 3) Collisions */
    traiter_collisions_projectiles_bulles(p, zone_largeur, zone_hauteur);
    traiter_collisions_projectiles_boss(p);
    traiter_ramassage_bonus(p);

    /* 4) Le joueur est-il mort ? */
    if (joueur_touche_par_bulle(p) ||
        joueur_touche_par_eclair(p) ||
        joueur_touche_par_boss(p)) {
        p->joueur.vivant = 0;
        p->joueur.vies--;
        return -1;
    }

    /* 5) Nettoyage des entites desactivees */
    projectiles_purger(&p->niveau.projectiles);
    eclairs_purger(&p->niveau.eclairs);
    bonus_purger(&p->niveau.bonus);

    /* 6) Conditions de fin de niveau */
    if (niveau_termine(&p->niveau)) {
        /* Bonus de temps : on recompense les joueurs rapides. */
        p->score += p->niveau.temps_restant * 10;
        return 1;
    }
    if (p->niveau.temps_restant <= 0 && !p->niveau.decompte_actif) return -1;
    return 0;
}

/* ----------------------------------------------------------------------------
 *  partie_niveau_suivant : libere le niveau courant et en initialise
 *  le suivant. Retourne 0 si on est deja au dernier (= partie gagnee).
 * ---------------------------------------------------------------------------- */
int partie_niveau_suivant(t_partie *p, int zone_largeur, int zone_hauteur)
{
    niveau_liberer(&p->niveau);
    p->niveau_courant++;
    if (p->niveau_courant > NB_NIVEAUX) return 0;
    joueur_replacer(&p->joueur, zone_largeur, zone_hauteur);
    niveau_init(&p->niveau, p->niveau_courant, zone_largeur, zone_hauteur);
    return 1;
}
