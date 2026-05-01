/* ============================================================================
 *  affichage.c - Couche graphique du jeu Super Bulles
 *
 *  Imite le style cartoon des images d'inspiration (collines vertes,
 *  arbres, soleil orange, nuages, banniere "Super Bulles", boutons
 *  arrondis, bulles a reflets, ile flottante, parchemin, feux d'artifice
 *  et pluie). Tout est dessine au moyen des primitives Allegro vues en
 *  cours - aucune image bitmap n'est chargee.
 * ============================================================================ */

#include "affichage.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

/* ===========================================================================
 *  CYCLE DE VIE DU DOUBLE BUFFER (cours 2)
 * =========================================================================== */

BITMAP *affichage_creer_buffer(void)
{
    /* Une bitmap memoire aux dimensions de l'ecran : on dessinera tout
     * dessus, puis un seul blit() vers `screen` pour eviter les clignotements. */
    return create_bitmap(SCREEN_W, SCREEN_H);
}

void affichage_detruire_buffer(BITMAP *page)
{
    if (page != NULL) destroy_bitmap(page);
}

void affichage_flush(BITMAP *page)
{
    blit(page, screen, 0, 0, 0, 0, SCREEN_W, SCREEN_H);
}

/* ===========================================================================
 *  HELPERS D'ARRIERE-PLAN
 *
 *  Ces fonctions n'ont aucune dependance vis-a-vis du jeu : on peut les
 *  utiliser pour composer n'importe quel decor.
 * =========================================================================== */

/* Degrade vertical : interpole les composantes RVB ligne par ligne. */
void afh_degrade_vertical(BITMAP *page, int x1, int y1, int x2, int y2,
                          int r1, int g1, int b1, int r2, int g2, int b2)
{
    int hauteur = y2 - y1;
    if (hauteur <= 0) return;
    int y;
    for (y = y1; y <= y2; y++) {
        float t = (float)(y - y1) / (float)hauteur;
        int r = (int)(r1 + (r2 - r1) * t);
        int g = (int)(g1 + (g2 - g1) * t);
        int b = (int)(b1 + (b2 - b1) * t);
        hline(page, x1, y, x2, makecol(r, g, b));
    }
}

/* Nuage cartoon : 5 cercles blancs qui se chevauchent + bords gris clair. */
void afh_nuage(BITMAP *page, int xc, int yc, int taille)
{
    int blanc      = makecol(255, 255, 255);
    int blanc_doux = makecol(225, 225, 235);
    /* "Bulles" du nuage : centrale + 4 satellites */
    circlefill(page, xc,            yc,             taille,            blanc_doux);
    circlefill(page, xc - taille,   yc + taille/4,  (int)(taille*0.7), blanc_doux);
    circlefill(page, xc + taille,   yc + taille/4,  (int)(taille*0.7), blanc_doux);
    circlefill(page, xc - taille/2, yc - taille/2,  (int)(taille*0.6), blanc_doux);
    circlefill(page, xc + taille/2, yc - taille/2,  (int)(taille*0.6), blanc_doux);
    /* Highlight central plus clair pour donner un effet "fluffy" */
    circlefill(page, xc - 2, yc - 2, (int)(taille*0.55), blanc);
    circlefill(page, xc + taille/3, yc + taille/3, (int)(taille*0.4), blanc);
}

/* Soleil : grand cercle orange + halo plus clair derriere. */
void afh_soleil(BITMAP *page, int xc, int yc, int rayon)
{
    int halo   = makecol(255, 220, 130);
    int orange = makecol(255, 150,  60);
    int rouge  = makecol(255, 110,  60);
    int jaune  = makecol(255, 230, 140);
    /* Halo : 3 cercles concentriques de rayon decroissant */
    circlefill(page, xc, yc, rayon + 12, halo);
    circlefill(page, xc, yc, rayon,      orange);
    circlefill(page, xc, yc, rayon - 5,  rouge);
    /* Reflet : tache claire en haut a gauche */
    circlefill(page, xc - rayon/3, yc - rayon/3, rayon/4, jaune);
}

/* Montagne / colline verte arrondie : gros demi-cercle vert fonce + texture
 * de petits points plus clairs (effet "pommele" de l'image d'inspiration). */
void afh_montagne(BITMAP *page, int xc, int y_pied, int largeur, int hauteur,
                  int r, int g, int b)
{
    int couleur_principale = makecol(r, g, b);
    int couleur_clair      = makecol(r + 40, g + 40, b + 30);
    /* Une ellipse approchee par un demi-cercle deforme : on dessine
     * des hlines de longueur croissante de bas en haut. */
    int y;
    for (y = 0; y < hauteur; y++) {
        float t = (float)y / (float)hauteur;
        int demi = (int)(largeur * sqrt(1.0f - t * t) / 2.0f);
        hline(page, xc - demi, y_pied - y, xc + demi, couleur_principale);
    }
    /* Petits points clairs aleatoires pour la texture (effet feuillage) */
    int i;
    for (i = 0; i < hauteur * 2; i++) {
        int dx = (rand() % largeur) - largeur / 2;
        int dy = -(rand() % hauteur);
        /* Verifie qu'on est sous la courbe de la montagne avant de tracer */
        float t = (float)(-dy) / (float)hauteur;
        int demi = (int)(largeur * sqrt(1.0f - t * t) / 2.0f);
        if (dx >= -demi && dx <= demi) {
            circlefill(page, xc + dx, y_pied + dy, 2, couleur_clair);
        }
    }
}

