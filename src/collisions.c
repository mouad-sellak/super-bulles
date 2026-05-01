/* ============================================================================
 *  collisions.c - Detection des collisions (couche metier)
 *
 *  Le sujet recommande des approches simples basees sur des formes
 *  geometriques regulieres : rectangle-rectangle, rectangle-cercle.
 *  C'est exactement ce que ce module implemente, sans aucun appel a
 *  Allegro (les fonctions ne lisent que des coordonnees).
 *
 *  - Joueur vs bulle      : rect-cercle  (rect = boite englobante perso)
 *  - Joueur vs eclair     : rect-cercle  (cercle = halo de l'eclair)
 *  - Projectile vs bulle  : rect-cercle  (le projectile est un fin rect)
 *  - Joueur vs boss       : rect-rect
 *  - Projectile vs boss   : rect-rect
 *  - Joueur vs bonus      : rect-rect
 * ============================================================================ */

#include "collisions.h"

/* ----------------------------------------------------------------------------
 *  collision_rect_cercle
 *
 *  Methode "point le plus proche" :
 *      1. On clamp le centre du cercle dans le rectangle, ce qui donne
 *         le point P du rectangle le plus proche du centre.
 *      2. Si la distance entre le centre et P est <= rayon,
 *         alors il y a collision.
 *
 *  Cette approche est exacte et tres legere (pas de sqrt).
 * ---------------------------------------------------------------------------- */
int collision_rect_cercle(float rx, float ry, int rw, int rh,
                          float cx, float cy, int rayon)
{
    float px = cx;
    float py = cy;
    if (px < rx)        px = rx;
    if (px > rx + rw)   px = rx + rw;
    if (py < ry)        py = ry;
    if (py > ry + rh)   py = ry + rh;
    float dx = cx - px;
    float dy = cy - py;
    return (dx * dx + dy * dy) <= (float)(rayon * rayon);
}

/* ----------------------------------------------------------------------------
 *  collision_projectile_bulle
 *
 *  On modelise le projectile comme un petit rectangle vertical,
 *  puis on reutilise collision_rect_cercle.
 *  Si le projectile n'est pas actif, on retourne 0 immediatement.
 * ---------------------------------------------------------------------------- */
int collision_projectile_bulle(t_projectile *p, t_bulle *b)
{
    if (!p->actif) return 0;
    return collision_rect_cercle(p->x - PROJECTILE_LARGEUR / 2.0f, p->y,
                                 PROJECTILE_LARGEUR, 18,
                                 b->x, b->y, b->rayon);
}

/* ----------------------------------------------------------------------------
 *  collision_rect_rect
 *
 *  Test "AABB" (Axis-Aligned Bounding Box) classique :
 *      les deux rectangles se chevauchent si et seulement si
 *      ni l'un n'est strictement a gauche/droite/au-dessus/en-dessous
 *      de l'autre. C'est exactement la formule du cours 4 :
 *          x1 <= x2+w2  &&  x2 <= x1+w1  &&
 *          y1 <= y2+h2  &&  y2 <= y1+h1.
 * ---------------------------------------------------------------------------- */
int collision_rect_rect(float x1, float y1, int w1, int h1,
                        float x2, float y2, int w2, int h2)
{
    return (x1 <= x2 + w2 && x2 <= x1 + w1 &&
            y1 <= y2 + h2 && y2 <= y1 + h1);
}
