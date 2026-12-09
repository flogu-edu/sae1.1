# Programme « tictacstack_v2_finale »

## Ce que fait le programme

C'est la version du morpion à pions empilables (Tic Tac Stack), à deux joueurs, sur le terminal. Par rapport à la version precedente, on a maintenant un stock de pions limité et la possibilité de jouer n'importe quelle taille sur n'importe quelle case.

### Exemples de tailles

| Taille d'une case | Tailles de pion possibles | Place prise par le plus gros pion |
|---|---|---|
| 3 | 1, 2 | 3 × 3 |
| 4 | 1, 2 | 3 × 3 |
| 5 | 1, 2, 3 | 5 × 5 |

Contraintes de saisie : la grille doit faire au moins 3 × 3, la taille de case doit être ≥ 1, et l'affichage complet (`N × tailleCase + (N − 1)` caractères de côté) doit tenir dans 100 × 100, sinon le programme redemande les deux valeurs.

### Règles

- Croix (X) contre Cercles (O) sur une grille de N × N cases (au moins 3 × 3).
- Au lancement, on choisit la taille de la grille, la taille de chaque case, le nombre de pions de chaque taille (le même pour les deux joueurs et pour toutes les tailles) et qui commence.
- Les pions ont une taille de 1 à `(tailleCase + 1) / 2`. La croix est dessinée avec deux diagonales de `X`, le cercle avec un contour carré de `O` (un seul `O` pour la taille 1). Ils sont centrés dans la case.
- Pose d'un pion : un joueur peut poser un pion de taille t sur une case si :
  1. il lui reste au moins un pion de cette taille ;
  2. la case ne contient pas déjà un pion de taille t (ni à lui, ni à l'adversaire).

  Toutes les autres tailles sont autorisées, dans n'importe quel ordre. Une case contient donc au maximum un pion de chaque taille.
- Affichage : à chaque coup, la case est redessinée en partant du plus petit pion jusqu'au plus grand, pour que le plus grand soit visible par-dessus.
- Victoire : un joueur gagne quand, sur N cases alignées (ligne, colonne ou une des deux diagonales), son plus grand pion est strictement plus grand que le plus grand pion de l'adversaire dans la case.
- Fin sans vainqueur : si le joueur dont c'est le tour **ne peut plus rien poser** (plus de stock utilisable, ou chaque taille qu'il lui reste est déjà présente dans toutes les cases), la partie s'arrête sur « Match nul ! », même si l'adversaire aurait encore pu jouer.

### Contraintes de saisie

- grille ≥ 3, taille de case ≥ 1, nombre de pions ≥ 1 ;
- le plateau complet (`N × tailleCase + (N − 1)` caractères de côté) doit tenir dans 100 × 100, sinon les deux tailles sont redemandées ;
- la taille du pion doit être entre 1 et `(tailleCase + 1) / 2`, la colonne et la ligne entre 1 et N ;
- toute saisie non numérique est refusée (« Impossible ! ») ;
- un coup contraire aux règles affiche « Coup impossible ! » et on redemande.

## Déroulement d'une partie

Tout est dans `Partie` (`4Partie.h`) :

1. `initGrille` : taille de la grille et taille des cases.
2. `initNbPions` : nombre de pions de chaque taille.
3. `initStock` est appelée pour chaque joueur : `stock[t]` = nombre de pions de taille t restants.
4. `debutPartie` : construit le plateau d'affichage et demande qui commence.
5. Le plateau vide est affiché, les tableaux logiques `tabX` / `tabO` sont initialisés.
6. Boucle tant qu'il n'y a ni victoire des croix, ni victoire des cercles, ni blocage :
   1. `peutJouer` : si le joueur courant ne peut rien poser → blocage, la boucle s'arrête ;
   2. `afficherStock` montre ses pions restants ;
   3. saisie de la taille (`initPion`) et de la position (`initPos`) jusqu'à ce que `jouerPossible` accepte le coup ;
   4. `jouerPion` met à jour le tableau logique, redessine la case et réaffiche le plateau ;
   5. le stock de cette taille diminue de 1, et c'est au tour de l'autre joueur.
7. Message final : "les croix ont gagnées", "les ronds ont gagnées" ou "Match nul !".

### Les tableaux

`partie` : affichage : les caractères `* - \ + X O` à partir de 0  
`tabX`, `tabO` : logique de chaque joueur  à partir de 1  
`stockX`, `stockO` : pions restants par taille (`int [100]`) taille de pion (1, 2, 3…)

Chaque case de `tabX` / `tabO` est une chaîne de `'0'` et de `'1'` de longueur `taillePionMax + 1`. Le caractère à l'indice t vaut `'1'` si le joueur a un pion de taille t dans la case (l'indice 0 n'est pas utilisé). Exemple : `"0101"` = pions de taille 1 et 3 dans la case.

## Qui inclut quoi

```
tictacstack_v2.h
└── 4Partie.h
    ├── structGrille.h, structpos.h
    ├── 3debutPartie.h → 1creerGrille.h, initPion.h, initPos.h, 2initGrille.h
    ├── 2afficherGrille.h
    ├── jouerPossible.h → estDansCase.h
    ├── jouerPion.h → 2afficherGrille.h, TabPosCroix.h, TabPosCercle.h,
    │                 estDansCase.h, dessinerCroix.h, dessinerCercle.h
    ├── 5victoireX.h / 5victoireO.h → estAuSommet.h → tailleDansCase.h
    ├── initTabPosCroix.h / initTabPosCercle.h
    ├── initNbPions.h, initStock.h, afficherStock.h
    └── peutJouer.h → estDansCase.h
```
---

