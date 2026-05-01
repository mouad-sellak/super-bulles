/* ============================================================================
 *  ihm.c - Couche IHM (Interaction Homme-Machine)
 *
 *  Ce module centralise tout ce qui concerne les entrees utilisateur :
 *      - lecture du clavier (touches de deplacement, tir, ...) ;
 *      - lecture de la souris (clics, position) ;
 *      - saisie d'un pseudo dans un champ de texte graphique.
 *
 *  L'objectif est de DECOUPLER le reste du programme de la maniere dont
 *  l'utilisateur interagit. La logique metier ne lit jamais le clavier
 *  directement : elle recoit deja des valeurs de haut niveau (dx_joueur
 *  -1/0/+1, "tirer" 1/0, ...).  Si demain on ajoute une manette ou un
 *  second joueur, seul ce module change.
 * ============================================================================ */

#include "ihm.h"
#include "constants.h"
#include "affichage.h"   /* pour afh_banniere et afh_bouton */
#include <string.h>

/* ----------------------------------------------------------------------------
 *  Lecture du deplacement horizontal du joueur a partir des fleches.
 *  Retourne -1, 0 ou +1.
 * ---------------------------------------------------------------------------- */
int ihm_lire_dx_joueur(void)
{
    if (key[KEY_LEFT])  return -1;
    if (key[KEY_RIGHT]) return  1;
    return 0;
}

/* ----------------------------------------------------------------------------
 *  Touche de tir : Espace ou Fleche du haut.
 * ---------------------------------------------------------------------------- */
int ihm_lire_tir(void)
{
    return (key[KEY_SPACE] || key[KEY_UP]) ? 1 : 0;
}

/* ----------------------------------------------------------------------------
 *  Touche d'echappement (retour au menu / quitter).
 * ---------------------------------------------------------------------------- */
int ihm_lire_quitter(void)
{
    return key[KEY_ESC];
}

/* ----------------------------------------------------------------------------
 *  Test "souris dans rectangle" : utile pour les boutons cliquables.
 * ---------------------------------------------------------------------------- */
int ihm_souris_dans_rect(int x, int y, int w, int h)
{
    return (mouse_x >= x && mouse_x <= x + w &&
            mouse_y >= y && mouse_y <= y + h);
}

/* ----------------------------------------------------------------------------
 *  Vide le buffer clavier et fait une petite pause :
 *  evite que l'appui qui a valide un menu soit immediatement relu
 *  par le menu suivant (anti-rebond).
 * ---------------------------------------------------------------------------- */
void ihm_attendre_relacher_touches(void)
{
    while (keypressed()) readkey();
    rest(50);
}

/* ----------------------------------------------------------------------------
 *  Saisie d'un pseudo via le clavier.
 *
 *  Affiche un ecran style "Pseudo ?" (decor foret + banniere + champ
 *  de saisie + boutons Valider / Retour). On reaffiche le champ a chaque
 *  caractere pour montrer la saisie en direct.
 *
 *  Retourne 1 si le pseudo a ete valide (Entree), 0 si l'utilisateur a
 *  annule (Echap).
 * ---------------------------------------------------------------------------- */
int ihm_saisir_pseudo(BITMAP *page, char *pseudo, int zone_w, int zone_h)
{
    int blanc = makecol(255, 255, 255);
    int gris  = makecol(220, 220, 220);
    int marron= makecol( 60,  35,  10);
    int len = 0;
    pseudo[0] = '\0';

    /* On vide le buffer clavier au cas ou */
    while (keypressed()) readkey();

    /* Geometrie de l'ecran */
    int champ_x = zone_w / 2 - 200;
    int champ_y = zone_h / 2 - 30;
    int champ_w = 400;
    int champ_h = 40;

    int btn_w = 180;
    int btn_h = 40;
    int btn_y = champ_y + champ_h + 30;

    while (1) {
        /* Decor de fond style "foret" */
        affichage_decor(page, zone_w, zone_h, 1);

        /* Banniere "Pseudo ?" en haut */
        afh_banniere(page, zone_w / 2, 80, 240, 50, "Pseudo ?");

        /* Champ de saisie : rectangle blanc avec bordure */
        rectfill(page, champ_x + 4, champ_y + 4,
                 champ_x + champ_w + 4, champ_y + champ_h + 4,
                 makecol(0, 0, 0));        /* ombre */
        rectfill(page, champ_x, champ_y,
                 champ_x + champ_w, champ_y + champ_h, gris);
        rect(page, champ_x, champ_y,
             champ_x + champ_w, champ_y + champ_h, marron);

        /* Texte saisi + curseur */
        textprintf_ex(page, font, champ_x + 12, champ_y + 16,
                      marron, -1, "%s_", pseudo);

        /* Bouton "Valider" (vert) et "Retour menu" (beige) */
        afh_bouton(page, zone_w / 2 - btn_w - 10, btn_y,
                   btn_w, btn_h, 0, "Valider", 0);
        afh_bouton(page, zone_w / 2 + 10, btn_y,
                   btn_w, btn_h, 3, "Retour menu", 0);

        /* Indication des touches */
        textprintf_ex(page, font, zone_w / 2 - 170, btn_y + btn_h + 30,
                      blanc, -1,
                      "ENTREE : valider     ECHAP : annuler");

        affichage_flush(page);

        /* Lecture du clavier */
        if (keypressed()) {
            int touche = readkey();
            int sc = touche >> 8;
            int c  = touche & 0xff;
            if (sc == KEY_ESC)   return 0;
            if (sc == KEY_ENTER) {
                if (len > 0) return 1;
                continue;
            }
            if (sc == KEY_BACKSPACE) {
                if (len > 0) { len--; pseudo[len] = '\0'; }
                continue;
            }
            /* Tout caractere imprimable est ajoute (dans la limite). */
            if (len < PSEUDO_MAX && c >= ' ' && c <= '~') {
                pseudo[len++] = (char)c;
                pseudo[len]   = '\0';
            }
        }
        /* Lecture de la souris : clic sur Valider / Retour */
        if (mouse_b & 1) {
            if (ihm_souris_dans_rect(zone_w / 2 - btn_w - 10, btn_y,
                                     btn_w, btn_h) && len > 0) {
                while (mouse_b & 1) rest(10);
                return 1;
            }
            if (ihm_souris_dans_rect(zone_w / 2 + 10, btn_y,
                                     btn_w, btn_h)) {
                while (mouse_b & 1) rest(10);
                return 0;
            }
        }
        rest(20);
    }
}