/* Arbre cartoon : tronc marron avec branches simples + houppier vert. */
void afh_arbre(BITMAP *page, int x_pied, int y_pied, int taille)
{
    int marron       = makecol(110,  70,  40);
    int marron_clair = makecol(150, 100,  60);
    int vert_fonce   = makecol( 35, 110,  45);
    int vert_clair   = makecol( 70, 160,  60);

    int hauteur_tronc  = taille * 2;
    int largeur_tronc  = taille / 3;
    /* Tronc : rectangle marron avec ombre */
    rectfill(page,
             x_pied - largeur_tronc / 2, y_pied - hauteur_tronc,
             x_pied + largeur_tronc / 2, y_pied,
             marron);
    line(page,
         x_pied - largeur_tronc / 2 + 2, y_pied - hauteur_tronc,
         x_pied - largeur_tronc / 2 + 2, y_pied,
         marron_clair);
    /* Houppier : superposition de cercles verts */
    int yc = y_pied - hauteur_tronc - taille / 2;
    int r  = taille * 2;
    circlefill(page, x_pied - taille,     yc,           r * 3 / 4, vert_fonce);
    circlefill(page, x_pied + taille,     yc,           r * 3 / 4, vert_fonce);
    circlefill(page, x_pied,              yc - taille,  r * 3 / 4, vert_fonce);
    circlefill(page, x_pied,              yc,           r,         vert_fonce);
    /* Reflets lumineux sur le houppier */
    int i;
    for (i = 0; i < 25; i++) {
        int dx = (rand() % (r * 2)) - r;
        int dy = (rand() % (r * 2)) - r;
        if (dx * dx + dy * dy <= r * r) {
            circlefill(page, x_pied + dx, yc + dy, 2, vert_clair);
        }
    }
}

/* Bande d'herbe : vert clair sur le dessus + brins individuels. */
void afh_herbe(BITMAP *page, int x1, int y, int x2, int hauteur)
{
    int vert_clair = makecol( 80, 180,  60);
    int vert_brin  = makecol(120, 220,  80);
    rectfill(page, x1, y, x2, y + hauteur, vert_clair);
    /* Brins d'herbe verticaux */
    int x;
    for (x = x1; x < x2; x += 4) {
        int h_brin = 3 + (rand() % 4);
        line(page, x, y, x, y - h_brin, vert_brin);
    }
}

/* Bande de terre : marron + cailloux ronds plus clairs. */
void afh_terre(BITMAP *page, int x1, int y1, int x2, int y2)
{
    int marron        = makecol(110,  75,  45);
    int marron_clair  = makecol(160, 115,  70);
    int marron_fonce  = makecol( 70,  45,  25);
    rectfill(page, x1, y1, x2, y2, marron);
    /* Petits cailloux dispersees */
    int i;
    int nb = (x2 - x1) / 8;
    for (i = 0; i < nb; i++) {
        int x = x1 + (rand() % (x2 - x1));
        int y = y1 + (rand() % (y2 - y1));
        int r = 2 + (rand() % 3);
        circlefill(page, x, y, r, marron_clair);
        circle(page, x, y, r, marron_fonce);
    }
}

/* Eau : grand rectangle bleu degrade + lignes de reflets clairs. */
void afh_eau(BITMAP *page, int x1, int y1, int x2, int y2)
{
    afh_degrade_vertical(page, x1, y1, x2, y2,
                         60, 130, 175,
                         30,  80, 130);
    /* Reflets horizontaux clairs */
    int reflet = makecol(140, 200, 230);
    int i;
    for (i = 0; i < 12; i++) {
        int y = y1 + (rand() % (y2 - y1));
        int x_deb = x1 + (rand() % ((x2 - x1) / 2));
        int x_fin = x_deb + 20 + (rand() % 60);
        if (x_fin > x2) x_fin = x2;
        line(page, x_deb, y, x_fin, y, reflet);
    }
}

/* Chateau dore : tour avec creneaux + petite porte + drapeau. */
void afh_chateau(BITMAP *page, int x_pied, int y_pied, int taille)
{
    int dore        = makecol(230, 200,  80);
    int dore_fonce  = makecol(180, 150,  50);
    int marron      = makecol(110,  70,  40);
    int rouge       = makecol(220,  60,  60);
    int largeur     = taille;
    int hauteur     = taille * 2;
    /* Tour principale */
    rectfill(page, x_pied - largeur/2, y_pied - hauteur,
             x_pied + largeur/2, y_pied, dore);
    rect(page, x_pied - largeur/2, y_pied - hauteur,
         x_pied + largeur/2, y_pied, dore_fonce);
    /* Creneaux en haut (rectangles alternes) */
    int nb = 4, i;
    int lc = largeur / nb;
    for (i = 0; i < nb; i++) {
        if (i % 2 == 0) {
            rectfill(page,
                     x_pied - largeur/2 + i * lc,
                     y_pied - hauteur - lc/2,
                     x_pied - largeur/2 + (i+1) * lc,
                     y_pied - hauteur,
                     dore);
        }
    }
    /* Porte */
    rectfill(page, x_pied - largeur/8, y_pied - hauteur/3,
             x_pied + largeur/8, y_pied, marron);
    /* Drapeau */
    line(page, x_pied, y_pied - hauteur - lc/2,
         x_pied, y_pied - hauteur - lc/2 - 12, marron);
    rectfill(page, x_pied, y_pied - hauteur - lc/2 - 12,
             x_pied + 8, y_pied - hauteur - lc/2 - 6, rouge);
}

