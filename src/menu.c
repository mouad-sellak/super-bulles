/* ============================================================================
 *  menu.c - Menu principal, ecran des regles et classement des scores
 *
 *  Ce module utilise les helpers definis dans affichage.h pour produire
 *  les ecrans non-jouables du jeu (menu, regles, scores, ecrans de
 *  fin de niveau et de partie). Aucune logique metier n'est implementee
 *  ici : on ne fait que de la presentation et de la lecture d'entrees.
 * ============================================================================ */

#include "menu.h"
#include "ihm.h"
#include "affichage.h"
#include "sauvegarde.h"
#include <string.h>

/* ----------------------------------------------------------------------------
 *  Libelles et couleurs des items du menu principal.
 *  Les couleurs reprennent celles des images d'inspiration :
 *    vert pour les actions positives, rouge pour quitter, orange/beige
 *    pour les options secondaires.
 * ---------------------------------------------------------------------------- */
static const char *libelles[NB_ITEMS_MENU] = {
    "Lire les regles",
    "Nouvelle partie",
    "Reprendre une partie",
    "Meilleurs scores",
    "Quitter"
};

/* couleur_id : 0=vert, 1=rouge, 2=orange, 3=beige */
static const int couleurs[NB_ITEMS_MENU] = { 0, 0, 0, 2, 1 };

/* ----------------------------------------------------------------------------
 *  Menu principal
 *
 *  Affiche le decor "foret" + une banniere "SUPER BULLES" en haut
 *  + les boutons empiles au centre.
 *  Navigation : fleches haut/bas (clavier) ou clic souris.
 *  Retourne l'index du choix (MENU_*).
 * ---------------------------------------------------------------------------- */
int menu_principal(BITMAP *page)
{
    int selection = MENU_NOUVELLE;

    /* Geometrie des boutons : on les centre dans la moitie inferieure */
    int largeur_item = SCREEN_W / 2;
    int hauteur_item = 44;
    int x_item       = SCREEN_W / 2 - largeur_item / 2;
    int y_top        = SCREEN_H / 3 + 20;

    ihm_attendre_relacher_touches();

    while (1) {
        /* 1) Decor de fond style "foret" */
        affichage_decor(page, SCREEN_W, SCREEN_H, 1);

        /* 2) Banniere centrale en haut avec le titre du jeu */
        afh_banniere(page, SCREEN_W / 2, 70, 320, 50, "SUPER BULLES");
        /* Sous-titre en petit */
        textprintf_ex(page, font, SCREEN_W / 2 - 110, 130,
                      makecol(40, 30, 20), -1,
                      "Projet Informatique - ING1");

        /* 3) Boutons empiles */
        int i;
        for (i = 0; i < NB_ITEMS_MENU; i++) {
            int y = y_top + i * (hauteur_item + 12);
            afh_bouton(page, x_item, y, largeur_item, hauteur_item,
                       couleurs[i], libelles[i],
                       (i == selection));
        }

        /* 4) Indication des controles en bas */
        textprintf_ex(page, font, SCREEN_W / 2 - 150, SCREEN_H - 40,
                      makecol(255, 255, 255), -1,
                      "FLECHES + ENTREE   ou   CLIC SOURIS");

        affichage_flush(page);

        /* 5) Lecture clavier */
        if (keypressed()) {
            int t = readkey() >> 8;
            if (t == KEY_DOWN)  selection = (selection + 1) % NB_ITEMS_MENU;
            if (t == KEY_UP)
                selection = (selection - 1 + NB_ITEMS_MENU) % NB_ITEMS_MENU;
            if (t == KEY_ENTER) return selection;
            if (t == KEY_ESC)   return MENU_QUITTER;
        }
        /* 6) Lecture souris */
        if (mouse_b & 1) {
            int i;
            for (i = 0; i < NB_ITEMS_MENU; i++) {
                int y = y_top + i * (hauteur_item + 12);
                if (ihm_souris_dans_rect(x_item, y,
                                         largeur_item, hauteur_item)) {
                    /* Anti-rebond : on attend le relachement du bouton */
                    while (mouse_b & 1) rest(10);
                    return i;
                }
            }
        }
        rest(20);
    }
}

