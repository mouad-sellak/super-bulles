#ifndef TYPES_H
#define TYPES_H

#include "constants.h"

/* ============================================================
 *  Super Bulles - Types de donnees
 *  La couche metier ne depend pas d'Allegro :
 *  les structures contiennent uniquement les donnees logiques
 *  necessaires aux regles du jeu.
 * ============================================================ */

/* ----- Joueur ----- */
typedef struct {
    float x, y;       /* position du coin sup. gauche */
    int   largeur;
    int   hauteur;
    int   dx;         /* direction (-1,0,+1) */
    int   vies;
    int   vivant;     /* 1 si vivant, 0 sinon */
    int   nb_tirs_max;          /* arme : nb tirs simultanes autorise */
    int   bonus_arme_restant;   /* nb de frames restantes pour le bonus */
} t_joueur;

/* ----- Projectile (tir vers le haut) ----- */
typedef struct s_projectile {
    float x, y;
    int   actif;        /* 1 si encore en jeu */
    struct s_projectile *suivant;
} t_projectile;

/* ----- Bulle ----- */
typedef struct s_bulle {
    float x, y;          /* position du centre */
    float dx, dy;        /* vecteur vitesse */
    int   taille;        /* indice 0..NB_TAILLES_BULLES-1 (0 = plus grosse) */
    int   rayon;         /* rayon en pixels (calcule a partir de taille) */
    int   contient_bonus;/* 1 si elle laissera tomber un bonus */
    struct s_bulle *suivant;
} t_bulle;

/* ----- Eclair lance par certaines bulles ----- */
typedef struct s_eclair {
    float x, y;
    int   actif;
    struct s_eclair *suivant;
} t_eclair;

/* ----- Bonus tombant (amelioration d'arme) ----- */
typedef struct s_bonus {
    float x, y;
    int   taille;
    int   actif;
    struct s_bonus *suivant;
} t_bonus;

/* ----- Boss ----- */
typedef struct {
    float x, y;
    int   largeur;
    int   hauteur;
    float dx, dy;
    int   vies;
    int   vies_max;
    int   actif;
} t_boss;

/* ----- Niveau ----- */
typedef struct {
    int   numero;
    int   temps_initial;       /* en secondes */
    int   temps_restant;       /* en secondes */
    long  frame_debut;         /* numero de frame au demarrage */
    int   decompte_actif;      /* 1 pendant les 3 secondes de decompte */
    int   nb_bulles_initiales;
    /* Listes chainees d'entites dynamiques */
    t_bulle      *bulles;
    t_projectile *projectiles;
    t_eclair     *eclairs;
    t_bonus      *bonus;
    /* Boss : present uniquement au dernier niveau */
    t_boss       *boss;
} t_niveau;

/* ----- Partie ----- */
typedef struct {
    char     pseudo[PSEUDO_MAX + 1];
    int      niveau_courant;     /* 1..NB_NIVEAUX */
    int      score;
    t_joueur joueur;
    t_niveau niveau;
} t_partie;

/* ----- Entree de sauvegarde ----- */
typedef struct {
    char pseudo[PSEUDO_MAX + 1];
    int  dernier_niveau;
    int  score;
} t_sauvegarde;

/* ----- Score (extension classement) ----- */
typedef struct {
    char pseudo[PSEUDO_MAX + 1];
    int  score;
} t_score;

#endif