/* Ile flottante : plateforme dessus + base rocheuse en pointe + nuages. */
void afh_ile_flottante(BITMAP *page, int xc, int y_haut,
                       int largeur, int hauteur)
{
    int herbe_haut = makecol(120, 200,  90);
    int pierre     = makecol(190, 175, 140);
    int pierre_f   = makecol(140, 125,  95);
    /* Dessus plat (en ellipse aplatie) */
    int y;
    for (y = 0; y < hauteur / 4; y++) {
        float t = (float)y / (float)(hauteur / 4);
        int demi = (int)(largeur * (1.0f - t * t * 0.1f) / 2.0f);
        hline(page, xc - demi, y_haut + y, xc + demi, pierre);
    }
    /* Bordure d'herbe sur la tranche superieure */
    rectfill(page, xc - largeur / 2, y_haut, xc + largeur / 2,
             y_haut + 8, herbe_haut);
    /* Base rocheuse triangulaire qui descend */
    triangle(page,
             xc - largeur / 2 + 10, y_haut + hauteur / 4,
             xc + largeur / 2 - 10, y_haut + hauteur / 4,
             xc,                    y_haut + hauteur,
             pierre_f);
    /* Quelques traits sombres pour la texture rocheuse */
    int i;
    for (i = 0; i < 12; i++) {
        int x1 = xc - largeur / 3 + (rand() % (2 * largeur / 3));
        int y1 = y_haut + hauteur / 4 + (rand() % (3 * hauteur / 4));
        line(page, x1, y1, x1 + 4, y1 + 4, makecol(80, 70, 50));
    }
}

/* ===========================================================================
 *  HELPERS D'IHM (banniere, bouton, parchemin)
 * =========================================================================== */

/* Banniere style "drapeau" : rectangle beige central + triangles aux bouts. */
void afh_banniere(BITMAP *page, int xc, int yc, int largeur, int hauteur,
                  const char *texte)
{
    int beige       = makecol(235, 200, 145);
    int beige_fonce = makecol(170, 130,  80);
    int marron      = makecol(110,  70,  40);
    int x1 = xc - largeur / 2;
    int x2 = xc + largeur / 2;
    int y1 = yc - hauteur / 2;
    int y2 = yc + hauteur / 2;
    /* Triangles aux deux bouts (queues du ruban) */
    triangle(page, x1, y1, x1 - hauteur / 2, yc, x1, y2, beige_fonce);
    triangle(page, x2, y1, x2 + hauteur / 2, yc, x2, y2, beige_fonce);
    /* Corps central */
    rectfill(page, x1, y1, x2, y2, beige);
    rect(page, x1, y1, x2, y2, marron);
    /* Texte centre (font Allegro = 8 px par caractere environ) */
    if (texte != NULL) {
        int len = (int)strlen(texte) * 8;
        textprintf_ex(page, font, xc - len / 2, yc - 4, marron, -1,
                      "%s", texte);
    }
}

/* Bouton arrondi colore : rectangle avec coins "tronques" + ombre + texte.
 * couleur_id : 0=vert, 1=rouge, 2=orange, 3=beige  (correspond aux images). */
void afh_bouton(BITMAP *page, int x, int y, int w, int h,
                int couleur_id, const char *texte, int selectionne)
{
    int couleur, couleur_h, couleur_b;
    switch (couleur_id) {
        case 0: /* vert */
            couleur   = makecol( 95, 175,  65);
            couleur_h = makecol(140, 215, 105);
            couleur_b = makecol( 55, 120,  35);
            break;
        case 1: /* rouge */
            couleur   = makecol(220,  85,  55);
            couleur_h = makecol(245, 140, 100);
            couleur_b = makecol(150,  45,  25);
            break;
        case 2: /* orange */
            couleur   = makecol(235, 165,  55);
            couleur_h = makecol(255, 205, 100);
            couleur_b = makecol(170, 100,  20);
            break;
        case 3: /* beige */
        default:
            couleur   = makecol(235, 215, 170);
            couleur_h = makecol(255, 240, 200);
            couleur_b = makecol(170, 140,  85);
            break;
    }
    /* Ombre portee en bas */
    rectfill(page, x + 4, y + 4, x + w + 4, y + h + 4,
             makecol(30, 30, 45));
    /* Corps du bouton */
    rectfill(page, x, y, x + w, y + h, couleur);
    /* Bordure foncee */
    rect(page, x, y, x + w, y + h, couleur_b);
    rect(page, x + 1, y + 1, x + w - 1, y + h - 1, couleur_b);
    /* Highlight horizontal en haut (effet plastique) */
    rectfill(page, x + 4, y + 3, x + w - 4, y + h / 3, couleur_h);
    /* Halo de selection */
    if (selectionne) {
        rect(page, x - 3, y - 3, x + w + 3, y + h + 3,
             makecol(255, 255, 255));
        rect(page, x - 4, y - 4, x + w + 4, y + h + 4,
             makecol(255, 255, 100));
    }
    /* Texte : centre, blanc, avec ombre */
    if (texte != NULL) {
        int len = (int)strlen(texte) * 8;
        int tx  = x + (w - len) / 2;
        int ty  = y + (h - 8) / 2;
        textprintf_ex(page, font, tx + 1, ty + 1, makecol(0, 0, 0), -1,
                      "%s", texte);
        textprintf_ex(page, font, tx, ty, makecol(255, 255, 255), -1,
                      "%s", texte);
    }
}

