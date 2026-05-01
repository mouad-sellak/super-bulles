/* ============================================================================
 *  main.c - Point d'entree du jeu Super Bulles
 *
 *  PRINCIPE :
 *  Le programme suit l'architecture en couches recommandee par le sujet :
 *
 *      MAIN  --> appelle le menu (couche IHM)
 *            --> lance la boucle de jeu (jouer_partie)
 *                  --> a chaque frame :
 *                       1. lit les entrees (couche IHM)
 *                       2. met a jour la logique metier (couche metier)
 *                       3. dessine l'etat (couche graphique)
 *                       4. attend ~1/60 sec (cadencement)
 *
 *  Le main.c lui-meme ne contient AUCUNE regle du jeu : il ne fait
 *  qu'orchestrer les modules. Le seul element specifique est l'init
 *  d'Allegro (cours 1) et la creation du double buffer (cours 2).
 * ============================================================================ */

#include <allegro.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "constants.h"
#include "types.h"
#include "joueur.h"
#include "bulle.h"
#include "projectile.h"
#include "niveau.h"
#include "partie.h"
#include "collisions.h"
#include "affichage.h"
#include "ihm.h"
#include "menu.h"
#include "sauvegarde.h"

/* ----------------------------------------------------------------------------
 *  Initialisation d'Allegro (suit la procedure du cours 1).
 *  - allegro_init     : obligatoire (variables globales, infos systeme).
 *  - install_keyboard : active le tableau global key[] et keypressed().
 *  - install_mouse    : active mouse_x, mouse_y, mouse_b.
 *  - install_timer    : indispensable pour rest() (pause precise).
 *  - set_color_depth  : on prend la profondeur du bureau pour eviter
 *                       les problemes de palette.
 *  - set_uformat      : autorise les caracteres ASCII etendus.
 *  - set_gfx_mode     : ouvre la fenetre graphique (mode "windowed").
 * ---------------------------------------------------------------------------- */
static void initialisation_allegro(void)
{
    allegro_init();
    install_keyboard();
    install_mouse();
    install_timer();
    set_color_depth(desktop_color_depth());
    set_uformat(U_ASCII);
    if (set_gfx_mode(GFX_AUTODETECT_WINDOWED,
                     LARGEUR_FENETRE, HAUTEUR_FENETRE, 0, 0) != 0) {
        allegro_message("Erreur : impossible d'initialiser le mode graphique.");
        allegro_exit();
        exit(EXIT_FAILURE);
    }
    show_mouse(NULL);  /* on ne dessine pas le curseur sur le double buffer */
    srand((unsigned)time(NULL));
}

/* ----------------------------------------------------------------------------
 *  Boucle d'un niveau.
 *
 *  Retourne :
 *     1 : niveau gagne
 *    -1 : niveau perdu
 *     0 : retour au menu demande (Echap)
 *     2 : quitter le programme
 *
 *  Frame est conserve entre les niveaux (frame croissante). C'est cette
 *  variable qui sert de "horloge" interne pour la couche metier (temps
 *  ecoule, generation aleatoire d'eclairs, comportement du boss...).
 * ---------------------------------------------------------------------------- */
