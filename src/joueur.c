/* ============================================================================
 *  joueur.c - Implementation du module joueur (couche metier)
 *
 *  Toutes les regles concernant le personnage sont ici. Aucune fonction
 *  Allegro n'est utilisee : la couche graphique se contente de lire les
 *  champs (x, y, largeur, hauteur, vies, ...) pour dessiner.
 * ============================================================================ */

#include "joueur.h"

/* ----------------------------------------------------------------------------
 *  joueur_init
 *
 *  Place le joueur au centre bas de la zone de jeu, lui donne ses
 *  vies de depart et son arme de base (1 seul tir simultane).
 * ---------------------------------------------------------------------------- */
void joueur_init(t_joueur *j, int zone_largeur, int zone_hauteur)
{
    /* Dimensions calculees a partir de la zone de jeu (responsive). */
    j->largeur = (int)(zone_largeur * JOUEUR_LARGEUR_RATIO);
    j->hauteur = (int)(zone_hauteur * JOUEUR_HAUTEUR_RATIO);

    /* Position : centre horizontalement, juste au-dessus du sol. */
    j->x = (zone_largeur - j->largeur) / 2.0f;
    j->y = (float)(zone_hauteur - j->hauteur - 5);

    j->dx = 0;
    j->vies = JOUEUR_VIES_INIT;
    j->vivant = 1;

    /* Arme de base : un seul tir a la fois (cf. cahier des charges). */
    j->nb_tirs_max = PROJECTILE_MAX_DEFAUT;
    j->bonus_arme_restant = 0;
}

/* ----------------------------------------------------------------------------
 *  joueur_replacer
 *
 *  Remet le joueur en bas-centre sans toucher au compteur de vies.
 *  Utilise quand on change de niveau ou apres une mort.
 * ---------------------------------------------------------------------------- */
void joueur_replacer(t_joueur *j, int zone_largeur, int zone_hauteur)
{
    j->x = (zone_largeur - j->largeur) / 2.0f;
    j->y = (float)(zone_hauteur - j->hauteur - 5);
    j->dx = 0;
    j->vivant = 1;
    /* Le bonus d'arme ne survit pas a un changement de niveau. */
    j->nb_tirs_max = PROJECTILE_MAX_DEFAUT;
    j->bonus_arme_restant = 0;
}

/* ----------------------------------------------------------------------------
 *  joueur_deplacer
 *
 *  Deplace horizontalement le joueur d'une fraction de pixel par frame.
 *  dx = -1 : vers la gauche, +1 vers la droite, 0 immobile.
 *  Bloque sur les bords (le personnage ne peut pas sortir de la zone).
 * ---------------------------------------------------------------------------- */
void joueur_deplacer(t_joueur *j, int dx, int zone_largeur)
{
    j->dx = dx;
    j->x += dx * JOUEUR_VITESSE;

    /* Clamping : on garde le joueur dans [0, zone_largeur - largeur]. */
    if (j->x < 0) j->x = 0;
    if (j->x + j->largeur > zone_largeur) j->x = zone_largeur - j->largeur;
}

/* ----------------------------------------------------------------------------
 *  joueur_maj_bonus
 *
 *  Decremente le timer du bonus d'arme. Quand il atteint 0, on revient
 *  a l'arme de base.
 * ---------------------------------------------------------------------------- */
void joueur_maj_bonus(t_joueur *j)
{
    if (j->bonus_arme_restant > 0) {
        j->bonus_arme_restant--;
        if (j->bonus_arme_restant == 0) {
            j->nb_tirs_max = PROJECTILE_MAX_DEFAUT;
        }
    }
}

/* ----------------------------------------------------------------------------
 *  joueur_activer_bonus
 *
 *  Active l'arme amelioree : tirs multiples pendant BONUS_DUREE_FRAMES.
 *  Si un bonus est deja actif, le timer est simplement reinitialise.
 * ---------------------------------------------------------------------------- */
void joueur_activer_bonus(t_joueur *j)
{
    j->nb_tirs_max = PROJECTILE_MAX_BONUS;
    j->bonus_arme_restant = BONUS_DUREE_FRAMES;
}