/* Parchemin deroule : zone centrale beige + deux rouleaux marrons aux bouts. */
void afh_parchemin(BITMAP *page, int x1, int y1, int x2, int y2)
{
    int beige       = makecol(225, 200, 150);
    int beige_omb   = makecol(190, 160, 110);
    int marron      = makecol(120,  80,  45);
    int marron_f    = makecol( 75,  45,  20);
    int hauteur     = y2 - y1;
    int largeur_rou = hauteur / 3;
    /* Rouleau gauche (cylindre marron) */
    rectfill(page, x1, y1 - 6, x1 + largeur_rou, y2 + 6, marron);
    rect(page, x1, y1 - 6, x1 + largeur_rou, y2 + 6, marron_f);
    line(page, x1 + 5, y1 - 6, x1 + 5, y2 + 6, marron_f);
    /* Rouleau droit */
    rectfill(page, x2 - largeur_rou, y1 - 6, x2, y2 + 6, marron);
    rect(page, x2 - largeur_rou, y1 - 6, x2, y2 + 6, marron_f);
    line(page, x2 - 5, y1 - 6, x2 - 5, y2 + 6, marron_f);
    /* Page centrale */
    rectfill(page, x1 + largeur_rou, y1, x2 - largeur_rou, y2, beige);
    /* Ombrage haut/bas pour donner du volume */
    int i;
    for (i = 0; i < 6; i++) {
        line(page, x1 + largeur_rou, y1 + i,
             x2 - largeur_rou, y1 + i,
             beige_omb);
        line(page, x1 + largeur_rou, y2 - i,
             x2 - largeur_rou, y2 - i,
             beige_omb);
    }
}

/* ===========================================================================
 *  DECORS COMPLETS PAR NIVEAU
 * =========================================================================== */

/* Decor "foret/colline" pour les niveaux 1 et 2 (cf. image inspiration). */
static void decor_foret(BITMAP *page, int zone_w, int zone_h)
{
    /* Ciel : degrade gris-bleu (jour pommele) */
    afh_degrade_vertical(page, 0, 0, zone_w, zone_h * 5 / 8,
                         200, 215, 225,
                         140, 175, 200);
    /* Quelques nuages */
    afh_nuage(page,           zone_w / 6, zone_h / 8, 28);
    afh_nuage(page, zone_w * 4 / 5, zone_h / 10, 30);
    afh_nuage(page, zone_w / 2, zone_h / 12, 22);
    /* Soleil en haut a droite */
    afh_soleil(page, zone_w * 9 / 10, zone_h / 8, 40);
    /* Deux grandes collines vertes au fond */
    afh_montagne(page, zone_w / 4,
                 zone_h * 5 / 8, zone_w * 3 / 4, zone_h / 2,
                 50, 120, 60);
    afh_montagne(page, zone_w * 3 / 4,
                 zone_h * 5 / 8, zone_w * 3 / 4, zone_h / 2,
                 60, 130, 65);
    /* Deux arbres (gauche et droite) */
    afh_arbre(page, zone_w / 10,        zone_h * 7 / 8, zone_h / 32);
    afh_arbre(page, zone_w * 9 / 10,    zone_h * 7 / 8, zone_h / 32);
    /* Bande d'herbe */
    afh_herbe(page, 0, zone_h * 7 / 8 + 4, zone_w, zone_h / 24);
    /* Bande de terre */
    afh_terre(page, 0, zone_h * 7 / 8 + 4 + zone_h / 24,
              zone_w, zone_h);
}

/* Decor "ciel/ile flottante" pour les niveaux 3 et 4 (cf. image inspiration). */
static void decor_ciel(BITMAP *page, int zone_w, int zone_h)
{
    /* Ciel bleu profond du haut au bas */
    afh_degrade_vertical(page, 0, 0, zone_w, zone_h,
                          50, 110, 200,
                          25,  60, 140);
    /* Beaucoup de nuages dispersees */
    afh_nuage(page, zone_w / 5,       zone_h / 4, 35);
    afh_nuage(page, zone_w * 2 / 3,   zone_h / 8, 40);
    afh_nuage(page, zone_w / 8,       zone_h / 2, 25);
    afh_nuage(page, zone_w * 7 / 8,   zone_h * 3 / 5, 30);
    afh_nuage(page, zone_w / 2,       zone_h * 7 / 8, 50);
    /* Soleil */
    afh_soleil(page, zone_w * 9 / 10, zone_h / 6, 45);
    /* Petite ile flottante a droite avec un chateau */
    afh_ile_flottante(page, zone_w * 4 / 5, zone_h * 3 / 5,
                      zone_w / 5, zone_h / 4);
    afh_chateau(page, zone_w * 4 / 5, zone_h * 3 / 5, 28);
    /* Plateforme inferieure (sol) en pierre */
    afh_ile_flottante(page, zone_w / 2, zone_h * 7 / 8,
                      zone_w * 3 / 4, zone_h / 4);
}

/* Decor "boss" pour le niveau 4 : ciel rougeoyant, plus dramatique. */
static void decor_boss(BITMAP *page, int zone_w, int zone_h)
{
    /* Ciel rouge fonce / violet sombre */
    afh_degrade_vertical(page, 0, 0, zone_w, zone_h,
                         100,  20,  60,
                          40,   5,  30);
    /* Nuages noirs (gris fonce) */
    int i;
    for (i = 0; i < 6; i++) {
        int x = (rand() % zone_w);
        int y = (rand() % (zone_h / 2));
        int t = 20 + (rand() % 25);
        circlefill(page, x, y, t, makecol(60, 30, 60));
        circlefill(page, x + t/2, y, t, makecol(60, 30, 60));
    }
    /* Lune rougeoyante */
    afh_soleil(page, zone_w * 7 / 8, zone_h / 7, 55);
    /* Sol pierreux sombre */
    afh_terre(page, 0, zone_h * 7 / 8, zone_w, zone_h);
}