static int boucle_niveau(BITMAP *page, t_partie *partie, long *p_frame)
{
    int zone_w = SCREEN_W;
    int zone_h = SCREEN_H - (int)(SCREEN_H * HUD_RATIO);

    long frame_locale = *p_frame;
    int  resultat;
    int  tirer_precedent = 0;     /* pour detecter le "front montant" du tir */

    while (1) {
        /* 1) ENTREES (couche IHM) ---------------------------------------- */
        if (ihm_lire_quitter()) {
            ihm_attendre_relacher_touches();
            return 0;
        }
        int dx = ihm_lire_dx_joueur();
        int tir_actuel = ihm_lire_tir();
        /* Tir : on declenche UNE fois quand on appuie (pas en rafale). */
        int tirer = (tir_actuel && !tirer_precedent) ? 1 : 0;
        tirer_precedent = tir_actuel;

        /* 2) LOGIQUE METIER (couche metier - aucun appel Allegro) -------- */
        resultat = partie_maj(partie, dx, tirer, frame_locale, zone_w, zone_h);

        /* 3) RENDU (couche graphique) ------------------------------------ */
        affichage_decor(page, zone_w, zone_h, partie->niveau_courant);
        affichage_bulles(page, partie->niveau.bulles);
        affichage_projectiles(page, partie->niveau.projectiles);
        affichage_eclairs(page, partie->niveau.eclairs, zone_h);
        affichage_bonus(page, partie->niveau.bonus);
        affichage_boss(page, partie->niveau.boss);
        affichage_joueur(page, &partie->joueur);
        affichage_hud(page, partie);
        if (partie->niveau.decompte_actif) {
            affichage_decompte(page,
                               partie->niveau.temps_restant,
                               zone_w, zone_h);
        }
        affichage_flush(page);

        /* 4) CADENCEMENT : 60 fps */
        rest(1000 / FPS);
        frame_locale++;
        *p_frame = frame_locale;

        if (resultat == 1)  return 1;
        if (resultat == -1) return -1;
    }
}

/* ----------------------------------------------------------------------------
 *  Ecran de fin de niveau (gagne ou perdu).
 *
 *  Reproduit le style des images d'inspiration :
 *      - decor du niveau en arriere-plan
 *      - banniere "Victoire !" / "Defaite..." en haut
 *      - 4 boutons empiles (Continuer/Recommencer, Sauvegarder, Menu, Quitter)
 *
 *  Retourne :
 *      1 : continuer (passer au niveau suivant si gagne, recommencer si perdu)
 *      0 : retour au menu
 *      2 : quitter le programme
 * ---------------------------------------------------------------------------- */
static int ecran_fin_niveau(BITMAP *page, t_partie *partie, int gagne)
{
    int zone_w = SCREEN_W;
    int zone_h = SCREEN_H - (int)(SCREEN_H * HUD_RATIO);

    /* Geometrie des boutons */
    int btn_w  = 280;
    int btn_h  = 42;
    int btn_x  = zone_w / 2 - btn_w / 2;
    int btn_y0 = 200;
    int gap    = 12;

    const char *titre = gagne ? "Victoire !" : "Defaite...";
    const char *libelles[4] = {
        gagne ? "Niveau Suivant" : "Recommencer",
        "Sauvegarder",
        "Retour menu",
        "Quitter"
    };
    /* Couleurs : 0=vert, 1=rouge, 2=orange, 3=beige */
    int couleurs[4] = { 0, 2, 3, 1 };
    int selection = 0;

    ihm_attendre_relacher_touches();

    while (1) {
        /* Decor du niveau courant + assombrissement leger */
        affichage_decor(page, zone_w, zone_h, partie->niveau_courant);
        rectfill(page, 0, 0, zone_w, zone_h, makecol(0, 0, 0));
        /* On ecrase le decor par un nouveau decor (pas de transparence
         * disponible, donc on remet seulement un beau decor). */
        affichage_decor(page, zone_w, zone_h,
                        gagne ? 1 : partie->niveau_courant);

        /* Banniere */
        afh_banniere(page, zone_w / 2, 100, 320, 50, titre);

        /* Recap : score / niveau */
        char buf[128];
        snprintf(buf, sizeof(buf),
                 "Niveau %d  -  Score : %d  -  Vies : %d",
                 partie->niveau_courant, partie->score,
                 partie->joueur.vies);
        textprintf_ex(page, font,
                      zone_w / 2 - (int)(strlen(buf) * 4), 160,
                      makecol(255, 255, 255), -1, "%s", buf);

        /* Boutons */
        int i;
        for (i = 0; i < 4; i++) {
            int y = btn_y0 + i * (btn_h + gap);
            afh_bouton(page, btn_x, y, btn_w, btn_h,
                       couleurs[i], libelles[i],
                       (i == selection));
        }
        textprintf_ex(page, font, zone_w / 2 - 150, btn_y0 + 4 * (btn_h + gap),
                      makecol(255, 255, 255), -1,
                      "FLECHES + ENTREE   ou   CLIC SOURIS");

        affichage_flush(page);

        /* Clavier */
        if (keypressed()) {
            int t = readkey() >> 8;
            if (t == KEY_DOWN)  selection = (selection + 1) % 4;
            if (t == KEY_UP)    selection = (selection - 1 + 4) % 4;
            if (t == KEY_ESC)   return 2;
            if (t == KEY_ENTER) {
                switch (selection) {
                    case 0: return 1;       /* continuer / recommencer */
                    case 1:                  /* sauvegarder */
                        sauvegarde_enregistrer(
                            partie->pseudo,
                            partie->niveau_courant - (gagne ? 0 : 1),
                            partie->score);
                        score_ajouter(partie->pseudo, partie->score);
                        ihm_attendre_relacher_touches();
                        break;
                    case 2: return 0;       /* retour menu */
                    case 3: return 2;       /* quitter */
                }
            }
        }
        /* Souris : clic dans un bouton = action */
        if (mouse_b & 1) {
            int i;
            for (i = 0; i < 4; i++) {
                int y = btn_y0 + i * (btn_h + gap);
                if (ihm_souris_dans_rect(btn_x, y, btn_w, btn_h)) {
                    while (mouse_b & 1) rest(10);
                    switch (i) {
                        case 0: return 1;
                        case 1:
                            sauvegarde_enregistrer(
                                partie->pseudo,
                                partie->niveau_courant - (gagne ? 0 : 1),
                                partie->score);
                            score_ajouter(partie->pseudo, partie->score);
                            break;
                        case 2: return 0;
                        case 3: return 2;
                    }
                }
            }
        }
        rest(20);
    }
}

