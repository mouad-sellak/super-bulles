#ifndef AFFICHAGE_H
#define AFFICHAGE_H

/* ============================================================================
 *  affichage.h - Couche graphique du jeu Super Bulles
 *
 *  Ce module est la SEULE partie du programme (avec ihm.c et menu.c) qui
 *  inclut <allegro.h>. Toutes les routines de dessin reposent uniquement
 *  sur les primitives vues en cours :
 *      rectfill, rect, circle, circlefill, line, triangle, putpixel,
 *      textprintf_ex, blit, clear_to_color.
 *
 *  Les fonctions sont organisees en 3 groupes :
 *    1) Helpers d'arriere-plan  (ciel, nuage, arbre, montagne, soleil ...)
 *    2) Helpers d'IHM           (banniere, bouton arrondi, parchemin)
 *    3) Helpers d'entites de jeu (bulle, joueur, projectile, eclair, boss)
 *    4) Ecrans complets         (decor d'un niveau, victoire, defaite ...)
 *
 *  Le but est d'imiter le style "cartoon dessine" des images d'inspiration
 *  fournies, mais sans utiliser de bitmaps : tout est trace par primitives
 *  de maniere parametrique (responsive a SCREEN_W / SCREEN_H).
 * ============================================================================ */

#include <allegro.h>
#include "types.h"

/* -------------------------------------------------------------------------- */
/*  Cycle de vie du double buffer                                             */
/* -------------------------------------------------------------------------- */

/* Cree le double buffer (bitmap aux dimensions de l'ecran). */
BITMAP *affichage_creer_buffer(void);

/* Detruit proprement le double buffer (libere la memoire video). */
void affichage_detruire_buffer(BITMAP *page);

/* Recopie le double buffer a l'ecran (technique du double buffer du cours 2). */
void affichage_flush(BITMAP *page);

/* -------------------------------------------------------------------------- */
/*  Helpers d'arriere-plan                                                    */
/* -------------------------------------------------------------------------- */

/* Remplit une zone d'un degrade vertical (par bandes horizontales). */
void afh_degrade_vertical(BITMAP *page, int x1, int y1, int x2, int y2,
                          int r1, int g1, int b1, int r2, int g2, int b2);

/* Dessine un nuage cartoon (groupe de cercles blancs). */
void afh_nuage(BITMAP *page, int xc, int yc, int taille);

/* Dessine un soleil orange/jaune avec halo. */
void afh_soleil(BITMAP *page, int xc, int yc, int rayon);

/* Dessine une montagne / colline verte arrondie. */
void afh_montagne(BITMAP *page, int xc, int y_pied, int largeur, int hauteur,
                  int r, int g, int b);

/* Dessine un arbre cartoon (tronc + houppier). */
void afh_arbre(BITMAP *page, int x_pied, int y_pied, int taille);

/* Dessine une bande d'herbe (vert clair / vert fonce). */
void afh_herbe(BITMAP *page, int x1, int y, int x2, int hauteur);

/* Dessine une bande de terre (marron avec petits cailloux). */
void afh_terre(BITMAP *page, int x1, int y1, int x2, int y2);

/* Dessine de l'eau bleue (bandes degradees + reflets clairs). */
void afh_eau(BITMAP *page, int x1, int y1, int x2, int y2);

/* Dessine un chateau dore (tour + creneaux + drapeau). */
void afh_chateau(BITMAP *page, int x_pied, int y_pied, int taille);

/* Dessine la silhouette d'une ile flottante (style ciel/nuages). */
void afh_ile_flottante(BITMAP *page, int xc, int y_haut,
                       int largeur, int hauteur);

/* -------------------------------------------------------------------------- */
/*  Helpers d'IHM                                                             */
/* -------------------------------------------------------------------------- */

/* Dessine une banniere style "drapeau" (rectangle beige avec triangles
 * aux deux bouts) et son texte centre. */
void afh_banniere(BITMAP *page, int xc, int yc, int largeur, int hauteur,
                  const char *texte);

/* Dessine un bouton "rectangle arrondi" colore avec ombre, texte centre,
 * et halo si selectionne. couleur_id : 0=vert, 1=rouge, 2=orange, 3=beige. */
void afh_bouton(BITMAP *page, int x, int y, int w, int h,
                int couleur_id, const char *texte, int selectionne);

/* Dessine un parchemin deroule (style "rouleau ancien"). */
void afh_parchemin(BITMAP *page, int x1, int y1, int x2, int y2);

/* -------------------------------------------------------------------------- */
/*  Decors complets de niveau                                                 */
/* -------------------------------------------------------------------------- */

/* Decor du niveau (selon numero) : ciel, montagnes, arbres, sol... */
void affichage_decor(BITMAP *page, int zone_largeur, int zone_hauteur,
                     int numero_niveau);

/* HUD en bas de l'ecran : pseudo, score, vies, temps, niveau, bonus. */
void affichage_hud(BITMAP *page, const t_partie *partie);

/* -------------------------------------------------------------------------- */
/*  Entites en jeu                                                            */
/* -------------------------------------------------------------------------- */

/* Joueur : sprite cartoon (corps + casque + yeux + bras). */
void affichage_joueur(BITMAP *page, const t_joueur *j);

/* Bulles type Pang : sphere coloree avec reflet blanc et halo plus sombre. */
void affichage_bulles(BITMAP *page, const t_bulle *liste);

/* Projectiles : eclat lumineux jaune-orange. */
void affichage_projectiles(BITMAP *page, const t_projectile *liste);

/* Eclairs : zigzag blanc/bleu electrique. */
void affichage_eclairs(BITMAP *page, const t_eclair *liste, int zone_hauteur);

/* Bonus tombants : petite caisse avec etoile. */
void affichage_bonus(BITMAP *page, const t_bonus *liste);

/* Boss : creature avec yeux + barre de vie au-dessus. */
void affichage_boss(BITMAP *page, const t_boss *boss);

/* -------------------------------------------------------------------------- */
/*  Surcouches et messages                                                    */
/* -------------------------------------------------------------------------- */

/* Decompte 3..2..1..GO ! affiche au centre de la zone de jeu. */
void affichage_decompte(BITMAP *page, int seconde, int zone_largeur,
                        int zone_hauteur);

/* Encadre central pour les messages (fin de niveau, etc.). */
void affichage_message_central(BITMAP *page, const char *titre,
                               const char *message,
                               int zone_largeur, int zone_hauteur);

/* Animation de victoire finale (feux d'artifice + texte). */
void affichage_animation_victoire(BITMAP *page, int frame,
                                  int zone_largeur, int zone_hauteur);

/* Animation de defaite (pluie qui tombe + texte sombre). */
void affichage_animation_defaite(BITMAP *page, int frame,
                                 int zone_largeur, int zone_hauteur);

#endif