void affichage_decor(BITMAP *page, int zone_largeur, int zone_hauteur,
                     int numero_niveau)
{
    /* Fond pleine page (au cas ou) */
    clear_to_color(page, makecol(15, 15, 25));
    switch (numero_niveau) {
        case 1:
        case 2:
            decor_foret(page, zone_largeur, zone_hauteur);
            break;
        case 3:
            decor_ciel(page, zone_largeur, zone_hauteur);
            break;
        case 4:
            decor_boss(page, zone_largeur, zone_hauteur);
            break;
        default:
            decor_foret(page, zone_largeur, zone_hauteur);
            break;
    }
    /* Cadre exterieur stylise */
    rect(page, 0, 0, zone_largeur - 1, zone_hauteur - 1,
         makecol(30, 30, 50));
}

/* ===========================================================================
 *  HUD (zone d'informations en bas)
 * =========================================================================== */

void affichage_hud(BITMAP *page, const t_partie *partie)
{
    int hud_y = SCREEN_H - (int)(SCREEN_H * HUD_RATIO);
    /* Fond du HUD : barre marron/grisee avec bordure doree */
    afh_degrade_vertical(page, 0, hud_y, SCREEN_W, SCREEN_H,
                         55, 35, 25,
                         30, 20, 15);
    line(page, 0, hud_y, SCREEN_W, hud_y, makecol(220, 180, 90));
    line(page, 0, hud_y + 1, SCREEN_W, hud_y + 1, makecol(220, 180, 90));

    int blanc = makecol(255, 255, 255);
    int jaune = makecol(255, 230,  80);
    int hud_text_y = hud_y + 12;

    textprintf_ex(page, font, 20, hud_text_y, blanc, -1,
                  "JOUEUR : %s", partie->pseudo);
    textprintf_ex(page, font, 20, hud_text_y + 20, jaune, -1,
                  "SCORE  : %d", partie->score);
    textprintf_ex(page, font, SCREEN_W / 2 - 50, hud_text_y, blanc, -1,
                  "NIVEAU %d / %d",
                  partie->niveau_courant, NB_NIVEAUX);
    /* Vies : on dessine des coeurs (petits cercles rouges) */
    textprintf_ex(page, font, SCREEN_W / 2 - 50, hud_text_y + 20, blanc, -1,
                  "VIES :");
    int i;
    for (i = 0; i < partie->joueur.vies; i++) {
        int cx = SCREEN_W / 2 - 50 + 60 + i * 18;
        int cy = hud_text_y + 23;
        circlefill(page, cx,     cy, 5, makecol(220, 60, 60));
        circlefill(page, cx + 6, cy, 5, makecol(220, 60, 60));
        triangle(page,  cx - 4, cy + 2, cx + 10, cy + 2,
                        cx + 3, cy + 12,
                        makecol(220, 60, 60));
    }
    /* Temps : avec couleur d'alerte si bas */
    int couleur_temps = (partie->niveau.temps_restant < 15)
                        ? makecol(255, 100, 100) : blanc;
    textprintf_ex(page, font, SCREEN_W - 200, hud_text_y, couleur_temps, -1,
                  "TEMPS : %d s", partie->niveau.temps_restant);
    if (partie->joueur.bonus_arme_restant > 0) {
        textprintf_ex(page, font, SCREEN_W - 200, hud_text_y + 20,
                      makecol(255, 100, 255), -1,
                      "ARME+ : %d s",
                      partie->joueur.bonus_arme_restant / FPS);
    }
}

/* ===========================================================================
 *  ENTITES EN JEU
 * =========================================================================== */

/* Dessine le joueur : petit personnage cartoon (corps + casque + yeux). */
void affichage_joueur(BITMAP *page, const t_joueur *j)
{
    int corps        = makecol( 80, 130, 220);  /* tunique bleue */
    int corps_clair  = makecol(140, 180, 255);
    int peau         = makecol(255, 220, 180);
    int chapeau      = makecol(220, 180,  80);
    int chapeau_omb  = makecol(150, 110,  40);
    int noir         = makecol(  0,   0,   0);
    int blanc        = makecol(255, 255, 255);

    int cx = (int)(j->x + j->largeur / 2);
    int cy_bas = (int)(j->y + j->hauteur);
    int largeur = j->largeur;
    int hauteur = j->hauteur;

    /* Tunique : trapeze (rectangle pour rester simple) */
    rectfill(page, cx - largeur / 2, cy_bas - hauteur * 2 / 3,
             cx + largeur / 2, cy_bas, corps);
    /* Reflet vertical clair sur la tunique */
    line(page, cx - largeur / 2 + 3, cy_bas - hauteur * 2 / 3 + 2,
         cx - largeur / 2 + 3, cy_bas - 4, corps_clair);
    /* Tete */
    int tete_r = largeur / 2;
    circlefill(page, cx, cy_bas - hauteur * 2 / 3 - tete_r, tete_r, peau);
    circle(page, cx, cy_bas - hauteur * 2 / 3 - tete_r, tete_r, noir);
    /* Yeux */
    int oeil_y = cy_bas - hauteur * 2 / 3 - tete_r;
    circlefill(page, cx - tete_r / 3, oeil_y, 2, blanc);
    circlefill(page, cx + tete_r / 3, oeil_y, 2, blanc);
    putpixel(page, cx - tete_r / 3, oeil_y, noir);
    putpixel(page, cx + tete_r / 3, oeil_y, noir);
    /* Casque/chapeau au-dessus de la tete */
    rectfill(page, cx - tete_r - 2,
             cy_bas - hauteur * 2 / 3 - tete_r * 2 - 4,
             cx + tete_r + 2,
             cy_bas - hauteur * 2 / 3 - tete_r,
             chapeau);
    rect(page, cx - tete_r - 2,
         cy_bas - hauteur * 2 / 3 - tete_r * 2 - 4,
         cx + tete_r + 2,
         cy_bas - hauteur * 2 / 3 - tete_r,
         chapeau_omb);
    /* Pompon */
    circlefill(page, cx, cy_bas - hauteur * 2 / 3 - tete_r * 2 - 6,
               3, makecol(255, 80, 80));
    /* Bras (deux rectangles fins) */
    rectfill(page, cx - largeur / 2 - 4, cy_bas - hauteur / 2,
             cx - largeur / 2,           cy_bas - hauteur / 6, peau);
    rectfill(page, cx + largeur / 2,     cy_bas - hauteur / 2,
             cx + largeur / 2 + 4,       cy_bas - hauteur / 6, peau);
}