/* ----------------------------------------------------------------------------
 *  Animation de victoire finale (apres avoir vaincu le boss et tous niveaux).
 *  Boucle d'animation jusqu'a ce que l'utilisateur appuie sur ESPACE.
 * ---------------------------------------------------------------------------- */
static void ecran_victoire_finale(BITMAP *page, t_partie *partie)
{
    int frame = 0;
    ihm_attendre_relacher_touches();
    while (!key[KEY_SPACE] && !key[KEY_ESC] && !key[KEY_ENTER]) {
        affichage_animation_victoire(page, frame, SCREEN_W, SCREEN_H);
        affichage_hud(page, partie);
        affichage_flush(page);
        frame++;
        rest(1000 / FPS);
    }
    score_ajouter(partie->pseudo, partie->score);
    ihm_attendre_relacher_touches();
}

/* ----------------------------------------------------------------------------
 *  Animation de defaite finale (vies = 0).
 * ---------------------------------------------------------------------------- */
static void ecran_defaite_finale(BITMAP *page, t_partie *partie)
{
    int frame = 0;
    ihm_attendre_relacher_touches();
    while (!key[KEY_SPACE] && !key[KEY_ESC] && !key[KEY_ENTER]) {
        affichage_animation_defaite(page, frame, SCREEN_W, SCREEN_H);
        affichage_hud(page, partie);
        affichage_flush(page);
        frame++;
        rest(1000 / FPS);
    }
    score_ajouter(partie->pseudo, partie->score);
    ihm_attendre_relacher_touches();
}

/* ----------------------------------------------------------------------------
 *  Lance une partie complete.
 *
 *  niveau_depart : 1 pour une nouvelle partie, n>1 pour reprendre.
 *  score_depart  : score initial (0 ou score sauvegarde).
 * ---------------------------------------------------------------------------- */
