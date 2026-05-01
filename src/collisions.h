#ifndef COLLISIONS_H
#define COLLISIONS_H

#include "types.h"

/* Collision rectangle/cercle (utilise pour joueur vs bulle, joueur vs eclair). */
int collision_rect_cercle(float rx, float ry, int rw, int rh,
                          float cx, float cy, int rayon);

/* Collision projectile (segment vertical fin) vs cercle bulle. */
int collision_projectile_bulle(t_projectile *p, t_bulle *b);

/* Collision rectangle/rectangle (joueur vs bonus, joueur vs boss). */
int collision_rect_rect(float x1, float y1, int w1, int h1,
                        float x2, float y2, int w2, int h2);

#endif