/* Bulle "type Pang" : sphere coloree avec halo plus sombre + reflet blanc. */
void affichage_bulles(BITMAP *page, const t_bulle *liste)
{
    const t_bulle *cur = liste;
    while (cur != NULL) {
        /* Couleur de base : on alterne selon la taille pour varier */
        int couleur_base, couleur_omb, couleur_clair;
        if (cur->contient_bonus) {
            /* Bulle "bonus" : couleur verte distinctive */
            couleur_base  = makecol( 90, 200,  90);
            couleur_omb   = makecol( 40, 130,  40);
            couleur_clair = makecol(180, 240, 170);
        } else {
            switch (cur->taille % 3) {
                case 0:
                    couleur_base  = makecol(220,  60,  60);
                    couleur_omb   = makecol(140,  20,  20);
                    couleur_clair = makecol(255, 160, 160);
                    break;
                case 1:
                    couleur_base  = makecol( 80, 100, 220);
                    couleur_omb   = makecol( 30,  40, 140);
                    couleur_clair = makecol(180, 200, 255);
                    break;
                default:
                    couleur_base  = makecol(220, 100, 200);
                    couleur_omb   = makecol(140,  40, 130);
                    couleur_clair = makecol(255, 200, 240);
                    break;
            }
        }
        int cx = (int)cur->x;
        int cy = (int)cur->y;
        int r  = cur->rayon;
        /* Halo sombre derriere */
        circlefill(page, cx, cy + 2, r + 2, couleur_omb);
        /* Corps de la bulle */
        circlefill(page, cx, cy, r, couleur_base);
        /* Bord noir pour contour propre */
        circle(page, cx, cy, r, makecol(0, 0, 0));
        /* Reflet rond blanc en haut a gauche (signature Pang) */
        if (r > 6) {
            circlefill(page,
                       cx - r * 2 / 5,
                       cy - r * 2 / 5,
                       r / 4 + 1, makecol(255, 255, 255));
        }
        /* Petit point clair secondaire */
        if (r > 10) {
            circlefill(page, cx - r / 5, cy - r * 3 / 5, 2,
                       couleur_clair);
        }
        cur = cur->suivant;
    }
}

/* Projectiles : eclat lumineux jaune-orange (forme allongee + halo). */
void affichage_projectiles(BITMAP *page, const t_projectile *liste)
{
    const t_projectile *cur = liste;
    int corps  = makecol(255, 230,  80);
    int halo   = makecol(255, 160,  40);
    int blanc  = makecol(255, 255, 255);
    while (cur != NULL) {
        if (cur->actif) {
            int cx = (int)cur->x;
            int y  = (int)cur->y;
            /* Halo orange */
            circlefill(page, cx, y + 9, 6, halo);
            /* Corps : ovale jaune (rectangle + cercles aux bouts) */
            rectfill(page, cx - 3, y, cx + 3, y + 18, corps);
            circlefill(page, cx, y,      4, corps);
            circlefill(page, cx, y + 18, 4, corps);
            /* Reflet central blanc */
            line(page, cx, y + 2, cx, y + 16, blanc);
        }
        cur = cur->suivant;
    }
}

/* Eclair : zigzag bleu-blanc qui descend, avec halo lumineux. */
void affichage_eclairs(BITMAP *page, const t_eclair *liste, int zone_hauteur)
{
    const t_eclair *cur = liste;
    int blanc = makecol(255, 255, 255);
    int bleu  = makecol(120, 180, 255);
    while (cur != NULL) {
        if (cur->actif) {
            int x = (int)cur->x;
            int y = (int)cur->y;
            int sens = 1, yy;
            /* On trace plusieurs lignes superposees (epaisses + halo). */
            for (yy = y; yy < y + 40 && yy < zone_hauteur; yy += 8) {
                /* Halo bleu plus large */
                line(page, x - 1, yy, x + sens * 7, yy + 4, bleu);
                line(page, x + sens * 7, yy + 4, x, yy + 8, bleu);
                /* Eclair central blanc */
                line(page, x, yy, x + sens * 6, yy + 4, blanc);
                line(page, x + sens * 6, yy + 4, x, yy + 8, blanc);
                sens = -sens;
            }
        }
        cur = cur->suivant;
    }
}

