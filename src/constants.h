#ifndef CONSTANTS_H
#define CONSTANTS_H

/* ============================================================
 *  Super Bulles - Constantes globales
 *  Toutes les dimensions sont calculees a partir de SCREEN_W
 *  et SCREEN_H pour respecter la contrainte d'adaptabilite.
 * ============================================================ */

/* Resolution par defaut (modifiable) */
#define LARGEUR_FENETRE 1024
#define HAUTEUR_FENETRE 720

/* Hauteur de la zone d'informations (HUD) en bas, en proportion */
#define HUD_RATIO 0.10

/* Niveaux */
#define NB_NIVEAUX 4
#define NIVEAU_ECLAIRS 3   /* a partir du niveau 3 : eclairs */
#define NIVEAU_BOSS   4    /* dernier niveau : boss */

/* Joueur */
#define JOUEUR_LARGEUR_RATIO  0.045
#define JOUEUR_HAUTEUR_RATIO  0.07
#define JOUEUR_VITESSE        6
#define JOUEUR_VIES_INIT      3

/* Bulles : 4 tailles, indice 0 = la plus grosse, 3 = la plus petite */
#define NB_TAILLES_BULLES 4
#define BULLE_RAYON_MAX_RATIO 0.06   /* rayon de la plus grosse bulle */

/* Physique des bulles */
#define GRAVITE 0.25
#define VITESSE_X_INIT 3
#define BOND_HAUTEUR_RATIO 0.55  /* hauteur du rebond / zone de jeu */

/* Projectiles */
#define PROJECTILE_VITESSE   10
#define PROJECTILE_LARGEUR   4
#define PROJECTILE_MAX_DEFAUT 1   /* 1 tir simultane par defaut */
#define PROJECTILE_MAX_BONUS  3   /* avec arme amelioree */

/* Eclairs */
#define ECLAIR_VITESSE 5
#define ECLAIR_LARGEUR 6
#define ECLAIR_PROBA   400  /* 1 chance sur ECLAIR_PROBA par bulle/frame */

/* Bonus armes */
#define BONUS_DUREE_FRAMES 600  /* ~10s a 60 fps */
#define BONUS_VITESSE_CHUTE 3
#define BONUS_TAILLE_RATIO 0.04

/* Boss */
#define BOSS_VIES         10
#define BOSS_LARGEUR_RATIO 0.18
#define BOSS_HAUTEUR_RATIO 0.20
#define BOSS_VITESSE_INIT  2

/* Temps */
#define FPS 60
#define TEMPS_NIVEAU_INIT 95  /* secondes */
#define DECOMPTE_DEPART   3   /* secondes avant le debut du niveau */

/* Fichier de sauvegarde */
#define FICHIER_SAUVEGARDE "sauvegardes.txt"
#define FICHIER_SCORES     "scores.txt"

/* Limites */
#define PSEUDO_MAX 20
#define NB_SAUVEGARDES_MAX 50

/* Etats du jeu */
#define ETAT_MENU       0
#define ETAT_REGLES     1
#define ETAT_SAISIE     2
#define ETAT_JEU        3
#define ETAT_FIN_NIVEAU 4
#define ETAT_VICTOIRE   5
#define ETAT_DEFAITE    6
#define ETAT_QUITTER    7

/* Menu : items */
#define MENU_REGLES         0
#define MENU_NOUVELLE       1
#define MENU_REPRENDRE      2
#define MENU_SCORES         3
#define MENU_QUITTER        4
#define NB_ITEMS_MENU       5

#endif