## Fichier par fichier

### Fichier de départ

- #### `tictacstack_v2.h`
Remplace le couple `tictacstack.cpp` / `tictacstack.h` de la version precedente. Définit `void tictacstack()` : crée la structure `grille taille` et les tableaux, puis appelle `Partie(taille, partie, tabX, tabO)`.

### Préparation de la partie

#### `2initGrille.h`
`grille initGrille(grille & taille)` : demande la taille de la grille (> 2) et la taille de case (> 0), recommence si le plateau dépasse 100 caractères de côté. Rejette les saisies non numériques. Return la structure.

- #### `initNbPions.h`
`int initNbPions()` : demande « Nombre de pions de chaque taille ? » et redemande tant que la valeur est ≤ 0. Ce nombre sert pour les deux joueurs et pour toutes les tailles.

- #### `initStock.h`
`void initStock(grille taille, int nbPions, int stock[])` : met `stock[t] = nbPions` pour chaque taille t de 1 à `(tailleCase + 1) / 2`.

- #### `3debutPartie.h`
`std::string debutPartie(grille & taille, std::string tab[][100])` : construit le plateau d'affichage (`creerGrille`) puis demande « Qui commence ? » jusqu'à `croix` ou `cercle` (insensible à la casse). Return ce texte.

- #### `1creerGrille.h`
`void creerGrille(grille taille, std::string tab[][100])` : remplit le tableau d'affichage, de côté `N × tailleCase + (N − 1)`. Séparateur horizontal `-`, séparateur vertical `|`, croisement `+`, intérieur de case `*`.

- #### `2afficherGrille.h`
`void afficherGrille(grille taille, std::string tab[][100])` : affiche le tableau d'affichage.

- #### `initTabPosCroix.h` et `initTabPosCercle.h`
Mettent dans chaque case logique (de 1 à N) la chaîne `std::string(taillePionMax + 1, '0')`, c'est-à-dire « aucun pion ». Les deux fonctions sont identiques ; l'une sert à `tabX`, l'autre à `tabO`.

- #### `afficherStock.h`
`void afficherStock(grille taille, std::string joueur, int stock[])` : affiche « Pions restants (croix) : » puis une ligne `taille t : nombre` pour chaque taille.

### Saisies

- #### `initPion.h`
`int initPion(int tailleCase)` : demande « Taille du pion ? » entre 1 et `(tailleCase + 1) / 2`.

- #### `initPos.h`
`position initPos(int tailleGrille)` : demande « Quelle colonne ? » puis « Quelle ligne ? », entre 1 et N.

### Règles

- #### `estDansCase.h`
`bool estDansCase(const std::string & contenu, int taille)` : `true` si le caractère à l'indice `taille` de la chaîne logique vaut `'1'` (avec vérification que l'indice est valide). Sert à savoir si un joueur a déjà un pion de cette taille dans la case.

- #### `tailleDansCase.h`
`int tailleDansCase(const std::string & contenu)` : renvoie la taille du plus grand pion du joueur dans la case, c'est-à-dire le plus grand indice dont le caractère vaut `'1'` (0 s'il n'y en a aucun). `"0101"` donne 3.

- #### `estAuSommet.h`
`bool estAuSommet(tabJoueur, tabAdverse, ligne, colonne)` : `true` si le plus grand pion du joueur dans la case est strictement plus grand que celui de l'adversaire.

- #### `jouerPossible.h`
`bool jouerPossible(position pos, int taillePion, tabX, tabO, int stock[])` : renvoie `true` si le joueur a encore du stock pour cette taille et si cette taille n'est présente dans la case ni chez les croix ni chez les cercles.

- #### `peutJouer.h`
`bool peutJouer(grille taille, int stock[], tabX, tabO)` : cherche s'il existe au moins un coup possible : une taille qu'il reste au joueur et une case où cette taille est libre. Sert à détecter le blocage.

- #### `5victoireX.h` et `5victoireO.h`
Même algorithme pour chaque joueur (rôles inversés). Elles testent les lignes, les colonnes, la diagonale et l'anti-diagonale : si N cases consécutives vérifient `estAuSommet`, la fonction renvoie `true`.

### Jouer un coup

- #### `jouerPion.h`
`void jouerPion(position pos, grille taille, int taillePion, std::string joueur, std::string partie[][100], tabX, tabO)` :
1. vérifie que la case est dans la grille et que le pion tient dans la case ;
2. calcule le centre de la case dans le tableau d'affichage (milieu exact pour une case impaire, caractère juste avant le milieu pour une case paire) ;
3. met à jour le tableau logique du joueur (`TabPosCroix` ou `TabPosCercle`) ;
4. redessine toute la case : pour chaque taille de 1 au maximum, dessine la croix puis le cercle correspondants si présents (`dessinerCroix`, `dessinerCercle`). Le plus grand est dessiné en dernier, donc visible par-dessus ;
5. réaffiche le plateau.

- #### `dessinerCroix.h`
`void dessinerCroix(partie, posfinalX, posfinalY, taillePion)` : écrit un `X` au centre puis quatre diagonales de longueur `taillePion − 1`.

- #### `dessinerCercle.h`
`void dessinerCercle(partie, posfinalX, posfinalY, taillePion)` : taille 1 → un seul `O` ; sinon quatre côtés d'un carré de demi-côté `taillePion − 1`, tracés avec des `O`.

- #### `TabPosCroix.h` et `TabPosCercle.h`
Passent à `'1'` le caractère d'indice `taillePion` dans la chaîne logique de la case. Les deux sont identiques.

---