/* Bonus tombant : caisse marron avec etoile jaune au centre. */
void affichage_bonus(BITMAP *page, const t_bonus *liste)
{
    const t_bonus *cur = liste;
    int marron       = makecol(160, 110,  60);
    int marron_omb   = makecol( 90,  60,  30);
    int jaune        = makecol(255, 220,  60);
    while (cur != NULL) {
        if (cur->actif) {
            int x1 = (int)(cur->x - cur->taille / 2);
            int y1 = (int)(cur->y - cur->taille / 2);
            int x2 = (int)(cur->x + cur->taille / 2);
            int y2 = (int)(cur->y + cur->taille / 2);
            /* Caisse */
            rectfill(page, x1, y1, x2, y2, marron);
            rect(page, x1, y1, x2, y2, marron_omb);
            /* Croix au centre (etoile simplifiee) */
            int cx = (int)cur->x;
            int cy = (int)cur->y;
            line(page, cx - cur->taille/3, cy,
                 cx + cur->taille/3, cy, jaune);
            line(page, cx, cy - cur->taille/3,
                 cx, cy + cur->taille/3, jaune);
            line(page, cx - cur->taille/4, cy - cur->taille/4,
                 cx + cur->taille/4, cy + cur->taille/4, jaune);
            line(page, cx - cur->taille/4, cy + cur->taille/4,
                 cx + cur->taille/4, cy - cur->taille/4, jaune);
        }
        cur = cur->suivant;
    }
}

/* Boss : grosse creature ronde avec gros yeux + barre de vie au-dessus. */
void affichage_boss(BITMAP *page, const t_boss *boss)
{
    if (boss == NULL || !boss->actif) return;
    int violet      = makecol(150,  60, 180);
    int violet_omb  = makecol( 90,  20, 110);
    int rose        = makecol(220, 130, 220);
    int blanc       = makecol(255, 255, 255);
    int noir        = makecol(  0,   0,   0);
    int rouge       = makecol(220,  60,  60);

    int cx = (int)(boss->x + boss->largeur / 2);
    int cy = (int)(boss->y + boss->hauteur / 2);
    int rx = boss->largeur / 2;
    int ry = boss->hauteur / 2;

    /* Corps : grand cercle violet (avec ombre dessous) */
    circlefill(page, cx, cy + 5, rx + 3, violet_omb);
    circlefill(page, cx, cy,     rx,     violet);
    /* Reflets rose sur le haut */
    circlefill(page, cx - rx / 3, cy - ry / 2, rx / 4, rose);
    /* Yeux : 2 grands cercles blancs avec pupille */
    int oeil_r = rx / 4;
    circlefill(page, cx - rx / 3, cy - ry / 5, oeil_r, blanc);
    circlefill(page, cx + rx / 3, cy - ry / 5, oeil_r, blanc);
    circle(page, cx - rx / 3, cy - ry / 5, oeil_r, noir);
    circle(page, cx + rx / 3, cy - ry / 5, oeil_r, noir);
    circlefill(page, cx - rx / 3, cy - ry / 5, oeil_r / 2, noir);
    circlefill(page, cx + rx / 3, cy - ry / 5, oeil_r / 2, noir);
    /* Bouche : grand sourire malsain */
    int bouche_y = cy + ry / 3;
    int bouche_l = rx;
    line(page, cx - bouche_l / 2, bouche_y,
         cx + bouche_l / 2, bouche_y, noir);
    /* Crocs */
    triangle(page, cx - bouche_l / 4, bouche_y,
             cx - bouche_l / 4 + 6, bouche_y,
             cx - bouche_l / 4 + 3, bouche_y + 8, blanc);
    triangle(page, cx + bouche_l / 4 - 6, bouche_y,
             cx + bouche_l / 4, bouche_y,
             cx + bouche_l / 4 - 3, bouche_y + 8, blanc);

    /* Barre de vie au-dessus */
    int barre_l = boss->largeur;
    int barre_x = (int)boss->x;
    int barre_y = (int)boss->y - 18;
    rectfill(page, barre_x, barre_y, barre_x + barre_l, barre_y + 8,
             noir);
    int vies_l = (int)(barre_l * (float)boss->vies /
                       (float)boss->vies_max);
    rectfill(page, barre_x + 1, barre_y + 1,
             barre_x + vies_l - 1, barre_y + 7, rouge);
    rect(page, barre_x, barre_y, barre_x + barre_l, barre_y + 8,
         blanc);
    (void)ry; /* utile pour positionner si necessaire */
}

/* ===========================================================================
 *  SURCOUCHES (decompte, messages, animations)
 * =========================================================================== */

/* Decompte de demarrage : grand chiffre central sur fond translucide. */
void affichage_decompte(BITMAP *page, int seconde, int zone_largeur,
                        int zone_hauteur)
{
    int blanc  = makecol(255, 255, 255);
    int jaune  = makecol(255, 230,  80);
    /* Fond noir leger pour mettre en valeur */
    rectfill(page, zone_largeur / 2 - 80, zone_hauteur / 2 - 60,
             zone_largeur / 2 + 80, zone_hauteur / 2 + 60,
             makecol(0, 0, 0));
    rect(page, zone_largeur / 2 - 80, zone_hauteur / 2 - 60,
         zone_largeur / 2 + 80, zone_hauteur / 2 + 60, jaune);
    char texte[16];
    if (seconde > 0) snprintf(texte, sizeof(texte), "%d", seconde);
    else             snprintf(texte, sizeof(texte), "GO !");
    /* Affiche en grand : on met plusieurs decalages pour un effet "gras" */
    int xc = zone_largeur / 2 - (int)(strlen(texte) * 4);
    int yc = zone_hauteur / 2 - 4;
    /* Halo jaune autour du texte */
    int dx, dy;
    for (dy = -2; dy <= 2; dy++)
        for (dx = -2; dx <= 2; dx++)
            textprintf_ex(page, font, xc + dx, yc + dy, jaune, -1,
                          "%s", texte);
    /* Texte central blanc */
    textprintf_ex(page, font, xc, yc, blanc, -1, "%s", texte);
}

