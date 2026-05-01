/* ============================================================================
 *  sauvegarde.c - Persistance des parties et des scores
 *
 *  Deux fichiers texte sont utilises :
 *
 *    sauvegardes.txt :  pseudo  dernier_niveau  score
 *                       (1 ligne par sauvegarde, jusqu'a NB_SAUVEGARDES_MAX)
 *
 *    scores.txt      :  pseudo  score
 *                       (1 ligne par enregistrement, classe automatiquement
 *                        par score decroissant a chaque ecriture)
 *
 *  Format texte choisi (et non binaire) pour respecter la consigne du
 *  cahier des charges : "sauvegarde dans un fichier texte". Cela permet
 *  aussi a l'utilisateur de l'inspecter / l'editer manuellement si besoin.
 * ============================================================================ */

#include "sauvegarde.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* =========================================================================
 *                 SAUVEGARDES DE PARTIES (multi-joueurs)
 * ========================================================================= */

/* ----------------------------------------------------------------------------
 *  sauvegarde_lire_toutes
 *
 *  Lit tout le fichier de sauvegardes et remplit le tableau passe en
 *  parametre. S'arrete a nb_max ou a la fin du fichier.
 *  Le fichier peut ne pas exister : on retourne alors 0.
 * ---------------------------------------------------------------------------- */
int sauvegarde_lire_toutes(t_sauvegarde *tab, int nb_max)
{
    FILE *f = fopen(FICHIER_SAUVEGARDE, "r");
    if (f == NULL) return 0;
    int n = 0;
    /* %20s : limite la lecture du pseudo a 20 caracteres pour eviter
     * tout debordement de buffer (tab[].pseudo a une taille connue). */
    while (n < nb_max &&
           fscanf(f, "%20s %d %d",
                  tab[n].pseudo, &tab[n].dernier_niveau, &tab[n].score) == 3) {
        n++;
    }
    fclose(f);
    return n;
}

/* Helper interne : ecrit toutes les sauvegardes en une fois (ecrase le
 * fichier existant). On separe ainsi lecture et reecriture. */
static int ecrire_toutes(t_sauvegarde *tab, int n)
{
    FILE *f = fopen(FICHIER_SAUVEGARDE, "w");
    if (f == NULL) return 0;
    int i;
    for (i = 0; i < n; i++) {
        fprintf(f, "%s %d %d\n",
                tab[i].pseudo, tab[i].dernier_niveau, tab[i].score);
    }
    fclose(f);
    return 1;
}

/* ----------------------------------------------------------------------------
 *  sauvegarde_enregistrer
 *
 *  - Si le pseudo existe deja dans le fichier : on met a jour la ligne.
 *  - Sinon : on ajoute une nouvelle ligne (si on n'a pas atteint la
 *    limite NB_SAUVEGARDES_MAX).
 *  Retourne 1 si l'ecriture a reussi.
 * ---------------------------------------------------------------------------- */
int sauvegarde_enregistrer(const char *pseudo, int dernier_niveau, int score)
{
    t_sauvegarde tab[NB_SAUVEGARDES_MAX];
    int n = sauvegarde_lire_toutes(tab, NB_SAUVEGARDES_MAX);

    int i, trouve = 0;
    for (i = 0; i < n; i++) {
        if (strcmp(tab[i].pseudo, pseudo) == 0) {
            tab[i].dernier_niveau = dernier_niveau;
            tab[i].score = score;
            trouve = 1;
            break;
        }
    }
    if (!trouve && n < NB_SAUVEGARDES_MAX) {
        strncpy(tab[n].pseudo, pseudo, PSEUDO_MAX);
        tab[n].pseudo[PSEUDO_MAX] = '\0';
        tab[n].dernier_niveau = dernier_niveau;
        tab[n].score = score;
        n++;
    }
    return ecrire_toutes(tab, n);
}

/* ----------------------------------------------------------------------------
 *  sauvegarde_charger_pseudo
 *
 *  Recherche un pseudo et renseigne *niveau / *score si trouve.
 *  Retourne 1 si une entree correspondante a ete trouvee.
 * ---------------------------------------------------------------------------- */
int sauvegarde_charger_pseudo(const char *pseudo, int *niveau, int *score)
{
    t_sauvegarde tab[NB_SAUVEGARDES_MAX];
    int n = sauvegarde_lire_toutes(tab, NB_SAUVEGARDES_MAX);
    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(tab[i].pseudo, pseudo) == 0) {
            if (niveau != NULL) *niveau = tab[i].dernier_niveau;
            if (score  != NULL) *score  = tab[i].score;
            return 1;
        }
    }
    return 0;
}

/* =========================================================================
 *                   CLASSEMENT DES MEILLEURS SCORES
 * ========================================================================= */

/* Comparateur pour qsort : tri DECROISSANT par score. */
static int comparer_scores(const void *a, const void *b)
{
    const t_score *sa = (const t_score *)a;
    const t_score *sb = (const t_score *)b;
    return sb->score - sa->score;
}

/* ----------------------------------------------------------------------------
 *  score_charger_classement
 *
 *  Lit scores.txt, trie par score decroissant et retourne le tableau.
 *  Retourne 0 si le fichier n'existe pas (premiere execution).
 * ---------------------------------------------------------------------------- */
int score_charger_classement(t_score *tab, int nb_max)
{
    FILE *f = fopen(FICHIER_SCORES, "r");
    if (f == NULL) return 0;
    int n = 0;
    while (n < nb_max &&
           fscanf(f, "%20s %d", tab[n].pseudo, &tab[n].score) == 2) {
        n++;
    }
    fclose(f);
    qsort(tab, n, sizeof(t_score), comparer_scores);
    return n;
}

/* ----------------------------------------------------------------------------
 *  score_ajouter
 *
 *  Ajoute une entree au classement et reecrit le fichier trie.
 *  Si le tableau est plein (100 entrees), on remplace la pire si le
 *  nouveau score est meilleur, sinon on ne fait rien.
 * ---------------------------------------------------------------------------- */
int score_ajouter(const char *pseudo, int score)
{
    t_score tab[100];
    int n = score_charger_classement(tab, 100);
    if (n < 100) {
        strncpy(tab[n].pseudo, pseudo, PSEUDO_MAX);
        tab[n].pseudo[PSEUDO_MAX] = '\0';
        tab[n].score = score;
        n++;
    } else {
        if (score > tab[n - 1].score) {
            strncpy(tab[n - 1].pseudo, pseudo, PSEUDO_MAX);
            tab[n - 1].pseudo[PSEUDO_MAX] = '\0';
            tab[n - 1].score = score;
        }
    }
    qsort(tab, n, sizeof(t_score), comparer_scores);

    FILE *f = fopen(FICHIER_SCORES, "w");
    if (f == NULL) return 0;
    int i;
    for (i = 0; i < n; i++) {
        fprintf(f, "%s %d\n", tab[i].pseudo, tab[i].score);
    }
    fclose(f);
    return 1;
}