static void jouer_partie(BITMAP *page, const char *pseudo, int niveau_depart,
                         int score_depart)
{
    int zone_w = SCREEN_W;
    int zone_h = SCREEN_H - (int)(SCREEN_H * HUD_RATIO);
    t_partie partie;
    long frame = 1;

    partie_init(&partie, pseudo, niveau_depart, zone_w, zone_h);
    partie.score = score_depart;

    int continuer = 1;
    while (continuer) {
        int resultat = boucle_niveau(page, &partie, &frame);

        if (resultat == 0) {              /* ESC -> menu principal */
            partie_liberer(&partie);
            return;
        }
        if (resultat == 1) {              /* niveau gagne */
            int act = ecran_fin_niveau(page, &partie, 1);
            if (act == 0) { partie_liberer(&partie); return; }
            if (act == 2) { partie_liberer(&partie); exit(0); }
            /* Niveau suivant */
            if (!partie_niveau_suivant(&partie, zone_w, zone_h)) {
                /* Partie totalement gagnee : animation victoire */
                ecran_victoire_finale(page, &partie);
                partie_liberer(&partie);
                return;
            }
        } else if (resultat == -1) {      /* niveau perdu */
            if (partie.joueur.vies <= 0) {
                ecran_defaite_finale(page, &partie);
                partie_liberer(&partie);
                return;
            }
            int act = ecran_fin_niveau(page, &partie, 0);
            if (act == 0) { partie_liberer(&partie); return; }
            if (act == 2) { partie_liberer(&partie); exit(0); }
            /* Recommencer le niveau courant */
            niveau_liberer(&partie.niveau);
            joueur_replacer(&partie.joueur, zone_w, zone_h);
            niveau_init(&partie.niveau, partie.niveau_courant,
                        zone_w, zone_h);
        }
    }
    partie_liberer(&partie);
}

/* ----------------------------------------------------------------------------
 *  Reprise d'une partie sauvegardee.
 *  Demande le pseudo, cherche dans le fichier, lance la partie.
 * ---------------------------------------------------------------------------- */
static void reprendre_partie(BITMAP *page)
{
    char pseudo[PSEUDO_MAX + 1];
    int  niveau, score;
    if (!ihm_saisir_pseudo(page, pseudo, SCREEN_W, SCREEN_H)) return;
    if (!sauvegarde_charger_pseudo(pseudo, &niveau, &score)) {
        affichage_decor(page, SCREEN_W, SCREEN_H, 1);
        afh_banniere(page, SCREEN_W / 2, 100, 360, 50,
                     "Sauvegarde introuvable");
        textprintf_ex(page, font, SCREEN_W / 2 - 180, SCREEN_H / 2,
                      makecol(255, 255, 255), -1,
                      "Aucune sauvegarde n'existe pour ce pseudo : %s",
                      pseudo);
        textprintf_ex(page, font, SCREEN_W / 2 - 130, SCREEN_H / 2 + 40,
                      makecol(255, 255, 255), -1,
                      "Appuie sur une touche pour revenir.");
        affichage_flush(page);
        while (!keypressed()) rest(30);
        while (keypressed()) readkey();
        return;
    }
    /* On reprend AU NIVEAU SUIVANT du dernier gagne (sauf si deja au max). */
    int niveau_depart = niveau + 1;
    if (niveau_depart > NB_NIVEAUX) niveau_depart = NB_NIVEAUX;
    if (niveau_depart < 1) niveau_depart = 1;
    jouer_partie(page, pseudo, niveau_depart, score);
}

/* ----------------------------------------------------------------------------
 *  main : initialise Allegro, cree le double buffer, gere le menu principal.
 * ---------------------------------------------------------------------------- */
int main(int argc, char *argv[])
{
    (void)argc; (void)argv;

    initialisation_allegro();
    BITMAP *page = affichage_creer_buffer();
    if (page == NULL) {
        allegro_message("Erreur creation double buffer");
        allegro_exit();
        return EXIT_FAILURE;
    }

    int continuer = 1;
    while (continuer) {
        int choix = menu_principal(page);
        switch (choix) {
            case MENU_REGLES:
                menu_regles(page);
                break;
            case MENU_NOUVELLE: {
                char pseudo[PSEUDO_MAX + 1];
                if (ihm_saisir_pseudo(page, pseudo, SCREEN_W, SCREEN_H)) {
                    jouer_partie(page, pseudo, 1, 0);
                }
                break;
            }
            case MENU_REPRENDRE:
                reprendre_partie(page);
                break;
            case MENU_SCORES:
                menu_afficher_scores(page);
                break;
            case MENU_QUITTER:
            default:
                continuer = 0;
                break;
        }
    }

    affichage_detruire_buffer(page);
    allegro_exit();
    return EXIT_SUCCESS;
}
END_OF_MAIN();
