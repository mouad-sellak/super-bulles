# Super Bulles - Projet ING1

Clone du jeu **Pang** (alias *Super Pang* / *Buster Bros*) ecrit en **C** avec
la librairie graphique **Allegro 4**, dans le cadre du projet "Programmation
structuree avancee".

![langage](https://img.shields.io/badge/langage-C-blue)
![lib](https://img.shields.io/badge/Allegro-4.4-green)
![licence](https://img.shields.io/badge/projet-ECE_ING1-orange)

## Sommaire

1. [Architecture](#architecture)
2. [Compilation et execution sur Linux](#linux)
3. [Compilation et execution sur Windows](#windows)
4. [Touches](#touches)
5. [Fonctionnalites](#fonctionnalites)
6. [Aller plus loin](#extensions)

---

## Architecture <a id="architecture"></a>

Le projet respecte la separation stricte exigee par le sujet :
**logique metier / couche graphique / IHM** sont decouplees.

```
super_bulles/
|-- Makefile
|-- README.md
|-- ressources/             (images, sons : a remplir si on passe aux sprites)
|-- src/
    |-- constants.h         constantes globales (resolution, FPS, etc.)
    |-- types.h             toutes les structures de donnees
    |
    |   --- Couche metier (PAS de dependance Allegro) ---
    |-- joueur.h/.c         gestion du personnage
    |-- bulle.h/.c          bulles : creation, mouvement, division
    |-- projectile.h/.c     tirs, eclairs, bonus tombants
    |-- niveau.h/.c         niveaux, boss, generation eclairs
    |-- partie.h/.c         orchestration d'une partie / d'une frame
    |-- collisions.h/.c     detection des collisions
    |
    |   --- Couche graphique (utilise Allegro) ---
    |-- affichage.h/.c      double buffer, dessin entites, decors
    |
    |   --- Couche IHM ---
    |-- ihm.h/.c            clavier / souris / saisie pseudo
    |-- menu.h/.c           menu principal, regles, scores
    |
    |   --- Persistance ---
    |-- sauvegarde.h/.c     sauvegardes + classement de scores
    |
    |-- main.c              point d'entree, boucle principale
```

La couche metier est compilable **sans Allegro** : elle ne contient
aucun `#include <allegro.h>`.

---

## Compilation et execution sur Linux <a id="linux"></a>

### Debian / Ubuntu

```bash
sudo apt install liballegro4-dev
git clone <url-de-ce-repo>
cd super_bulles
make
./super_bulles
```

### Fedora / Rocky / RHEL

```bash
sudo dnf install allegro-devel
make
./super_bulles
```

### Arch / Manjaro

```bash
sudo pacman -S allegro4
make
./super_bulles
```

---

## Compilation et execution sur Windows <a id="windows"></a>

Allegro 4 sous Windows demande un peu de preparation. Deux methodes
sont decrites ci-dessous : la **methode MSYS2** (modernisee, recommandee)
et la **methode Code::Blocks** (classique en cours).

### Methode 1 - MSYS2 (recommandee)

1. **Telecharger MSYS2** depuis https://www.msys2.org et installer (par
   defaut dans `C:\msys64`).
2. Lancer le terminal **"MSYS2 MinGW 64-bit"** (icone du menu Demarrer).
3. Mettre a jour le systeme :
   ```bash
   pacman -Syu
   ```
   (Fermer la fenetre quand demande, puis relancer "MSYS2 MinGW 64-bit"
   et refaire `pacman -Syu` jusqu'a ce qu'il n'y ait plus rien a mettre
   a jour.)
4. Installer le compilateur, make, git et Allegro 4 :
   ```bash
   pacman -S --needed mingw-w64-x86_64-gcc \
                       mingw-w64-x86_64-make \
                       mingw-w64-x86_64-allegro \
                       git
   ```
5. Cloner et compiler le projet :
   ```bash
   git clone <url-de-ce-repo>
   cd super_bulles
   mingw32-make
   ./super_bulles.exe
   ```
   *(Si `mingw32-make` n'est pas trouve, essayez `make`.)*

> **Astuce** : pour pouvoir double-cliquer sur l'executable depuis l'Explorateur,
> ajoutez `C:\msys64\mingw64\bin` a la variable d'environnement `PATH`
> (Panneau de configuration > Systeme > Variables d'environnement).
> Sans ca, Windows ne trouve pas la DLL `alleg44.dll`.

### Methode 2 - Code::Blocks (style cours)

1. **Telecharger Code::Blocks avec MinGW inclus**
   (`codeblocks-XX.XXmingw-setup.exe`) depuis https://www.codeblocks.org.
2. **Telecharger Allegro 4.4 precompile pour MinGW**
   (`allegro-mingw-4.4.x.zip`) depuis le site officiel d'Allegro
   (`liballeg.org` -> Downloads -> Allegro 4.4).
3. Decompresser l'archive Allegro. On y trouve trois sous-dossiers :
   `include\`, `lib\` et `bin\`.
4. Les copier dans le repertoire d'installation de MinGW de Code::Blocks
   (typiquement `C:\Program Files\CodeBlocks\MinGW\` ou
   `C:\MinGW\`) en fusionnant avec les dossiers existants :
   - `include\allegro*.h` -> `MinGW\include\`
   - `lib\liballeg.a` (ou `liballeg-4.4.x.a`) -> `MinGW\lib\`
   - `bin\alleg44.dll` -> a placer **dans le dossier de l'executable**
     (ou dans `C:\Windows\System32`).
5. Dans Code::Blocks, creer un nouveau projet console C, ajouter tous
   les fichiers `.c` et `.h` du dossier `src/`, puis :
   - menu *Project -> Build options* -> onglet *Linker settings* ->
     bouton *Add* -> taper `alleg`.
   - cliquer sur *OK*, puis *Build and run*.
6. Si la fenetre s'ouvre et se ferme aussitot avec un message de DLL
   manquante, c'est qu'il manque `alleg44.dll` a cote de l'executable.

### Methode 3 - en ligne de commande avec MinGW seul

Si vous avez deja MinGW installe sans Code::Blocks, et que vous avez
deploye `allegro.h` et `liballeg.a` aux bons endroits :

```bash
gcc src\*.c -o super_bulles.exe -lalleg
super_bulles.exe
```

### Probleme courant : `alleg44.dll is missing`

C'est le plus frequent. Solution : copier `alleg44.dll` (issu du dossier
`bin\` de l'archive Allegro) dans le **meme dossier** que
`super_bulles.exe`.

---

## Touches <a id="touches"></a>

| Touche                | Action                                     |
|-----------------------|--------------------------------------------|
| Fleches gauche/droite | Deplacer le personnage                     |
| Espace ou Fleche haut | Tirer                                      |
| Echap                 | Retour menu (en jeu) / fermer la fenetre   |
| Entree                | Valider / continuer                        |
| Fleches haut/bas      | Naviguer dans les menus                    |
| Souris                | Cliquer sur les boutons des menus          |

Apres un niveau (gagne ou perdu), un menu propose : *Continuer/Recommencer*,
*Sauvegarder*, *Retour menu*, *Quitter*.

---

## Fonctionnalites <a id="fonctionnalites"></a>

### Jeu de base (cahier des charges)

- Menu principal : Lire les regles, Nouvelle partie, Reprendre, Scores, Quitter.
- Saisie du pseudo via clavier graphique.
- 4 niveaux de difficulte croissante (nombre de bulles, vitesse).
- Bulles rebondissantes avec gravite et division en sous-bulles.
- Tir simple (1 projectile a la fois par defaut).
- Eclairs lances par les bulles **a partir du niveau 3**.
- **Boss au niveau 4** : barre de vie, vitesse croissante, lache des bulles.
- HUD en bas (pseudo, score, vies en forme de coeurs, temps, niveau, bonus).
- Decompte de demarrage 3 - 2 - 1 - GO !
- Detection de toutes les collisions demandees (joueur/bulle, projectile/bulle,
  joueur/eclair, joueur/boss, projectile/boss, joueur/bonus).
- Sauvegarde de plusieurs parties dans un fichier texte (`sauvegardes.txt`).
- Animations de victoire (feux d'artifice) et de defaite (pluie).

### Extensions deja presentes

- **Systeme de scores** classe et persistant (`scores.txt`).
- **Bonus armes** (tirs multiples temporaires) tombant des bulles vertes.
- **Decors par niveau** : foret, ciel/ile flottante, ambiance "boss".

---

## Aller plus loin <a id="extensions"></a>

Le sujet recommande de commencer avec des formes simples (c'est ce que
fait ce projet) puis d'enrichir progressivement :

1. **Remplacer les formes par des sprites bitmap** dans `affichage.c`
   uniquement (la couche metier ne change pas).
   - Charger des images `.bmp` avec `load_bitmap()`.
   - Utiliser `draw_sprite()` ou `masked_blit()` (cours 2).
   - Animer le personnage avec une sequence de sprites (cours 3).
2. **Decors realistes** : charger une image de fond pour chaque niveau.
3. **Animations supplementaires** : explosions de bulles, flash de tir.
4. **Extensions au choix** :
   - Mode 2 joueurs (modifier `ihm.c` et `t_partie`).
   - Niveaux supplementaires avec obstacles (collision par couleur, cours 4).
   - Bonus / Malus (invincibilite, ralentissement bulles, etc.).
   - Sons (Allegro fournit `play_sample()`).

---

## Fichiers generes a l'execution

- `sauvegardes.txt` : 1 ligne par joueur :
  ```
  pseudo  dernier_niveau_gagne  score
  ```
- `scores.txt` : classement decroissant :
  ```
  pseudo  score
  ```

---

## Auteurs / Credits

Projet realise dans le cadre du cours "Programmation structuree avancee"
(ING1, 2e semestre) - Ecole d'Ingenieurs.

Inspire du jeu *Super Pang* / *Buster Bros* (Mitchell Corp., 1989).
Tous les graphismes sont dessines dynamiquement avec les primitives
Allegro - aucune ressource externe n'est utilisee.