/* ----------------------------------------------------------------------------
 *  Ecran des regles : un parchemin deroule au centre de l'ecran avec
 *  les explications du jeu. Sortie sur n'importe quelle touche.
 * ---------------------------------------------------------------------------- */
void menu_regles(BITMAP *page)
{
    ihm_attendre_relacher_touches();

    /* Decor "foret" en arriere-plan */
    affichage_decor(page, SCREEN_W, SCREEN_H, 1);

    /* Parchemin au centre */
    int marge_x = SCREEN_W / 8;
    int marge_y = 60;
    afh_parchemin(page, marge_x, marge_y,
                  SCREEN_W - marge_x, SCREEN_H - marge_y);

    int marron = makecol( 80,  50,  20);
    int rouge  = makecol(180,  40,  40);

    /* Titre sur le parchemin */
    textprintf_ex(page, font, SCREEN_W / 2 - 60, marge_y + 20,
                  rouge, -1, "REGLES DU JEU");

    /* Lignes du texte explicatif */
    const char *lignes[] = {
        "- Fleches gauche/droite : deplace le personnage.",
        "- Espace ou Fleche haut : tirer.",
        "- Detruis toutes les bulles avant la fin du temps.",
        "- Une bulle touchee se divise en bulles plus petites.",
        "- Les bulles vertes lachent un bonus arme (tirs multiples).",
        "- Niveau 3 : gare aux eclairs lances par les bulles !",
        "- Niveau 4 : affronte le BOSS pour gagner.",
        "- Si une bulle, un eclair ou le boss te touche, tu perds une vie.",
        "",
        "Bonne chance !"
    };
    int nb = (int)(sizeof(lignes) / sizeof(lignes[0]));
    int i;
    int y = marge_y + 60;
    for (i = 0; i < nb; i++) {
        textprintf_ex(page, font,
                      SCREEN_W / 4 + 20, y, marron, -1,
                      "%s", lignes[i]);
        y += 22;
    }

    /* Indication de sortie */
    textprintf_ex(page, font, SCREEN_W / 2 - 130, SCREEN_H - marge_y - 30,
                  rouge, -1,
                  "Appuie sur une touche pour revenir.");

    affichage_flush(page);

    /* Attente d'une action */
    while (!keypressed() && !(mouse_b & 1)) rest(30);
    while (mouse_b & 1) rest(10);
    while (keypressed()) readkey();
}

/* ----------------------------------------------------------------------------
 *  Affichage du classement des meilleurs scores.
 *  Lit le fichier scores.txt via sauvegarde.c puis affiche un tableau.
 * ---------------------------------------------------------------------------- */
void menu_afficher_scores(BITMAP *page)
{
    t_score liste[20];
    int n = score_charger_classement(liste, 20);

    ihm_attendre_relacher_touches();

    /* Decor "ciel" pour changer un peu */
    affichage_decor(page, SCREEN_W, SCREEN_H, 3);

    /* Banniere */
    afh_banniere(page, SCREEN_W / 2, 70, 360, 50, "MEILLEURS SCORES");

    int blanc = makecol(255, 255, 255);
    int jaune = makecol(255, 220,  80);

    if (n == 0) {
        textprintf_ex(page, font, SCREEN_W / 2 - 140, 200, blanc, -1,
                      "Aucun score enregistre pour le moment.");
    } else {
        /* En-tete de tableau */
        textprintf_ex(page, font, SCREEN_W / 2 - 180, 160, jaune, -1,
                      "RANG    PSEUDO              SCORE");
        line(page, SCREEN_W / 2 - 190, 175,
             SCREEN_W / 2 + 200, 175, jaune);
        int i;
        for (i = 0; i < n; i++) {
            textprintf_ex(page, font, SCREEN_W / 2 - 180,
                          190 + i * 22, blanc, -1,
                          "%2d.    %-20s %d",
                          i + 1, liste[i].pseudo, liste[i].score);
        }
    }

    textprintf_ex(page, font, SCREEN_W / 2 - 130, SCREEN_H - 50, jaune, -1,
                  "Appuie sur une touche pour revenir.");
    affichage_flush(page);

    while (!keypressed() && !(mouse_b & 1)) rest(30);
    while (mouse_b & 1) rest(10);
    while (keypressed()) readkey();
}