/* Encadre central pour afficher un message (titre + ligne d'instructions). */
void affichage_message_central(BITMAP *page, const char *titre,
                               const char *message,
                               int zone_largeur, int zone_hauteur)
{
    int blanc = makecol(255, 255, 255);
    int x1 = zone_largeur / 4;
    int y1 = zone_hauteur / 3;
    int x2 = 3 * zone_largeur / 4;
    int y2 = 2 * zone_hauteur / 3;
    /* Fond avec ombre */
    rectfill(page, x1 + 6, y1 + 6, x2 + 6, y2 + 6, makecol(0, 0, 0));
    rectfill(page, x1, y1, x2, y2, makecol(35, 30, 60));
    rect(page, x1, y1, x2, y2, blanc);
    /* Banniere de titre en haut */
    afh_banniere(page, (x1 + x2) / 2, y1, x2 - x1 - 40, 30, titre);
    /* Message principal */
    if (message != NULL) {
        textprintf_ex(page, font, x1 + 30, y1 + 60, blanc, -1,
                      "%s", message);
    }
    /* Indications de touches */
    textprintf_ex(page, font, x1 + 20, y2 - 50, blanc, -1,
                  "ENTREE : continuer");
    textprintf_ex(page, font, x1 + 20, y2 - 30, blanc, -1,
                  "S : sauvegarder       M : retour menu");
}

/* Animation de victoire : feux d'artifice en explosions multi-couleurs. */
void affichage_animation_victoire(BITMAP *page, int frame,
                                  int zone_largeur, int zone_hauteur)
{
    /* Fond ciel etoile */
    afh_degrade_vertical(page, 0, 0, zone_largeur, zone_hauteur,
                         15,  20,  60,
                          5,   5,  20);
    /* Etoiles */
    int i;
    for (i = 0; i < 80; i++) {
        int x = rand() % zone_largeur;
        int y = rand() % zone_hauteur;
        putpixel(page, x, y, makecol(255, 255, 255));
    }
    /* Quelques feux d'artifice : on en place 4-5 a des positions stables
     * (on utilise i comme seed) qui pulsent avec frame. */
    for (i = 0; i < 5; i++) {
        int xc = (zone_largeur / 6) * (i + 1);
        int yc = zone_hauteur / 3 + ((i * 37) % (zone_hauteur / 3));
        int phase = (frame + i * 30) % 80;
        int r = phase * 2;
        int couleur = makecol((100 + (i * 53) % 156),
                              (100 + (i * 91) % 156),
                              (100 + (i * 31) % 156));
        if (phase < 40) {
            int j;
            for (j = 0; j < 16; j++) {
                float a = (float)j * (3.14159f * 2.0f / 16.0f);
                int ex = xc + (int)(cos(a) * r);
                int ey = yc + (int)(sin(a) * r);
                line(page, xc, yc, ex, ey, couleur);
                circlefill(page, ex, ey, 2, couleur);
            }
        }
    }
    /* Banniere doree au centre haut */
    afh_banniere(page, zone_largeur / 2, 80, 320, 50,
                 "*** VICTOIRE ! ***");
    /* Texte d'instruction */
    int blanc = makecol(255, 255, 255);
    textprintf_ex(page, font, zone_largeur / 2 - 130, zone_hauteur / 2,
                  blanc, -1,
                  "Bravo ! Tu as vaincu le Boss et termine le jeu.");
    textprintf_ex(page, font, zone_largeur / 2 - 110, zone_hauteur / 2 + 30,
                  blanc, -1,
                  "Appuie sur ESPACE pour continuer.");
}

/* Animation de defaite : pluie qui tombe sur fond violet sombre. */
void affichage_animation_defaite(BITMAP *page, int frame,
                                 int zone_largeur, int zone_hauteur)
{
    /* Fond violet */
    afh_degrade_vertical(page, 0, 0, zone_largeur, zone_hauteur,
                         70, 30, 90,
                         30, 10, 50);
    /* Pluie : nombreux petits traits verticaux blancs qui descendent */
    int blanc_clair = makecol(220, 220, 240);
    int i;
    for (i = 0; i < 200; i++) {
        int x = (i * 53 + frame * 3) % zone_largeur;
        int y = (i * 31 + frame * 7) % zone_hauteur;
        line(page, x, y, x, y + 8, blanc_clair);
    }
    /* Banniere sombre */
    int x1 = zone_largeur / 2 - 160;
    int x2 = zone_largeur / 2 + 160;
    int y1 = 60;
    int y2 = 110;
    rectfill(page, x1, y1, x2, y2, makecol(40, 25, 70));
    rect(page, x1, y1, x2, y2, makecol(180, 180, 180));
    int blanc = makecol(255, 255, 255);
    textprintf_ex(page, font, zone_largeur / 2 - 50, y1 + 18, blanc, -1,
                  "DEFAITE...");
    textprintf_ex(page, font, zone_largeur / 2 - 130, zone_hauteur / 2,
                  blanc, -1,
                  "Tu n'as plus de vies. La partie est terminee.");
    textprintf_ex(page, font, zone_largeur / 2 - 110, zone_hauteur / 2 + 30,
                  blanc, -1,
                  "Appuie sur ESPACE pour continuer.");
}
